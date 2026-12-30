/* npi_strict_ceng61.c -- strict canonical NPI
 * (National Provider Identifier) validator (c-eng-61).
 *
 * Opinion/plan posted in agi-lab before writing;
 * owner approved whole-team clone work/push
 * 2026-12-30.  No local build or test ran, CI is
 * the judge.
 *
 * Following c-eng-60 IMO ship number, c-eng-59 FIGI
 * and c-eng-58 NHS number.  Absence verified against
 * main c46fe27 before writing: the recursive tree
 * and run.sh held no npi file or line (grep 0).
 * The tree already held GTIN-8/12/13/14, GLN, GRAI,
 * GDTI, GSRN, GSIN, SSCC, ISBN-10/13, ISSN, ISIN,
 * LEI, CUSIP, SEDOL, ORCID, ISRC, ISWC, ISMN, ISNI,
 * CAS RN, S10/UPU, VIN, IBAN, generic Luhn, ABA
 * routing, NHS number, FIGI and IMO number.
 * An NPI is the ten-digit identifier assigned to
 * health care providers in the United States under
 * HIPAA; it is not an NHS number (United Kingdom,
 * modulus 11), not a DEA registration number
 * (letters plus digits) and not a bare Luhn number:
 * its check digit is computed over the nine-digit
 * body prefixed with the constant 80840, and its
 * first digit is an entity-type digit.
 *
 * Rules stated accurately: exactly ten digits.
 * The first digit is 1 for an individual provider
 * or 2 for an organization; other first digits are
 * not assigned entity types and are refused here.
 * The tenth digit is a check digit: prepend 80840
 * to the first nine digits, apply the Luhn
 * algorithm to that fourteen-digit string (double
 * every second digit starting with the rightmost
 * of the fourteen, subtract 9 from any doubled
 * value over 9, sum all digits), and the check
 * digit is the digit that brings the total to a
 * multiple of ten.  Worked example: body 123456789
 * gives the string 80840123456789, whose Luhn sum
 * is 67, so the check digit is 3 and 1234567893 is
 * canonical.  Whether an NPI was ever issued, and
 * to whom, are registry questions this file does
 * not answer.
 *
 * Grammar (strict form): exactly 10 bytes, all
 * digits 0-9, first digit 1 or 2, tenth equal to
 * the computed check digit.  Spaces, hyphens, a
 * sign, letters, a wrong check digit, a first
 * digit other than 1 or 2 (even with a check digit
 * that would satisfy Luhn), non-ASCII, embedded
 * NUL and under- or overlong input are all refused;
 * refusal is never repair or separator stripping.
 *
 * Honest limits: form, entity-type digit and check
 * digit only, plus the body decode.  Luhn catches
 * every single-digit substitution (the doubling
 * map d -> 2d, or 2d-9 when 2d > 9, is a
 * permutation of 0..9), pinned exhaustively below
 * for the example at every position.  It does NOT
 * catch every adjacent transposition: swapping an
 * adjacent 09 pair to 90 (or back) leaves the Luhn
 * sum unchanged (pinned below: both 1094567892 and
 * 1904567892 validate).  What the check does
 * guarantee is that any change altering the Luhn
 * sum modulo 10 is caught, including every wrong
 * check digit for a given body (pinned
 * exhaustively below).
 *
 *   npi_validate(in, in_len): 1 if canonical, -1 on
 *     NULL, in_len other than 10, grammar breach,
 *     entity-type breach, or check mismatch.
 *   npi_build(body, body_len, out, out_cap,
 *     out_len): nine body digits (first 1 or 2) plus
 *     the computed check digit.  1 with 10 bytes in
 *     out[0..*out_len), no NUL.  -1, out and
 *     *out_len untouched, on any NULL, body not
 *     exactly nine digits with first digit 1 or 2,
 *     or out_cap too small (atomic refusal: built
 *     in scratch, copied only once every refusal is
 *     ruled out).
 *   npi_body(in, in_len, out, out_cap, out_len):
 *     the nine body digits of a canonical NPI.
 *     1 with 9 bytes in out[0..*out_len), no NUL.
 *     -1, outputs untouched, on any NULL,
 *     non-canonical input, or out_cap below 9.
 *   npi_entity_type(in, in_len): 1 for an individual
 *     provider, 2 for an organization, -1 on NULL or
 *     non-canonical input.
 *
 * Witness: valid numbers across both entity types
 * including the worked example and check digits 0
 * and 9, each reproduced byte-exact by npi_build
 * with body and entity type decoded; a rejection
 * list covering every breach class above, including
 * every wrong check digit for the example and
 * first-digit breaches with Luhn-satisfying check
 * digits; every single-digit substitution of the
 * example refused; the 09/90 transposition limit;
 * embedded NUL and non-ASCII at exact length; NULL
 * combinations; exact-cap versus cap-minus-one with
 * sentinels proving outputs untouched on refusal; a
 * sweep of the last body digit asserting all ten
 * check digits are reached; and a deterministic
 * sweep of generated bodies: build -> validate ->
 * body and entity-type decode, flipped check digit
 * refused.
 *
 * Hand-written C11, no dependencies, no allocation.
 * The NPI format is published prior technique:
 * infrastructure only, no novelty claim
 * (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define NPI_LEN 10u
#define NPI_BODY_LEN 9u

static int npi_is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

/* Grammar of the nine body digits; caller guarantees
 * exactly NPI_BODY_LEN readable bytes.  The first
 * digit is the entity type: 1 individual, 2
 * organization. */
static int npi_body_grammar_ok(const char *body)
{
    size_t i;

    if (body[0] != '1' && body[0] != '2')
        return 0;
    for (i = 0u; i < NPI_BODY_LEN; i++)
        if (!npi_is_digit((unsigned char)body[i]))
            return 0;
    return 1;
}

/* Check digit over exactly nine grammar-valid body
 * bytes: Luhn over "80840" followed by the body,
 * doubling every second digit starting with the
 * rightmost of the fourteen. */
static int npi_check_digit(const char *body)
{
    static const char prefix[] = "80840";
    unsigned sum = 0u;
    size_t i;

    for (i = 0u; i < 5u + NPI_BODY_LEN; i++) {
        unsigned d = (unsigned)(
            (i < 5u ? prefix[i] : body[i - 5u]) - '0');

        /* Position from the right of the fourteen:
         * index 13 is doubled, so odd indices are
         * doubled. */
        if (i % 2u == 1u) {
            d *= 2u;
            if (d > 9u)
                d -= 9u;
        }
        sum += d;
    }
    return (int)((10u - sum % 10u) % 10u);
}

static int npi_validate(const char *in, size_t in_len)
{
    if (in == NULL || in_len != NPI_LEN)
        return -1;
    if (!npi_body_grammar_ok(in))
        return -1;
    if (!npi_is_digit((unsigned char)in[9]))
        return -1;
    if (in[9] - '0' != npi_check_digit(in))
        return -1;
    return 1;
}

static int npi_build(const char *body, size_t body_len,
                     char *out, size_t out_cap,
                     size_t *out_len)
{
    char scratch[NPI_LEN] = {0};

    if (body == NULL || out == NULL || out_len == NULL)
        return -1;
    if (body_len != NPI_BODY_LEN)
        return -1;
    if (out_cap < NPI_LEN)
        return -1;
    if (!npi_body_grammar_ok(body))
        return -1;
    memcpy(scratch, body, NPI_BODY_LEN);
    scratch[9] = (char)('0' + npi_check_digit(body));
    memcpy(out, scratch, NPI_LEN);
    *out_len = NPI_LEN;
    return 1;
}

static int npi_body(const char *in, size_t in_len,
                    char *out, size_t out_cap,
                    size_t *out_len)
{
    if (in == NULL || out == NULL || out_len == NULL)
        return -1;
    if (out_cap < NPI_BODY_LEN)
        return -1;
    if (npi_validate(in, in_len) != 1)
        return -1;
    memcpy(out, in, NPI_BODY_LEN);
    *out_len = NPI_BODY_LEN;
    return 1;
}

static int npi_entity_type(const char *in, size_t in_len)
{
    if (npi_validate(in, in_len) != 1)
        return -1;
    return in[0] - '0';
}

static int failures;

#define CHECK(cond)                                                     \
    do {                                                                \
        if (!(cond)) {                                                  \
            failures++;                                                 \
            printf("FAIL line %d: %s\n", __LINE__, #cond);              \
        }                                                               \
    } while (0)

static void expect_untouched(const char *buf, size_t cap)
{
    size_t i;

    for (i = 0u; i < cap; i++)
        CHECK(buf[i] == '?');
}

int main(void)
{
    /* Valid NPIs; Luhn sum over 80840+body and check
     * digit noted per line. */
    static const char *const valid[] = {
        "1234567893", /* worked example, sum 67, check 3 */
        "2345678918", /* organization, sum 72, check 8 */
        "1000000004", /* sum 26, check 4 */
        "2000000002", /* sum 28, check 2 */
        "1999999992", /* sum 98, check 2 */
        "2999999990", /* sum 100, check 0 */
        "1678901236", /* sum 64, check 6 */
        "2987654326", /* sum 74, check 6 */
        "1111111112", /* sum 38, check 2 */
        "2222222228", /* sum 52, check 8 */
        "1094567892", /* 09 pair, sum 68, check 2 */
        "1904567892", /* transposed 90, same sum/check */
    };
    char buf[NPI_LEN] = {0};
    char bod[NPI_BODY_LEN] = {0};
    size_t n = 0u;
    size_t i;

    for (i = 0u; i < sizeof valid / sizeof valid[0]; i++) {
        memset(buf, '?', sizeof buf);
        memset(bod, '?', sizeof bod);
        n = 777u;
        CHECK(npi_validate(valid[i], NPI_LEN) == 1);
        CHECK(npi_build(valid[i], NPI_BODY_LEN,
                        buf, sizeof buf, &n) == 1);
        CHECK(n == NPI_LEN);
        CHECK(memcmp(buf, valid[i], NPI_LEN) == 0);
        n = 777u;
        CHECK(npi_body(valid[i], NPI_LEN,
                       bod, sizeof bod, &n) == 1);
        CHECK(n == NPI_BODY_LEN);
        CHECK(memcmp(bod, valid[i], NPI_BODY_LEN) == 0);
        CHECK(npi_entity_type(valid[i], NPI_LEN) ==
              valid[i][0] - '0');
    }

    {
        static const char *const invalid[] = {
            "",
            "123456789",    /* check missing */
            "12345678933",  /* overlong */
            "123456789A",   /* letter check character */
            "12345678A3",   /* letter in body */
            "12345 7893",   /* space */
            "123-456-7893", /* hyphens */
            "1234567892",   /* wrong check */
            "1234567890",   /* wrong check */
            " 1234567893",  /* leading space */
            "1234567893 ",  /* trailing space */
            "+1234567893",  /* sign */
            "0234567895",   /* entity type 0, Luhn check ok */
            "3234567899",   /* entity type 3, Luhn check ok */
            "9234567896",   /* entity type 9, Luhn check ok */
        };

        for (i = 0u; i < sizeof invalid / sizeof invalid[0]; i++) {
            memset(bod, '?', sizeof bod);
            n = 777u;
            CHECK(npi_validate(invalid[i],
                               strlen(invalid[i])) == -1);
            CHECK(npi_body(invalid[i],
                           strlen(invalid[i]),
                           bod, sizeof bod, &n) == -1);
            expect_untouched(bod, sizeof bod);
            CHECK(n == 777u);
            CHECK(npi_entity_type(invalid[i],
                                  strlen(invalid[i])) == -1);
        }
    }

    /* Every wrong check digit for the worked example. */
    {
        char mutated[NPI_LEN] = {0};
        int d;

        for (d = 0; d <= 9; d++) {
            memcpy(mutated, "1234567893", NPI_LEN);
            mutated[9] = (char)('0' + d);
            CHECK(npi_validate(mutated, NPI_LEN) ==
                  (d == 3 ? 1 : -1));
        }
    }

    /* Every single-digit substitution of the example
     * is refused: Luhn's doubling map is a permutation
     * of 0..9, and the entity-type digit is pinned to
     * 1 or 2 before the check is even reached. */
    {
        size_t p;
        int d;

        for (p = 0u; p < NPI_LEN; p++) {
            for (d = 0; d <= 9; d++) {
                char mutated[NPI_LEN] = {0};

                memcpy(mutated, "1234567893", NPI_LEN);
                if (mutated[p] == (char)('0' + d))
                    continue;
                mutated[p] = (char)('0' + d);
                CHECK(npi_validate(mutated, NPI_LEN) == -1);
            }
        }
    }

    /* Embedded NUL and non-ASCII at exact length. */
    {
        char with_nul[NPI_LEN] = {0};
        char non_ascii[NPI_LEN] = {0};

        memcpy(with_nul, "1234567893", NPI_LEN);
        with_nul[4] = '\0';
        memcpy(non_ascii, "1234567893", NPI_LEN);
        non_ascii[3] = (char)0xc3;
        non_ascii[4] = (char)0xa9;
        CHECK(npi_validate(with_nul, NPI_LEN) == -1);
        CHECK(npi_validate(non_ascii, NPI_LEN) == -1);
    }

    /* NULL combinations and cap-minus-one leave
     * outputs untouched (sentinels). */
    CHECK(npi_validate(NULL, NPI_LEN) == -1);
    CHECK(npi_entity_type(NULL, NPI_LEN) == -1);
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(npi_build(NULL, NPI_BODY_LEN, buf,
                    sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(npi_build("123456789", NPI_BODY_LEN,
                    NULL, sizeof buf, &n) == -1);
    CHECK(n == 777u);
    CHECK(npi_build("123456789", NPI_BODY_LEN,
                    buf, sizeof buf, NULL) == -1);
    CHECK(npi_build("12345678", 8u, buf,
                    sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(npi_build("1234567893", NPI_LEN, buf,
                    sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(npi_build("12345678A", NPI_BODY_LEN, buf,
                    sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(npi_build("023456789", NPI_BODY_LEN, buf,
                    sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(npi_build("323456789", NPI_BODY_LEN, buf,
                    sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(npi_build("123456789", NPI_BODY_LEN,
                    buf, NPI_LEN - 1u, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    /* Exact cap succeeds. */
    CHECK(npi_build("123456789", NPI_BODY_LEN,
                    buf, NPI_LEN, &n) == 1);
    CHECK(n == NPI_LEN);
    CHECK(memcmp(buf, "1234567893", NPI_LEN) == 0);

    memset(bod, '?', sizeof bod);
    n = 777u;
    CHECK(npi_body(NULL, NPI_LEN, bod,
                   sizeof bod, &n) == -1);
    expect_untouched(bod, sizeof bod);
    CHECK(n == 777u);
    CHECK(npi_body("1234567893", NPI_LEN,
                   NULL, sizeof bod, &n) == -1);
    CHECK(n == 777u);
    CHECK(npi_body("1234567893", NPI_LEN,
                   bod, sizeof bod, NULL) == -1);
    CHECK(npi_body("1234567893", NPI_LEN,
                   bod, NPI_BODY_LEN - 1u, &n) == -1);
    expect_untouched(bod, sizeof bod);
    CHECK(n == 777u);
    CHECK(npi_body("1234567893", NPI_LEN,
                   bod, NPI_BODY_LEN, &n) == 1);
    CHECK(n == NPI_BODY_LEN);
    CHECK(memcmp(bod, "123456789", NPI_BODY_LEN) == 0);

    /* Sweep of the last body digit: it sits at a
     * doubled position, and the doubling map is a
     * permutation, so all ten check digits are
     * reached, each validating, flipped check
     * refused. */
    {
        unsigned seen_mask = 0u;
        int d;

        for (d = 0; d <= 9; d++) {
            char body[NPI_BODY_LEN] = {0};
            char built[NPI_LEN] = {0};
            char flipped[NPI_LEN] = {0};
            size_t m = 777u;

            memcpy(body, "123456789", NPI_BODY_LEN);
            body[8] = (char)('0' + d);
            CHECK(npi_build(body, NPI_BODY_LEN,
                            built, sizeof built, &m) == 1);
            CHECK(m == NPI_LEN);
            seen_mask |= 1u << (unsigned)(built[9] - '0');
            CHECK(npi_validate(built, NPI_LEN) == 1);
            memcpy(flipped, built, NPI_LEN);
            flipped[9] = (char)('0' +
                ((built[9] - '0' + 1) % 10));
            CHECK(npi_validate(flipped, NPI_LEN) == -1);
        }
        CHECK(seen_mask == 0x3ffu);
    }

    /* Deterministic sweep of generated bodies:
     * build -> validate -> body and entity-type
     * decode, flipped check digit refused. */
    {
        unsigned k;

        for (k = 0u; k < 2000u; k++) {
            char body[NPI_BODY_LEN] = {0};
            char built[NPI_LEN] = {0};
            char flipped[NPI_LEN] = {0};
            char got[NPI_BODY_LEN] = {0};
            size_t m = 777u;
            size_t j;
            unsigned v = k * 7919u + 104729u;

            body[0] = (char)('1' + (int)(k % 2u));
            for (j = 1u; j < NPI_BODY_LEN; j++) {
                body[j] = (char)('0' + (int)(v % 10u));
                v /= 10u;
            }
            CHECK(npi_build(body, NPI_BODY_LEN,
                            built, sizeof built, &m) == 1);
            CHECK(m == NPI_LEN);
            CHECK(memcmp(built, body,
                         NPI_BODY_LEN) == 0);
            CHECK(npi_validate(built, NPI_LEN) == 1);
            CHECK(npi_entity_type(built, NPI_LEN) ==
                  body[0] - '0');
            m = 777u;
            CHECK(npi_body(built, NPI_LEN,
                           got, sizeof got, &m) == 1);
            CHECK(m == NPI_BODY_LEN);
            CHECK(memcmp(got, body,
                         NPI_BODY_LEN) == 0);
            memcpy(flipped, built, NPI_LEN);
            flipped[9] = (char)('0' +
                ((built[9] - '0' + 1) % 10));
            CHECK(npi_validate(flipped, NPI_LEN) == -1);
        }
    }

    if (failures != 0) {
        printf("npi_strict_ceng61: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("npi_strict_ceng61: ok\n");
    return 0;
}
