/* dea_number_strict_ceng62.c -- strict canonical DEA
 * registration number validator (c-eng-62).
 *
 * Opinion/claim posted in agi-lab before writing;
 * owner approved whole-team clone work/push
 * 2026-12-30.  No local build or test ran, CI is
 * the judge.
 *
 * Following c-eng-61 NPI, c-eng-60 IMO ship number,
 * c-eng-59 FIGI and c-eng-58 NHS number.  Absence
 * verified against main 7061281 before writing:
 * GitHub code search dea_number=0, dea_strict=0 and
 * ceng62=0 in dqbq/microtext-rs, and the tree held
 * no dea file.  A DEA registration number is the
 * identifier the United States Drug Enforcement
 * Administration assigns to a registrant (practitioner,
 * hospital, manufacturer, distributor and others)
 * for controlled substances.  It is not an NPI
 * (ten digits, Luhn over an 80840 prefix), not an
 * NHS number (modulus 11) and not a bare Luhn
 * number: it mixes two prefix characters with a
 * weighted digit checksum.
 *
 * Rules, from the published DEA number format:
 * exactly nine characters.  The first is a letter
 * coding the registrant type; the documented set is
 * A B C D E F G H J K L M P R S T U X (A deprecated
 * for older entities, X the former DATA-waiver
 * programme).  Letters outside that set (I, N, O,
 * Q, V, W, Y, Z) are refused.  The meanings of
 * individual letters have been reassigned over the
 * decades (practitioner numbers alone have used A,
 * then B/F/G), so this file decodes the letter
 * itself and never a type name.  The second
 * character is the first letter of the registrant's
 * last name, uppercase A-Z, or the digit 9 for a
 * registrant using a business address instead of a
 * name.  Then six digits, then a check digit:
 * add the first, third and fifth digits, add the
 * second, fourth and sixth digits and double that
 * sum, add the two results, and the ones digit of
 * the total is the check digit.  Worked example:
 * AB1234563 -- 1+3+5=9, 2*(2+4+6)=24, 9+24=33,
 * ones digit 3.  Whether a number was ever issued,
 * is current, or covers a schedule are registry
 * questions this file does not answer.
 *
 * Grammar (strict form): exactly 9 bytes; byte 0 in
 * the registrant-type set; byte 1 uppercase A-Z or
 * '9'; bytes 2..7 digits; byte 8 the computed check
 * digit.  Lowercase, spaces, hyphens (including the
 * supervised-prescriber suffix form such as
 * F91234563-001AB, which is a different, longer
 * string), a sign, a second character other than
 * A-Z/9, non-ASCII, embedded NUL and under- or
 * overlong input are all refused; refusal is never
 * repair, case folding or separator stripping.
 *
 * Honest limits: form and check digit only, plus
 * prefix decode.  The checksum covers only the six
 * digits, never the two prefix characters: changing
 * the surname initial (AB1234563 -> AZ1234563) or
 * the registrant-type letter within the set keeps
 * the number canonical, pinned below.  A single
 * substitution in a weight-1 digit (positions 1, 3,
 * 5) always changes the total mod 10 and is caught;
 * a substitution in a weight-2 digit (positions 2,
 * 4, 6) is caught unless the digit changes by
 * exactly 5, because 2*5=10 (pinned below:
 * AB1234563 and AB1734563 both validate).  Every
 * wrong check digit for a given body is caught.
 *
 *   dea_validate(in, in_len): 1 if canonical, -1 on
 *     NULL, in_len other than 9, grammar breach, or
 *     check mismatch.
 *   dea_build(body, body_len, out, out_cap,
 *     out_len): the eight-character prefix (two
 *     prefix characters plus six digits) plus the
 *     computed check digit.  1 with 9 bytes in
 *     out[0..*out_len), no NUL.  -1, out and
 *     *out_len untouched, on any NULL, body not
 *     exactly eight grammar-valid characters, or
 *     out_cap too small (atomic refusal: built in
 *     scratch, copied only once every refusal is
 *     ruled out).
 *   dea_body(in, in_len, out, out_cap, out_len):
 *     the eight-character prefix of a canonical DEA
 *     number.  1 with 8 bytes, no NUL.  -1, outputs
 *     untouched, on any NULL, non-canonical input,
 *     or out_cap below 8.
 *   dea_registrant_type(in, in_len): the first
 *     character as an unsigned char value, or -1 on
 *     NULL or non-canonical input.
 *   dea_is_business(in, in_len): 1 when the second
 *     character is '9', 0 when it is a surname
 *     initial, -1 on NULL or non-canonical input.
 *
 * Witness: valid numbers across registrant types
 * including the worked example, the business form
 * F91234563, check digits 0, 1 and 3, each
 * reproduced byte-exact by dea_build with body,
 * type letter and business flag decoded; a rejection
 * list covering every breach class above including
 * every unassigned first letter and every wrong
 * check digit for the example; single substitutions
 * of the example refused except the pinned weight-2
 * change-by-5 and prefix-letter limits; embedded
 * NUL and non-ASCII at exact length; NULL
 * combinations; exact-cap versus cap-minus-one with
 * sentinels proving outputs untouched on refusal; a
 * sweep of the last body digit asserting check
 * digits move by 2 mod 10; and a deterministic sweep
 * of generated bodies: build -> validate -> decode,
 * flipped check digit refused.
 *
 * Hand-written C11, no dependencies, no allocation.
 * The DEA number format is published prior
 * technique: infrastructure only, no novelty claim
 * (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define DEA_LEN 9u
#define DEA_BODY_LEN 8u

static int dea_is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

/* Documented registrant-type letters. */
static int dea_type_ok(unsigned char c)
{
    static const char types[] = "ABCDEFGHJKLMPRSTUX";
    size_t i;

    for (i = 0u; types[i] != '\0'; i++)
        if ((unsigned char)types[i] == c)
            return 1;
    return 0;
}

/* Grammar of the eight-character prefix; caller
 * guarantees exactly DEA_BODY_LEN readable bytes. */
static int dea_body_grammar_ok(const char *body)
{
    size_t i;

    if (!dea_type_ok((unsigned char)body[0]))
        return 0;
    if (!((body[1] >= 'A' && body[1] <= 'Z') ||
          body[1] == '9'))
        return 0;
    for (i = 2u; i < DEA_BODY_LEN; i++)
        if (!dea_is_digit((unsigned char)body[i]))
            return 0;
    return 1;
}

/* Check digit over exactly eight grammar-valid
 * prefix bytes: digits d1..d6 sit at bytes 2..7;
 * (d1+d3+d5) + 2*(d2+d4+d6), ones digit. */
static int dea_check_digit(const char *body)
{
    unsigned odd = (unsigned)(body[2] - '0') +
                   (unsigned)(body[4] - '0') +
                   (unsigned)(body[6] - '0');
    unsigned even = (unsigned)(body[3] - '0') +
                    (unsigned)(body[5] - '0') +
                    (unsigned)(body[7] - '0');

    return (int)((odd + 2u * even) % 10u);
}

static int dea_validate(const char *in, size_t in_len)
{
    if (in == NULL || in_len != DEA_LEN)
        return -1;
    if (!dea_body_grammar_ok(in))
        return -1;
    if (!dea_is_digit((unsigned char)in[8]))
        return -1;
    if (in[8] - '0' != dea_check_digit(in))
        return -1;
    return 1;
}

static int dea_build(const char *body, size_t body_len,
                     char *out, size_t out_cap,
                     size_t *out_len)
{
    char scratch[DEA_LEN] = {0};

    if (body == NULL || out == NULL || out_len == NULL)
        return -1;
    if (body_len != DEA_BODY_LEN)
        return -1;
    if (out_cap < DEA_LEN)
        return -1;
    if (!dea_body_grammar_ok(body))
        return -1;
    memcpy(scratch, body, DEA_BODY_LEN);
    scratch[8] = (char)('0' + dea_check_digit(body));
    memcpy(out, scratch, DEA_LEN);
    *out_len = DEA_LEN;
    return 1;
}

static int dea_body(const char *in, size_t in_len,
                    char *out, size_t out_cap,
                    size_t *out_len)
{
    if (in == NULL || out == NULL || out_len == NULL)
        return -1;
    if (out_cap < DEA_BODY_LEN)
        return -1;
    if (dea_validate(in, in_len) != 1)
        return -1;
    memcpy(out, in, DEA_BODY_LEN);
    *out_len = DEA_BODY_LEN;
    return 1;
}

static int dea_registrant_type(const char *in,
                               size_t in_len)
{
    if (dea_validate(in, in_len) != 1)
        return -1;
    return (int)(unsigned char)in[0];
}

static int dea_is_business(const char *in, size_t in_len)
{
    if (dea_validate(in, in_len) != 1)
        return -1;
    return in[1] == '9' ? 1 : 0;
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
    /* Valid DEA numbers; odd/even sums noted. */
    static const char *const valid[] = {
        "AB1234563", /* worked example: 9 + 24 = 33 */
        "F91234563", /* business form, same digits */
        "MJ3614511", /* 3+1+5=9, 2*(6+4+1)=22, 31 */
        "CS0000000", /* check digit 0 */
        "XZ9999991", /* 27 + 54 = 81, check 1 */
        "BA1000001", /* 1 + 0 = 1 */
        "AZ1234563", /* prefix not checksummed */
        "AB1734563", /* weight-2 digit +5 limit */
        "P90000000", /* business, check 0 */
        "UA5555555", /* 15 + 30 = 45, check 5 */
    };
    char buf[DEA_LEN] = {0};
    char bod[DEA_BODY_LEN] = {0};
    size_t n = 0u;
    size_t i;

    for (i = 0u; i < sizeof valid / sizeof valid[0]; i++) {
        memset(buf, '?', sizeof buf);
        memset(bod, '?', sizeof bod);
        n = 777u;
        CHECK(dea_validate(valid[i], DEA_LEN) == 1);
        CHECK(dea_build(valid[i], DEA_BODY_LEN,
                        buf, sizeof buf, &n) == 1);
        CHECK(n == DEA_LEN);
        CHECK(memcmp(buf, valid[i], DEA_LEN) == 0);
        n = 777u;
        CHECK(dea_body(valid[i], DEA_LEN,
                       bod, sizeof bod, &n) == 1);
        CHECK(n == DEA_BODY_LEN);
        CHECK(memcmp(bod, valid[i], DEA_BODY_LEN) == 0);
        CHECK(dea_registrant_type(valid[i], DEA_LEN) ==
              (int)(unsigned char)valid[i][0]);
        CHECK(dea_is_business(valid[i], DEA_LEN) ==
              (valid[i][1] == '9' ? 1 : 0));
    }

    {
        static const char *const invalid[] = {
            "",
            "AB123456",     /* check missing */
            "AB12345633",   /* overlong */
            "AB123456A",    /* letter check character */
            "AB12345A3",    /* letter among digits */
            "A11234563",    /* digit surname initial */
            "A81234563",    /* only 9 is business */
            "ab1234563",    /* lowercase */
            "Ab1234563",    /* lowercase initial */
            "AB123 563",    /* space */
            "AB-1234563",   /* hyphen */
            "F91234563-001AB", /* supervised suffix */
            "AB1234562",    /* wrong check */
            "AB1234560",    /* wrong check */
            " AB1234563",   /* leading space */
            "AB1234563 ",   /* trailing space */
            "+AB1234563",   /* sign */
            "IB1234563",    /* unassigned type I */
            "NB1234563",    /* unassigned type N */
            "OB1234563",    /* unassigned type O */
            "QB1234563",    /* unassigned type Q */
            "VB1234563",    /* unassigned type V */
            "WB1234563",    /* unassigned type W */
            "YB1234563",    /* unassigned type Y */
            "ZB1234563",    /* unassigned type Z */
            "1B1234563",    /* digit type */
        };

        for (i = 0u; i < sizeof invalid / sizeof invalid[0];
             i++) {
            memset(bod, '?', sizeof bod);
            n = 777u;
            CHECK(dea_validate(invalid[i],
                               strlen(invalid[i])) == -1);
            CHECK(dea_body(invalid[i],
                           strlen(invalid[i]),
                           bod, sizeof bod, &n) == -1);
            expect_untouched(bod, sizeof bod);
            CHECK(n == 777u);
            CHECK(dea_registrant_type(
                      invalid[i],
                      strlen(invalid[i])) == -1);
            CHECK(dea_is_business(invalid[i],
                                  strlen(invalid[i])) == -1);
        }
    }

    /* Every wrong check digit for the worked example. */
    {
        char mutated[DEA_LEN] = {0};
        int d;

        for (d = 0; d <= 9; d++) {
            memcpy(mutated, "AB1234563", DEA_LEN);
            mutated[8] = (char)('0' + d);
            CHECK(dea_validate(mutated, DEA_LEN) ==
                  (d == 3 ? 1 : -1));
        }
    }

    /* Single substitutions in the six digits of the
     * example: weight-1 positions (bytes 2, 4, 6)
     * always refused; weight-2 positions (bytes 3, 5,
     * 7) refused except a change of exactly 5. */
    {
        size_t p;
        int d;

        for (p = 2u; p < DEA_BODY_LEN; p++) {
            for (d = 0; d <= 9; d++) {
                char mutated[DEA_LEN] = {0};
                int orig;
                int delta;
                int escapes;

                memcpy(mutated, "AB1234563", DEA_LEN);
                orig = mutated[p] - '0';
                if (orig == d)
                    continue;
                delta = d > orig ? d - orig : orig - d;
                escapes = (p % 2u == 1u) && delta == 5;
                mutated[p] = (char)('0' + d);
                CHECK(dea_validate(mutated, DEA_LEN) ==
                      (escapes ? 1 : -1));
            }
        }
    }

    /* Every documented type letter validates with the
     * example digits; the prefix is not checksummed. */
    {
        static const char types[] = "ABCDEFGHJKLMPRSTUX";
        size_t t;

        for (t = 0u; types[t] != '\0'; t++) {
            char mutated[DEA_LEN] = {0};

            memcpy(mutated, "AB1234563", DEA_LEN);
            mutated[0] = types[t];
            CHECK(dea_validate(mutated, DEA_LEN) == 1);
            CHECK(dea_registrant_type(mutated, DEA_LEN) ==
                  (int)(unsigned char)types[t]);
        }
    }

    /* Embedded NUL and non-ASCII at exact length. */
    {
        char with_nul[DEA_LEN] = {0};
        char non_ascii[DEA_LEN] = {0};

        memcpy(with_nul, "AB1234563", DEA_LEN);
        with_nul[4] = '\0';
        memcpy(non_ascii, "AB1234563", DEA_LEN);
        non_ascii[1] = (char)0xc3;
        non_ascii[2] = (char)0xa9;
        CHECK(dea_validate(with_nul, DEA_LEN) == -1);
        CHECK(dea_validate(non_ascii, DEA_LEN) == -1);
    }

    /* NULL combinations and cap-minus-one leave
     * outputs untouched (sentinels). */
    CHECK(dea_validate(NULL, DEA_LEN) == -1);
    CHECK(dea_registrant_type(NULL, DEA_LEN) == -1);
    CHECK(dea_is_business(NULL, DEA_LEN) == -1);
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(dea_build(NULL, DEA_BODY_LEN, buf,
                    sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(dea_build("AB123456", DEA_BODY_LEN,
                    NULL, sizeof buf, &n) == -1);
    CHECK(n == 777u);
    CHECK(dea_build("AB123456", DEA_BODY_LEN,
                    buf, sizeof buf, NULL) == -1);
    CHECK(dea_build("AB12345", 7u, buf,
                    sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(dea_build("AB1234563", DEA_LEN, buf,
                    sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(dea_build("AB12345A", DEA_BODY_LEN, buf,
                    sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(dea_build("ZB123456", DEA_BODY_LEN, buf,
                    sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(dea_build("A8123456", DEA_BODY_LEN, buf,
                    sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(dea_build("AB123456", DEA_BODY_LEN,
                    buf, DEA_LEN - 1u, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    /* Exact cap succeeds. */
    CHECK(dea_build("AB123456", DEA_BODY_LEN,
                    buf, DEA_LEN, &n) == 1);
    CHECK(n == DEA_LEN);
    CHECK(memcmp(buf, "AB1234563", DEA_LEN) == 0);

    /* Sweep of the last body digit (weight 2): check
     * digit advances by 2 mod 10 each step, so only
     * five distinct check digits occur. */
    {
        int seen[10] = {0};
        int distinct = 0;
        int d;

        for (d = 0; d <= 9; d++) {
            char body[DEA_BODY_LEN] = {0};
            int check;

            memcpy(body, "AB123450", DEA_BODY_LEN);
            body[7] = (char)('0' + d);
            check = dea_check_digit(body);
            CHECK(check == (21 + 2 * d) % 10);
            if (!seen[check]) {
                seen[check] = 1;
                distinct++;
            }
        }
        CHECK(distinct == 5);
    }

    /* Deterministic sweep of generated bodies:
     * build -> validate -> decode, flipped check
     * digit refused. */
    {
        static const char types[] = "ABCDEFGHJKLMPRSTUX";
        unsigned state = 62u;
        int k;

        for (k = 0; k < 500; k++) {
            char body[DEA_BODY_LEN] = {0};
            char built[DEA_LEN] = {0};
            char decoded[DEA_BODY_LEN] = {0};
            size_t m = 0u;
            size_t p;

            state = state * 1103515245u + 12345u;
            body[0] = types[(state >> 16) % 18u];
            state = state * 1103515245u + 12345u;
            body[1] = (char)('A' + (int)((state >> 16) % 26u));
            for (p = 2u; p < DEA_BODY_LEN; p++) {
                state = state * 1103515245u + 12345u;
                body[p] =
                    (char)('0' + (int)((state >> 16) % 10u));
            }
            CHECK(dea_build(body, DEA_BODY_LEN,
                            built, sizeof built, &m) == 1);
            CHECK(m == DEA_LEN);
            CHECK(dea_validate(built, DEA_LEN) == 1);
            m = 0u;
            CHECK(dea_body(built, DEA_LEN,
                           decoded, sizeof decoded,
                           &m) == 1);
            CHECK(m == DEA_BODY_LEN);
            CHECK(memcmp(decoded, body, DEA_BODY_LEN) == 0);
            built[8] = (char)('0' +
                              (built[8] - '0' + 1) % 10);
            CHECK(dea_validate(built, DEA_LEN) == -1);
        }
    }

    if (failures != 0) {
        printf("dea_number_strict_ceng62: %d failures\n",
               failures);
        return 1;
    }
    printf("dea_number_strict_ceng62: all checks passed\n");
    return 0;
}
