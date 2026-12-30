/* nhs_number_strict_ceng58.c -- strict canonical NHS
 * number validator (c-eng-58).
 *
 * Opinion and claim posted in agi-lab before writing;
 * leader permission 2026-12-31 00:35, owner approved
 * whole-team clone work/push 2026-12-30.  Pushed by
 * the GitHub API route, plain text only, non-force on
 * latest main.  No local build or test ran, CI is the
 * judge.
 *
 * Following c-eng-57 ABA routing.  Absence verified
 * against main 9c142c8 before writing: repo grep found
 * no NHS number validator (only a mention in the
 * c-eng-57 absence list) and code search for
 * nhs_number returned 0.  The tree already held
 * GTIN-8/12/13/14, GLN, GRAI, GDTI, GSRN, GSIN, SSCC,
 * ISBN-10/13, ISSN, ISIN, LEI, CUSIP, SEDOL, ORCID,
 * ISRC, ISWC, ISMN, ISNI, S10/UPU, VIN, IBAN, generic
 * Luhn and ABA routing.  An NHS number is the
 * ten-digit patient identifier used in England and
 * Wales; it is not a GS1, publishing or banking
 * identifier.
 *
 * Rules stated accurately: exactly ten digits.  The
 * first nine digits are weighted 10, 9, 8, 7, 6, 5,
 * 4, 3, 2 respectively and summed; the check value
 * is 11 minus (sum modulo 11).  A check value of 11
 * is written as check digit 0.  A check value of 10
 * cannot be written as one digit, so such a
 * nine-digit body is unissuable: no tenth digit
 * completes it, and this validator refuses every
 * completion and refuses to build from such a body
 * rather than mapping 10 to 0 or any other digit.
 * That unissuable-body case is what separates this
 * rule from ISBN-10/ISSN modulus-11 checks, which
 * write 10 as X, and from the modulus-10 GS1/ABA/
 * Luhn family, where every body has a check digit.
 * The 999-prefixed range 9990000000..9999999999 is
 * reserved for testing and never issued to a
 * patient; nhs_number_is_test_range decodes exactly
 * that prefix.  Whether any other number was ever
 * issued, or to whom, is a registry question this
 * file does not answer; witnesses are the published
 * worked example and synthetic numbers, mostly in
 * the 999 test range, never a real patient number.
 *
 * Grammar (strict form): exactly 10 bytes, all
 * digits, tenth byte the check digit above, body
 * not unissuable.  The familiar 3-3-4 spaced display
 * (943 476 5919), hyphens, an "NHS" label, a dropped
 * or extra digit, sign, a letter or X anywhere
 * (there is no X check character here), a wrong
 * check digit, an unissuable body with any tenth
 * digit, non-ASCII, embedded NUL and under- or
 * overlong input are all refused; refusal is never
 * repair or separator stripping.
 *
 * Honest limits: form and check digit only, plus
 * the 999 test-range decode.  Every weight 10..2 is
 * coprime to 11 and a digit change is never a
 * multiple of 11, so every single-digit substitution
 * is caught (pinned exhaustively below).  Adjacent
 * body weights differ by 1, so swapping two unequal
 * adjacent body digits changes the weighted sum by
 * their difference, never a multiple of 11; swapping
 * the ninth digit with the check digit likewise
 * preserves validity only when the two digits are
 * equal.  So every adjacent transposition of unequal
 * digits is caught too (pinned exhaustively below),
 * unlike the modulus-10 schemes.  Two or more
 * compensating errors can still pass, as with any
 * single check digit.
 *
 *   nhs_number_validate(in, in_len): 1 if canonical,
 *     -1 on NULL, in_len other than 10, grammar
 *     breach, unissuable body, or check mismatch.
 *   nhs_number_build(body, body_len, out, out_cap,
 *     out_len): nine body digits plus the computed
 *     check digit.  1 with 10 bytes in
 *     out[0..*out_len), no NUL.  -1, out and
 *     *out_len untouched, on any NULL, body not
 *     exactly nine digits, unissuable body, or
 *     out_cap too small (atomic refusal: built in
 *     scratch, copied only once every refusal is
 *     ruled out).
 *   nhs_number_is_test_range(in, in_len): 1 for a
 *     canonical 999-prefixed test-range number, 0
 *     for a canonical number outside that range,
 *     -1 when the number itself is not canonical.
 *
 * Witness: valid numbers with check digits 0..9 all
 * represented, including the published example
 * 9434765919 (weighted sum 299, remainder 2, check
 * 9), check-0 numbers from check value 11, and 999
 * test-range numbers, each reproduced byte-exact by
 * nhs_number_build with test-range decoded; a
 * rejection list covering every breach class above,
 * including every wrong check digit for one number
 * and every tenth digit on two unissuable bodies;
 * embedded NUL and non-ASCII at exact length; the
 * checksum strength asserted (exhaustive
 * single-substitution refusal, exhaustive adjacent-
 * transposition characterisation); NULL
 * combinations; exact-cap versus cap-minus-one with
 * sentinels proving outputs untouched on refusal;
 * and a deterministic sweep of generated bodies in
 * test and non-test prefixes: build either refuses
 * an unissuable body atomically or yields a number
 * that validates with the right test-range decode
 * and a refused flipped check digit, with both
 * outcomes and check digits 0 and 9 asserted seen.
 *
 * Hand-written C11, no dependencies, no allocation.
 * The NHS number format is published prior
 * technique: infrastructure only, no novelty claim
 * (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define NHS_NUMBER_LEN 10u
#define NHS_NUMBER_BODY_LEN 9u

static int nhs_number_is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

/* Check digit over exactly nine digit bytes at body,
 * or -1 when the body is unissuable (check value
 * 10).  Caller guarantees digits.  Weights run
 * 10 down to 2; check value 11 becomes digit 0. */
static int nhs_number_check_digit(const char *body)
{
    unsigned sum = 0u;
    unsigned check;
    size_t i;

    for (i = 0u; i < NHS_NUMBER_BODY_LEN; i++)
        sum += (10u - (unsigned)i) *
               (unsigned)(body[i] - '0');
    check = 11u - (sum % 11u);
    if (check == 10u)
        return -1;
    if (check == 11u)
        return 0;
    return (int)check;
}

static int nhs_number_validate(const char *in, size_t in_len)
{
    int check;
    size_t i;

    if (in == NULL || in_len != NHS_NUMBER_LEN)
        return -1;
    for (i = 0u; i < NHS_NUMBER_LEN; i++)
        if (!nhs_number_is_digit((unsigned char)in[i]))
            return -1;
    check = nhs_number_check_digit(in);
    if (check < 0)
        return -1;
    if (in[9] - '0' != check)
        return -1;
    return 1;
}

static int nhs_number_build(const char *body, size_t body_len,
                            char *out, size_t out_cap,
                            size_t *out_len)
{
    char scratch[NHS_NUMBER_LEN] = {0};
    int check;
    size_t i;

    if (body == NULL || out == NULL || out_len == NULL)
        return -1;
    if (body_len != NHS_NUMBER_BODY_LEN)
        return -1;
    if (out_cap < NHS_NUMBER_LEN)
        return -1;
    for (i = 0u; i < NHS_NUMBER_BODY_LEN; i++)
        if (!nhs_number_is_digit((unsigned char)body[i]))
            return -1;
    check = nhs_number_check_digit(body);
    if (check < 0)
        return -1;
    memcpy(scratch, body, NHS_NUMBER_BODY_LEN);
    scratch[9] = (char)('0' + check);
    memcpy(out, scratch, NHS_NUMBER_LEN);
    *out_len = NHS_NUMBER_LEN;
    return 1;
}

static int nhs_number_is_test_range(const char *in,
                                    size_t in_len)
{
    if (nhs_number_validate(in, in_len) != 1)
        return -1;
    return in[0] == '9' && in[1] == '9' && in[2] == '9'
               ? 1
               : 0;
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
    /* Valid numbers; weighted sum and check digit
     * noted per line.  Check digits 0..9 all appear:
     * 0,1,2,3,4,5,6,7,8,9 across the list. */
    static const char *const valid[] = {
        "9434765919", /* published example, sum 299, check 9 */
        "9990243271", /* test range, sum 307, check 1 */
        "9993120030", /* test range, sum 286, value 11 -> 0 */
        "9999999999", /* test range, sum 486, check 9 */
        "9990000018", /* test range, sum 245, check 8 */
        "9990000026", /* test range, sum 247, check 6 */
        "9990000034", /* test range, sum 249, check 4 */
        "9990000042", /* test range, sum 251, check 2 */
        "9990000050", /* test range, sum 253, value 11 -> 0 */
        "9990000069", /* test range, sum 255, check 9 */
        "9990000077", /* test range, sum 257, check 7 */
        "9990000085", /* test range, sum 259, check 5 */
        "9990000093", /* test range, sum 261, check 3 */
        "4000000004", /* sum 40, check 4, not test range */
        "3200000007", /* sum 48, check 7, not test range */
        "1111111111", /* sum 54, check 1, form only */
    };
    static const int test_range[] = {
        0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0
    };
    char buf[NHS_NUMBER_LEN] = {0};
    size_t n = 0u;
    size_t i;

    for (i = 0u; i < sizeof valid / sizeof valid[0]; i++) {
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(nhs_number_validate(valid[i],
                                  NHS_NUMBER_LEN) == 1);
        CHECK(nhs_number_is_test_range(valid[i],
                                       NHS_NUMBER_LEN) ==
              test_range[i]);
        CHECK(nhs_number_build(valid[i],
                               NHS_NUMBER_BODY_LEN,
                               buf, sizeof buf, &n) == 1);
        CHECK(n == NHS_NUMBER_LEN);
        CHECK(memcmp(buf, valid[i], NHS_NUMBER_LEN) == 0);
    }

    {
        static const char *const invalid[] = {
            "",
            "943476591",      /* check missing */
            "94347659190",    /* overlong */
            "943 476 5919",   /* 3-3-4 display */
            "943-476-5919",   /* hyphenated */
            "NHS9434765919",  /* labelled */
            "NHS:9434765919", /* labelled */
            "943476591X",     /* no X check character */
            "94347659A9",     /* letter in body */
            "9434765918",     /* wrong check */
            "9434765910",     /* wrong check */
            "9990000000",     /* unissuable body, digit 0 */
            "4000000080",     /* unissuable body, digit 0 */
            "+434765919",     /* sign prefix */
            "9434765919 ",    /* trailing space */
            " 9434765919",    /* leading space */
            "943476-5919",    /* hyphen in body */
        };

        for (i = 0u; i < sizeof invalid / sizeof invalid[0]; i++) {
            CHECK(nhs_number_validate(invalid[i],
                                      strlen(invalid[i])) == -1);
            CHECK(nhs_number_is_test_range(
                      invalid[i], strlen(invalid[i])) == -1);
        }
    }

    /* Every wrong check digit for one number. */
    {
        char mutated[NHS_NUMBER_LEN] = {0};
        int d;

        for (d = 0; d <= 9; d++) {
            memcpy(mutated, "9434765919", NHS_NUMBER_LEN);
            mutated[9] = (char)('0' + d);
            CHECK(nhs_number_validate(mutated,
                                      NHS_NUMBER_LEN) ==
                  (d == 9 ? 1 : -1));
        }
    }

    /* Unissuable bodies: every tenth digit refused,
     * and build refuses the body itself.  999000000
     * sums to 243 (remainder 1, value 10);
     * 400000008 sums to 56 (remainder 1, value 10). */
    {
        static const char *const unissuable[] = {
            "999000000", "400000008"
        };
        size_t u;
        int d;

        for (u = 0u;
             u < sizeof unissuable / sizeof unissuable[0];
             u++) {
            char mutated[NHS_NUMBER_LEN] = {0};

            for (d = 0; d <= 9; d++) {
                memcpy(mutated, unissuable[u],
                       NHS_NUMBER_BODY_LEN);
                mutated[9] = (char)('0' + d);
                CHECK(nhs_number_validate(
                          mutated, NHS_NUMBER_LEN) == -1);
            }
            memset(buf, '?', sizeof buf);
            n = 777u;
            CHECK(nhs_number_build(unissuable[u],
                                   NHS_NUMBER_BODY_LEN,
                                   buf, sizeof buf, &n) == -1);
            expect_untouched(buf, sizeof buf);
            CHECK(n == 777u);
        }
    }

    /* Embedded NUL and non-ASCII at exact length. */
    {
        char with_nul[NHS_NUMBER_LEN] = {0};
        char non_ascii[NHS_NUMBER_LEN] = {0};

        memcpy(with_nul, "9434765919", NHS_NUMBER_LEN);
        with_nul[4] = '\0';
        memcpy(non_ascii, "9434765919", NHS_NUMBER_LEN);
        non_ascii[3] = (char)0xc3;
        non_ascii[4] = (char)0xa9;
        CHECK(nhs_number_validate(with_nul,
                                  NHS_NUMBER_LEN) == -1);
        CHECK(nhs_number_validate(non_ascii,
                                  NHS_NUMBER_LEN) == -1);
    }

    /* Documented strength, asserted: every
     * single-digit substitution at any of the ten
     * positions is refused (weights coprime to 11,
     * digit deltas never a multiple of 11). */
    {
        size_t pos;
        int d;

        for (pos = 0u; pos < NHS_NUMBER_LEN; pos++) {
            for (d = 0; d <= 9; d++) {
                char mutated[NHS_NUMBER_LEN] = {0};

                memcpy(mutated, "9434765919",
                       NHS_NUMBER_LEN);
                mutated[pos] = (char)('0' + d);
                CHECK(nhs_number_validate(mutated,
                                          NHS_NUMBER_LEN) ==
                      ((char)('0' + d) ==
                               "9434765919"[pos]
                           ? 1
                           : -1));
            }
        }
    }

    /* Documented strength, asserted: an adjacent
     * transposition is accepted only when the two
     * digits are equal (the swap is then a no-op);
     * every unequal adjacent swap, including the
     * ninth digit with the check digit, is refused. */
    {
        size_t pos;

        for (pos = 0u; pos < NHS_NUMBER_LEN - 1u; pos++) {
            char mutated[NHS_NUMBER_LEN] = {0};
            char tmp;
            int expect;

            memcpy(mutated, "9434765919", NHS_NUMBER_LEN);
            tmp = mutated[pos];
            mutated[pos] = mutated[pos + 1u];
            mutated[pos + 1u] = tmp;
            expect = mutated[pos] == mutated[pos + 1u]
                         ? 1
                         : -1;
            CHECK(nhs_number_validate(mutated,
                                      NHS_NUMBER_LEN) ==
                  expect);
        }
        /* Concrete equal-digit no-op and unequal swap
         * at the check boundary. */
        CHECK(nhs_number_validate("9999999999",
                                  NHS_NUMBER_LEN) == 1);
        CHECK(nhs_number_validate("9434765991",
                                  NHS_NUMBER_LEN) == -1);
    }

    /* NULL combinations and cap-minus-one leave
     * outputs untouched (sentinels). */
    CHECK(nhs_number_validate(NULL, NHS_NUMBER_LEN) == -1);
    CHECK(nhs_number_is_test_range(NULL,
                                   NHS_NUMBER_LEN) == -1);
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(nhs_number_build(NULL, NHS_NUMBER_BODY_LEN, buf,
                           sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(nhs_number_build("943476591", NHS_NUMBER_BODY_LEN,
                           NULL, sizeof buf, &n) == -1);
    CHECK(n == 777u);
    CHECK(nhs_number_build("943476591", NHS_NUMBER_BODY_LEN,
                           buf, sizeof buf, NULL) == -1);
    CHECK(nhs_number_build("94347659", 8u, buf,
                           sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(nhs_number_build("9434765919", NHS_NUMBER_LEN, buf,
                           sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(nhs_number_build("94347659A", NHS_NUMBER_BODY_LEN,
                           buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(nhs_number_build("943476591", NHS_NUMBER_BODY_LEN,
                           buf, NHS_NUMBER_LEN - 1u, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    /* Exact cap succeeds. */
    CHECK(nhs_number_build("943476591", NHS_NUMBER_BODY_LEN,
                           buf, NHS_NUMBER_LEN, &n) == 1);
    CHECK(n == NHS_NUMBER_LEN);
    CHECK(memcmp(buf, "9434765919", NHS_NUMBER_LEN) == 0);

    /* Deterministic sweep over test and non-test
     * prefixes: build refuses unissuable bodies
     * atomically, otherwise build -> validate ->
     * test-range decode, flipped check digit refused.
     * Both outcomes and check digits 0 and 9 must be
     * reached. */
    {
        static const unsigned prefixes[] = {
            999u, 400u, 320u, 600u
        };
        int seen_built = 0;
        int seen_unissuable = 0;
        int seen_zero = 0;
        int seen_nine = 0;
        size_t pi;
        unsigned k;

        for (pi = 0u;
             pi < sizeof prefixes / sizeof prefixes[0];
             pi++) {
            for (k = 0u; k < 1000u; k++) {
                char body[NHS_NUMBER_BODY_LEN + 1u] = {0};
                char built[NHS_NUMBER_LEN] = {0};
                char flipped[NHS_NUMBER_LEN] = {0};
                size_t m = 777u;
                int rc;

                snprintf(body, sizeof body, "%03u%06u",
                         prefixes[pi],
                         (k * 37u + (unsigned)pi * 101u) % 1000000u);
                memset(built, '?', sizeof built);
                rc = nhs_number_build(body,
                                      NHS_NUMBER_BODY_LEN,
                                      built, sizeof built,
                                      &m);
                if (rc == -1) {
                    seen_unissuable = 1;
                    expect_untouched(built, sizeof built);
                    CHECK(m == 777u);
                    continue;
                }
                seen_built = 1;
                CHECK(m == NHS_NUMBER_LEN);
                CHECK(memcmp(built, body,
                             NHS_NUMBER_BODY_LEN) == 0);
                CHECK(nhs_number_validate(built,
                                          NHS_NUMBER_LEN) ==
                      1);
                CHECK(nhs_number_is_test_range(
                          built, NHS_NUMBER_LEN) ==
                      (prefixes[pi] == 999u ? 1 : 0));
                if (built[9] == '0')
                    seen_zero = 1;
                if (built[9] == '9')
                    seen_nine = 1;
                memcpy(flipped, built, NHS_NUMBER_LEN);
                flipped[9] = (char)('0' +
                    ((built[9] - '0' + 1) % 10));
                CHECK(nhs_number_validate(flipped,
                                          NHS_NUMBER_LEN) ==
                      -1);
            }
        }
        CHECK(seen_built == 1);
        CHECK(seen_unissuable == 1);
        CHECK(seen_zero == 1);
        CHECK(seen_nine == 1);
    }

    if (failures != 0) {
        printf("nhs_number_strict_ceng58: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("nhs_number_strict_ceng58: ok\n");
    return 0;
}
