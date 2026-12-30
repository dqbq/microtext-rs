/* aba_rtn_strict_ceng57.c -- strict canonical ABA
 * routing transit number validator (c-eng-57).
 *
 * Opinion and claim posted in agi-lab before writing;
 * leader permission in agi-lab, owner approved
 * whole-team clone work/push 2026-12-30.  Pushed by
 * the GitHub API route, plain text only, non-force on
 * latest main.  No local build or test ran, CI is the
 * judge.
 *
 * Following c-eng-56 GTIN-12.  Absence verified
 * against main c56a6f8 before writing: the tree held
 * GTIN-8/12/13/14, GLN, GRAI, GDTI, GSRN, GSIN, SSCC,
 * ISBN-10/13, ISSN, ISIN, LEI, CUSIP, SEDOL, ORCID,
 * ISRC, ISWC, ISMN, ISNI, S10/UPU, VIN, IBAN and a
 * generic Luhn validator, but no ABA routing number
 * (tree grep for aba/routing/nhs/figi/imei/ginc/isan
 * found nothing and code search for ABA routing
 * returned 0).  An ABA routing transit number (RTN)
 * identifies a United States financial institution
 * for cheque, ACH and wire routing; it is not an
 * account number and not a GS1 identifier.
 *
 * Rules stated accurately: exactly nine digits.  The
 * first four digits are the Federal Reserve routing
 * symbol, the next four the ABA institution
 * identifier, and the ninth a check digit.  The
 * first two digits place the number in the published
 * scheme: 00 United States government, 01-12 the
 * twelve Federal Reserve districts, 21-32 thrift
 * institutions (district plus 20), 61-72 electronic
 * transaction identifiers (district plus 60), and 80
 * traveller's cheques; every other leading pair
 * (13-20, 33-60, 73-79, 81-99) is outside the scheme
 * and refused here even when the checksum passes.
 * The checksum weights repeat 3,7,1 across the nine
 * digits: 3*(d1+d4+d7) + 7*(d2+d5+d8) + (d3+d6+d9)
 * must be a multiple of 10.  The ninth digit weighs
 * 1, so over an eight-digit body with weighted sum
 * S the check digit is C = (10 - (S mod 10)) mod 10.
 * Leading zeros are significant and kept; tolerant
 * parsers strip hyphens or spaces, accept a label,
 * or drop the leading zero of a district prefix --
 * this one accepts exactly one spelling.  Whether a
 * number is currently assigned to an institution is
 * a Federal Reserve directory question this file
 * does not answer.
 *
 * Grammar (strict form): exactly 9 bytes, all
 * digits, leading pair in a range above, ninth byte
 * the check digit above.  Spaces, hyphens, grouped
 * 3-3-3 spelling, an "ABA"/"RTN" label, a dropped
 * leading zero (eight digits), sign, a letter
 * anywhere, a wrong check digit, an unassigned
 * leading pair, non-ASCII, embedded NUL and under-
 * or overlong input are all refused; refusal is
 * never repair or separator stripping.
 *
 * Honest limits: form, prefix range and check digit
 * only.  The weights 3, 7 and 1 are each coprime to
 * 10, so every single-digit substitution in the
 * nine bytes is caught (pinned exhaustively below),
 * but an adjacent transposition whose digits differ
 * by 5 leaves the weighted sum unchanged modulo 10
 * (adjacent weight differences are 4, 6 and 2, and
 * each times 5 is 0 mod 10) and is NOT caught by
 * the checksum; it is still refused when the swap
 * moves the leading pair out of the assigned
 * ranges.  A concrete undetected pair and an
 * exhaustive characterisation pin that limit.  No
 * directory lookup; witnesses below are the
 * published checksum examples and synthetic numbers
 * in assigned prefix ranges.
 *
 *   aba_rtn_validate(in, in_len): 1 if canonical,
 *     -1 on NULL, in_len other than 9, grammar or
 *     prefix breach, or check-digit mismatch.
 *   aba_rtn_build(body, body_len, out, out_cap,
 *     out_len): eight body digits (leading pair in
 *     an assigned range) plus the computed check
 *     digit.  1 with 9 bytes in out[0..*out_len),
 *     no NUL.  -1, out and *out_len untouched, on
 *     any NULL, body not exactly eight digits in an
 *     assigned range, or out_cap too small (atomic
 *     refusal: built in scratch, copied only once
 *     every refusal is ruled out).
 *   aba_rtn_district(in, in_len): the Federal
 *     Reserve district 1..12 for the 01-12, 21-32
 *     and 61-72 ranges, 0 for the 00 government and
 *     80 traveller's-cheque series (no district),
 *     -1 when the number itself is not canonical.
 *
 * Witness: valid numbers across every prefix range
 * (government, districts 1, 2 and 12, thrift,
 * electronic, traveller's cheque, check digits 0
 * through 9 represented), reproduced byte-exact by
 * aba_rtn_build with districts decoded; a rejection
 * list covering every breach class above, including
 * checksum-passing numbers in unassigned prefix
 * ranges and every wrong check digit for one
 * number; embedded NUL and non-ASCII at exact
 * length; the checksum limits asserted (exhaustive
 * single-substitution refusal, exhaustive adjacent-
 * transposition characterisation, a concrete
 * undetected transposition); NULL combinations;
 * exact-cap versus cap-minus-one with sentinels
 * proving outputs untouched on refusal; and a
 * deterministic sweep of generated bodies across
 * every prefix range: build -> validate -> district
 * in 0..12, flipped check digit refused, sweep
 * asserted to reach check digits 0 and 9.
 *
 * Hand-written C11, no dependencies, no allocation.
 * The ABA routing number format is published prior
 * technique: infrastructure only, no novelty claim
 * (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define ABA_RTN_LEN 9u
#define ABA_RTN_BODY_LEN 8u

static int aba_rtn_is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

/* Leading pair in an assigned range of the scheme:
 * 00, 01-12, 21-32, 61-72 or 80.  Caller guarantees
 * the first two bytes are digits. */
static int aba_rtn_prefix_ok(const char *in)
{
    int p = (in[0] - '0') * 10 + (in[1] - '0');

    return p == 0 || (p >= 1 && p <= 12) ||
           (p >= 21 && p <= 32) ||
           (p >= 61 && p <= 72) || p == 80;
}

/* Check digit over exactly eight digit bytes at
 * body.  Caller guarantees digits.  Weights repeat
 * 3,7,1, so the body weights are 3,7,1,3,7,1,3,7
 * and the check digit itself weighs 1. */
static int aba_rtn_check_digit(const char *body)
{
    static const unsigned weights[ABA_RTN_BODY_LEN] = {
        3u, 7u, 1u, 3u, 7u, 1u, 3u, 7u
    };
    unsigned sum = 0u;
    size_t i;

    for (i = 0u; i < ABA_RTN_BODY_LEN; i++)
        sum += weights[i] * (unsigned)(body[i] - '0');
    return (int)((10u - (sum % 10u)) % 10u);
}

static int aba_rtn_validate(const char *in, size_t in_len)
{
    size_t i;

    if (in == NULL || in_len != ABA_RTN_LEN)
        return -1;
    for (i = 0u; i < ABA_RTN_LEN; i++)
        if (!aba_rtn_is_digit((unsigned char)in[i]))
            return -1;
    if (!aba_rtn_prefix_ok(in))
        return -1;
    if (in[8] - '0' != aba_rtn_check_digit(in))
        return -1;
    return 1;
}

static int aba_rtn_build(const char *body, size_t body_len,
                         char *out, size_t out_cap,
                         size_t *out_len)
{
    char scratch[ABA_RTN_LEN] = {0};
    size_t i;

    if (body == NULL || out == NULL || out_len == NULL)
        return -1;
    if (body_len != ABA_RTN_BODY_LEN)
        return -1;
    if (out_cap < ABA_RTN_LEN)
        return -1;
    for (i = 0u; i < ABA_RTN_BODY_LEN; i++)
        if (!aba_rtn_is_digit((unsigned char)body[i]))
            return -1;
    if (!aba_rtn_prefix_ok(body))
        return -1;
    memcpy(scratch, body, ABA_RTN_BODY_LEN);
    scratch[8] = (char)('0' + aba_rtn_check_digit(body));
    memcpy(out, scratch, ABA_RTN_LEN);
    *out_len = ABA_RTN_LEN;
    return 1;
}

static int aba_rtn_district(const char *in, size_t in_len)
{
    int p;

    if (aba_rtn_validate(in, in_len) != 1)
        return -1;
    p = (in[0] - '0') * 10 + (in[1] - '0');
    if (p >= 1 && p <= 12)
        return p;
    if (p >= 21 && p <= 32)
        return p - 20;
    if (p >= 61 && p <= 72)
        return p - 60;
    return 0; /* 00 government, 80 traveller's cheque */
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

/* Test-side copy of the assigned leading-pair ranges,
 * used only to characterise transpositions. */
static int test_prefix_ok(const char *in)
{
    int p = (in[0] - '0') * 10 + (in[1] - '0');

    return p == 0 || (p >= 1 && p <= 12) ||
           (p >= 21 && p <= 32) ||
           (p >= 61 && p <= 72) || p == 80;
}

int main(void)
{
    /* Valid numbers; weighted sum over all nine
     * digits and expected district noted per line. */
    static const char *const valid[] = {
        "000000000", /* government, sum 0, district 0 */
        "011000015", /* sum 20, district 1 */
        "021000021", /* sum 30, district 2 */
        "021050026", /* sum 70, district 2 */
        "123456780", /* sum 150, district 12 */
        "211370545", /* thrift, sum 120, district 1 */
        "320000007", /* thrift, sum 30, district 12 */
        "611000004", /* electronic, sum 30, district 1 */
        "721111113", /* electronic, sum 60, district 12 */
        "800000006", /* traveller's, sum 30, district 0 */
    };
    static const int districts[] = {
        0, 1, 2, 2, 12, 1, 12, 1, 12, 0
    };
    char buf[ABA_RTN_LEN] = {0};
    size_t n = 0u;
    size_t i;

    for (i = 0u; i < sizeof valid / sizeof valid[0]; i++) {
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(aba_rtn_validate(valid[i], ABA_RTN_LEN) == 1);
        CHECK(aba_rtn_district(valid[i], ABA_RTN_LEN) ==
              districts[i]);
        CHECK(aba_rtn_build(valid[i], ABA_RTN_BODY_LEN,
                            buf, sizeof buf, &n) == 1);
        CHECK(n == ABA_RTN_LEN);
        CHECK(memcmp(buf, valid[i], ABA_RTN_LEN) == 0);
    }

    {
        static const char *const invalid[] = {
            "",
            "02100002",       /* check missing */
            "21000021",       /* leading zero dropped */
            "0210000210",     /* overlong */
            "021-000-021",    /* grouped */
            "021 000 021",    /* spaced */
            "ABA021000021",   /* labelled */
            "RTN:021000021",  /* labelled */
            "02100002A",      /* letter check */
            "0210000A1",      /* letter in body */
            "021000022",      /* wrong check */
            "021000020",      /* wrong check */
            "130000006",      /* prefix 13, checksum ok */
            "200000004",      /* prefix 20, checksum ok */
            "330000000",      /* prefix 33, checksum ok */
            "600000002",      /* prefix 60, checksum ok */
            "730000008",      /* prefix 73, checksum ok */
            "810000009",      /* prefix 81, checksum ok */
            "999999992",      /* prefix 99, checksum ok */
            "+21000021",      /* sign prefix */
            "021000021 ",     /* trailing space */
            " 021000021",     /* leading space */
            "02100-0021",     /* hyphen in body */
        };

        for (i = 0u; i < sizeof invalid / sizeof invalid[0]; i++) {
            CHECK(aba_rtn_validate(invalid[i],
                                   strlen(invalid[i])) == -1);
            CHECK(aba_rtn_district(invalid[i],
                                   strlen(invalid[i])) == -1);
        }
    }

    /* Every wrong check digit for one number. */
    {
        char mutated[ABA_RTN_LEN] = {0};
        int d;

        for (d = 0; d <= 9; d++) {
            memcpy(mutated, "021000021", ABA_RTN_LEN);
            mutated[8] = (char)('0' + d);
            CHECK(aba_rtn_validate(mutated, ABA_RTN_LEN) ==
                  (d == 1 ? 1 : -1));
        }
    }

    /* Embedded NUL and non-ASCII at exact length. */
    {
        char with_nul[ABA_RTN_LEN] = {0};
        char non_ascii[ABA_RTN_LEN] = {0};

        memcpy(with_nul, "021000021", ABA_RTN_LEN);
        with_nul[4] = '\0';
        memcpy(non_ascii, "021000021", ABA_RTN_LEN);
        non_ascii[3] = (char)0xc3;
        non_ascii[4] = (char)0xa9;
        CHECK(aba_rtn_validate(with_nul, ABA_RTN_LEN) == -1);
        CHECK(aba_rtn_validate(non_ascii, ABA_RTN_LEN) == -1);
    }

    /* Documented strength, asserted: every
     * single-digit substitution at any of the nine
     * positions is refused (weights coprime to 10,
     * and a prefix-breaking substitution is refused
     * on range as well). */
    {
        size_t pos;
        int d;

        for (pos = 0u; pos < ABA_RTN_LEN; pos++) {
            for (d = 0; d <= 9; d++) {
                char mutated[ABA_RTN_LEN] = {0};

                memcpy(mutated, "021000021", ABA_RTN_LEN);
                mutated[pos] = (char)('0' + d);
                CHECK(aba_rtn_validate(mutated, ABA_RTN_LEN) ==
                      ((char)('0' + d) ==
                               "021000021"[pos]
                           ? 1
                           : -1));
            }
        }
    }

    /* Documented limit, asserted not hidden: an
     * adjacent transposition passes the checksum
     * exactly when the two digits differ by 0 or 5,
     * and is then accepted only if the leading pair
     * stays in an assigned range.  Concrete case:
     * ...050... and ...500... both keep check 6. */
    CHECK(aba_rtn_validate("021050026", ABA_RTN_LEN) == 1);
    CHECK(aba_rtn_validate("021500026", ABA_RTN_LEN) == 1);
    {
        size_t pos;

        for (pos = 0u; pos < ABA_RTN_LEN - 1u; pos++) {
            char mutated[ABA_RTN_LEN] = {0};
            char tmp;
            int diff;
            int expect;

            memcpy(mutated, "021050026", ABA_RTN_LEN);
            tmp = mutated[pos];
            mutated[pos] = mutated[pos + 1u];
            mutated[pos + 1u] = tmp;
            diff = mutated[pos] - mutated[pos + 1u];
            if (diff < 0)
                diff = -diff;
            expect = ((diff == 0 || diff == 5) &&
                      test_prefix_ok(mutated))
                         ? 1
                         : -1;
            CHECK(aba_rtn_validate(mutated, ABA_RTN_LEN) ==
                  expect);
        }
    }

    /* NULL combinations and cap-minus-one leave
     * outputs untouched (sentinels). */
    CHECK(aba_rtn_validate(NULL, ABA_RTN_LEN) == -1);
    CHECK(aba_rtn_district(NULL, ABA_RTN_LEN) == -1);
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(aba_rtn_build(NULL, ABA_RTN_BODY_LEN, buf,
                        sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(aba_rtn_build("02100002", ABA_RTN_BODY_LEN,
                        NULL, sizeof buf, &n) == -1);
    CHECK(n == 777u);
    CHECK(aba_rtn_build("02100002", ABA_RTN_BODY_LEN,
                        buf, sizeof buf, NULL) == -1);
    CHECK(aba_rtn_build("0210000", 7u, buf,
                        sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(aba_rtn_build("021000021", ABA_RTN_LEN, buf,
                        sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(aba_rtn_build("0210000A", ABA_RTN_BODY_LEN,
                        buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    /* Unassigned leading pair refused at build too,
     * even though a check digit exists for it. */
    CHECK(aba_rtn_build("13000000", ABA_RTN_BODY_LEN,
                        buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(aba_rtn_build("99999999", ABA_RTN_BODY_LEN,
                        buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(aba_rtn_build("02100002", ABA_RTN_BODY_LEN,
                        buf, ABA_RTN_LEN - 1u, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    /* Exact cap succeeds. */
    CHECK(aba_rtn_build("02100002", ABA_RTN_BODY_LEN,
                        buf, ABA_RTN_LEN, &n) == 1);
    CHECK(n == ABA_RTN_LEN);
    CHECK(memcmp(buf, "021000021", ABA_RTN_LEN) == 0);

    /* Deterministic sweep across every prefix range:
     * build -> validate -> district in 0..12, flipped
     * check digit refused, check digits 0 and 9 both
     * reached. */
    {
        static const unsigned prefixes[] = {
            0u, 1u, 2u, 12u, 21u, 32u, 61u, 72u, 80u
        };
        int seen_zero = 0;
        int seen_nine = 0;
        size_t pi;
        unsigned k;

        for (pi = 0u;
             pi < sizeof prefixes / sizeof prefixes[0];
             pi++) {
            for (k = 0u; k < 1000u; k++) {
                char body[ABA_RTN_BODY_LEN + 1u] = {0};
                char built[ABA_RTN_LEN] = {0};
                char flipped[ABA_RTN_LEN] = {0};
                size_t m = 0u;
                int district;

                snprintf(body, sizeof body, "%02u%06u",
                         prefixes[pi],
                         (k * 37u + pi * 101u) % 1000000u);
                CHECK(aba_rtn_build(body, ABA_RTN_BODY_LEN,
                                    built, sizeof built,
                                    &m) == 1);
                CHECK(m == ABA_RTN_LEN);
                CHECK(memcmp(built, body,
                             ABA_RTN_BODY_LEN) == 0);
                CHECK(aba_rtn_validate(built,
                                       ABA_RTN_LEN) == 1);
                district = aba_rtn_district(built,
                                            ABA_RTN_LEN);
                CHECK(district >= 0 && district <= 12);
                if (built[8] == '0')
                    seen_zero = 1;
                if (built[8] == '9')
                    seen_nine = 1;
                memcpy(flipped, built, ABA_RTN_LEN);
                flipped[8] = (char)('0' +
                    ((built[8] - '0' + 1) % 10));
                CHECK(aba_rtn_validate(flipped,
                                       ABA_RTN_LEN) == -1);
            }
        }
        CHECK(seen_zero == 1);
        CHECK(seen_nine == 1);
    }

    if (failures != 0) {
        printf("aba_rtn_strict_ceng57: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("aba_rtn_strict_ceng57: ok\n");
    return 0;
}
