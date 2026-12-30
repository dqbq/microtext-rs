/* gtin12_strict_ceng56.c -- strict canonical GTIN-12
 * validator (c-eng-56).
 *
 * Opinion/claim posted in agi-lab (room 1) before
 * writing; leader permission posted, owner approved
 * whole-team clone work/push 2026-12-30.  The fresh
 * clone was flagged execution-risk, so this file was
 * written and pushed by the GitHub API route, plain
 * text only.  No local build or test ran, CI is the
 * judge.
 *
 * Following c-eng-55 GSIN morphology.  Absence
 * verified against main ab45dfe before writing: the
 * tree held GTIN-14 (ceng49), GTIN-8 (ceng50) and
 * EAN-13/GTIN-13 (ceng35) but no GTIN-12, and SSCC,
 * ISIN and LEI were already covered (ceng47, ceng37,
 * ceng38), so the uncovered check-digit identifier
 * with a distinct length is GTIN-12 -- the twelve
 * digits carried by a UPC-A barcode.  A GTIN-12
 * identifies a trade item; it is not a GTIN-8,
 * GTIN-13 or GTIN-14, and zero-padding it into one
 * of those lengths changes the identifier presented
 * here and is refused, never silently normalised.
 *
 * Rules stated accurately: exactly twelve digits --
 * an eleven-digit body (GS1 company prefix plus item
 * reference, split not in the code, leading zeros
 * significant and kept) and one GS1 modulus-10 check
 * digit.  Over the eleven body digits the weights
 * are 3,1,3,1,...,3 from the left (equivalently the
 * rightmost body digit weighs 3, alternating
 * leftwards, the GS1 rule for every length): the
 * opposite phase to the twelve-digit GLN/EAN-13/
 * GRAI/GDTI bodies and the sixteen-digit GSIN body,
 * the same phase as the seven-digit GTIN-8 body.
 * With S the weighted sum, the check digit is
 * C = (10 - (S mod 10)) mod 10.  In GS1 barcodes a
 * GTIN is carried under application identifier (01);
 * that rendering is offered but is NOT the stored
 * form and is refused by the validator.  Tolerant
 * parsers strip spaces or hyphens, accept a label,
 * or pad to thirteen/fourteen digits; this one
 * accepts exactly one spelling.  Whether a company
 * prefix is allocated or a product exists is a
 * registry question this file does not answer.
 *
 * Grammar (strict form): exactly 12 bytes, all
 * digits, last byte the check digit above.  Spaces,
 * hyphens, the "(01)" AI prefix, a bare "01" prefix,
 * a "GTIN-12"/"UPC-A" label, zero-padding to 13 or
 * 14 digits, sign, a letter anywhere, a wrong check
 * digit, non-ASCII, embedded NUL and under- or
 * overlong input are all refused; refusal is never
 * repair or separator stripping.
 *
 * Honest limits: form and check digit only.  The 1/3
 * weights are coprime to 10, so every single-digit
 * substitution in the twelve bytes is caught (pinned
 * exhaustively below), but an adjacent transposition
 * whose digits differ by 5 leaves the weighted sum
 * unchanged modulo 10 (weight difference 2,
 * 2*5 = 0 mod 10) and is NOT caught; a concrete
 * undetected pair and an exhaustive characterisation
 * pin that limit.  No registry lookup; every witness
 * below is synthetic.
 *
 *   gtin12_validate(in, in_len): 1 if canonical,
 *     -1 on NULL, in_len other than 12, grammar
 *     breach, or check-digit mismatch.
 *   gtin12_build(body, body_len, out, out_cap,
 *     out_len): eleven body digits plus the computed
 *     check digit.  1 with 12 bytes in
 *     out[0..*out_len), no NUL.  -1, out and *out_len
 *     untouched, on any NULL, body not exactly eleven
 *     digits, or out_cap too small (atomic refusal:
 *     built in scratch, copied only once every
 *     refusal is ruled out).
 *   gtin12_format_ai(in, in_len, out, out_cap,
 *     out_len): renders a canonical code as "(01)"
 *     plus the code, 16 bytes.  Same atomic-refusal
 *     contract; the AI form itself is NOT accepted
 *     by gtin12_validate.
 *
 * Witness: synthetic valid codes (check digits 2, 2,
 * 3, 7, 0 and 5; sequential, all-nine and
 * leading-zero bodies kept byte-exact), reproduced
 * byte-exact by gtin12_build and rendered byte-exact
 * in AI form; a rejection list covering every breach
 * class above, including AI-prefixed, bare-AI,
 * grouped, spaced, labelled and zero-padded
 * spellings and every wrong check digit for one
 * code; embedded NUL and non-ASCII at exact length;
 * the check-digit limits asserted (exhaustive
 * single-substitution refusal, exhaustive adjacent-
 * transposition characterisation, a concrete
 * undetected transposition); NULL combinations;
 * exact-cap versus cap-minus-one with sentinels
 * proving outputs untouched on refusal; and a
 * deterministic sweep of generated bodies:
 * build -> validate -> AI shape, flipped check digit
 * refused, sweep asserted to reach check digits 0
 * and 9.
 *
 * Hand-written C11, no dependencies, no allocation.
 * The GTIN-12 format is published prior technique:
 * infrastructure only, no novelty claim
 * (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define GTIN12_LEN 12u
#define GTIN12_BODY_LEN 11u
#define GTIN12_AI_PREFIX_LEN 4u
#define GTIN12_AI_LEN 16u

static int gtin12_is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

/* Check digit over exactly eleven digit bytes at
 * body.  Caller guarantees digits.  Weights
 * 3,1,...,3 from the left, so the rightmost body
 * digit weighs 3 (the GS1 rule). */
static int gtin12_check_digit(const char *body)
{
    unsigned sum = 0u;
    size_t i;

    for (i = 0u; i < GTIN12_BODY_LEN; i++)
        sum += ((i % 2u == 0u) ? 3u : 1u) *
               (unsigned)(body[i] - '0');
    return (int)((10u - (sum % 10u)) % 10u);
}

static int gtin12_validate(const char *in, size_t in_len)
{
    size_t i;

    if (in == NULL || in_len != GTIN12_LEN)
        return -1;
    for (i = 0u; i < GTIN12_LEN; i++)
        if (!gtin12_is_digit((unsigned char)in[i]))
            return -1;
    if (in[11] - '0' != gtin12_check_digit(in))
        return -1;
    return 1;
}

static int gtin12_build(const char *body, size_t body_len,
                        char *out, size_t out_cap,
                        size_t *out_len)
{
    char scratch[GTIN12_LEN] = {0};
    size_t i;

    if (body == NULL || out == NULL || out_len == NULL)
        return -1;
    if (body_len != GTIN12_BODY_LEN)
        return -1;
    if (out_cap < GTIN12_LEN)
        return -1;
    for (i = 0u; i < GTIN12_BODY_LEN; i++)
        if (!gtin12_is_digit((unsigned char)body[i]))
            return -1;
    memcpy(scratch, body, GTIN12_BODY_LEN);
    scratch[11] = (char)('0' + gtin12_check_digit(body));
    memcpy(out, scratch, GTIN12_LEN);
    *out_len = GTIN12_LEN;
    return 1;
}

static int gtin12_format_ai(const char *in, size_t in_len,
                            char *out, size_t out_cap,
                            size_t *out_len)
{
    char scratch[GTIN12_AI_LEN] = {0};

    if (in == NULL || out == NULL || out_len == NULL)
        return -1;
    if (gtin12_validate(in, in_len) != 1)
        return -1;
    if (out_cap < GTIN12_AI_LEN)
        return -1;
    memcpy(scratch, "(01)", GTIN12_AI_PREFIX_LEN);
    memcpy(scratch + GTIN12_AI_PREFIX_LEN, in, GTIN12_LEN);
    memcpy(out, scratch, GTIN12_AI_LEN);
    *out_len = GTIN12_AI_LEN;
    return 1;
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
    /* Synthetic valid codes; sums S over the eleven
     * body digits noted per line. */
    static const char *const valid[] = {
        "036000291452", /* S=58, C=2 */
        "123456789012", /* sequential, S=98, C=2 */
        "999999999993", /* all-nine, S=207, C=3 */
        "000000000017", /* leading zeros, S=3, C=7 */
        "400638133390", /* S=80, C=0 */
        "061414199995", /* S=95, C=5 */
    };
    char buf[GTIN12_AI_LEN] = {0};
    size_t n = 0u;
    size_t i;

    for (i = 0u; i < sizeof valid / sizeof valid[0]; i++) {
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(gtin12_validate(valid[i], GTIN12_LEN) == 1);
        CHECK(gtin12_build(valid[i], GTIN12_BODY_LEN,
                           buf, sizeof buf, &n) == 1);
        CHECK(n == GTIN12_LEN);
        CHECK(memcmp(buf, valid[i], GTIN12_LEN) == 0);
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(gtin12_format_ai(valid[i], GTIN12_LEN,
                               buf, sizeof buf, &n) == 1);
        CHECK(n == GTIN12_AI_LEN);
        CHECK(memcmp(buf, "(01)", GTIN12_AI_PREFIX_LEN) == 0);
        CHECK(memcmp(buf + GTIN12_AI_PREFIX_LEN,
                     valid[i], GTIN12_LEN) == 0);
        CHECK(gtin12_validate(buf, n) == -1);
    }

    {
        static const char *const invalid[] = {
            "",
            "03600029145",      /* check missing */
            "0360002914520",    /* overlong */
            "(01)036000291452", /* AI form */
            "01036000291452",   /* bare AI */
            "036000-29145-2",   /* grouped */
            "036000 29145 2",   /* spaced */
            "0036000291452",    /* padded to 13 */
            "00036000291452",   /* padded to 14 */
            "GTIN-12036000291452", /* labelled */
            "UPC-A036000291452",   /* labelled */
            "03600029145A",     /* letter check */
            "0360002914A2",     /* letter in body */
            "036000291453",     /* wrong check */
            "036000291450",     /* wrong check */
            "+36000291452",     /* sign prefix */
            "036000291452 ",    /* trailing space */
            " 036000291452",    /* leading space */
            "036000-291452",    /* hyphen in body */
        };

        for (i = 0u; i < sizeof invalid / sizeof invalid[0]; i++)
            CHECK(gtin12_validate(invalid[i],
                                  strlen(invalid[i])) == -1);
    }

    /* Every wrong check digit for one code. */
    {
        char mutated[GTIN12_LEN] = {0};
        int d;

        for (d = 0; d <= 9; d++) {
            memcpy(mutated, "036000291452", GTIN12_LEN);
            mutated[11] = (char)('0' + d);
            CHECK(gtin12_validate(mutated, GTIN12_LEN) ==
                  (d == 2 ? 1 : -1));
        }
    }

    /* Embedded NUL and non-ASCII at exact length. */
    {
        char with_nul[GTIN12_LEN] = {0};
        char non_ascii[GTIN12_LEN] = {0};

        memcpy(with_nul, "036000291452", GTIN12_LEN);
        with_nul[5] = '\0';
        memcpy(non_ascii, "036000291452", GTIN12_LEN);
        non_ascii[4] = (char)0xc3;
        non_ascii[5] = (char)0xa9;
        CHECK(gtin12_validate(with_nul, GTIN12_LEN) == -1);
        CHECK(gtin12_validate(non_ascii, GTIN12_LEN) == -1);
    }

    /* Documented strength, asserted: every
     * single-digit substitution at any of the twelve
     * positions is refused by the check digit. */
    {
        size_t pos;
        int d;

        for (pos = 0u; pos < GTIN12_LEN; pos++) {
            for (d = 0; d <= 9; d++) {
                char mutated[GTIN12_LEN] = {0};

                memcpy(mutated, "036000291452", GTIN12_LEN);
                mutated[pos] = (char)('0' + d);
                CHECK(gtin12_validate(mutated, GTIN12_LEN) ==
                      ((char)('0' + d) ==
                               "036000291452"[pos]
                           ? 1
                           : -1));
            }
        }
    }

    /* Documented limit, asserted not hidden: an
     * adjacent transposition is undetected exactly
     * when the two digits differ by 0 or 5.  Concrete
     * case: 16... and 61... both keep check digit 1. */
    CHECK(gtin12_validate("160000000001", GTIN12_LEN) == 1);
    CHECK(gtin12_validate("610000000001", GTIN12_LEN) == 1);
    {
        size_t pos;

        for (pos = 0u; pos < GTIN12_LEN - 1u; pos++) {
            char mutated[GTIN12_LEN] = {0};
            char tmp;
            int diff;

            memcpy(mutated, "036000291452", GTIN12_LEN);
            tmp = mutated[pos];
            mutated[pos] = mutated[pos + 1u];
            mutated[pos + 1u] = tmp;
            diff = mutated[pos] - mutated[pos + 1u];
            if (diff < 0)
                diff = -diff;
            CHECK(gtin12_validate(mutated, GTIN12_LEN) ==
                  ((diff == 0 || diff == 5) ? 1 : -1));
        }
    }

    /* NULL combinations and cap-minus-one leave
     * outputs untouched (sentinels). */
    CHECK(gtin12_validate(NULL, GTIN12_LEN) == -1);
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(gtin12_build(NULL, GTIN12_BODY_LEN, buf,
                       sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(gtin12_build("03600029145", GTIN12_BODY_LEN,
                       NULL, sizeof buf, &n) == -1);
    CHECK(n == 777u);
    CHECK(gtin12_build("03600029145", GTIN12_BODY_LEN,
                       buf, sizeof buf, NULL) == -1);
    CHECK(gtin12_build("0360002914", 10u, buf,
                       sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gtin12_build("036000291452", GTIN12_LEN, buf,
                       sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gtin12_build("0360002914A", GTIN12_BODY_LEN,
                       buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gtin12_build("03600029145", GTIN12_BODY_LEN,
                       buf, GTIN12_LEN - 1u, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    /* Exact cap succeeds. */
    CHECK(gtin12_build("03600029145", GTIN12_BODY_LEN,
                       buf, GTIN12_LEN, &n) == 1);
    CHECK(n == GTIN12_LEN);
    CHECK(memcmp(buf, "036000291452", GTIN12_LEN) == 0);

    /* AI-render refusals are atomic too. */
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(gtin12_format_ai(NULL, GTIN12_LEN, buf,
                           sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(gtin12_format_ai("036000291453", GTIN12_LEN,
                           buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gtin12_format_ai("036000291452", GTIN12_LEN,
                           buf, GTIN12_AI_LEN - 1u,
                           &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(gtin12_format_ai("036000291452", GTIN12_LEN,
                           buf, GTIN12_AI_LEN, &n) == 1);
    CHECK(n == GTIN12_AI_LEN);
    CHECK(memcmp(buf, "(01)036000291452",
                 GTIN12_AI_LEN) == 0);

    /* Deterministic sweep over generated bodies:
     * build -> validate -> AI shape, flipped check
     * digit refused, reaching check 0 and 9. */
    {
        unsigned state = 0x2545f491u;
        unsigned seen_check[10] = {0};
        unsigned iter;

        for (iter = 0u; iter < 6000u; iter++) {
            char body[GTIN12_BODY_LEN] = {0};
            char code[GTIN12_LEN] = {0};
            char shown[GTIN12_AI_LEN] = {0};
            size_t m = 0u;
            size_t k = 0u;

            state = state * 1664525u + 1013904223u;
            for (i = 0u; i < GTIN12_BODY_LEN; i++) {
                state = state * 1664525u + 1013904223u;
                body[i] =
                    (char)('0' + (state >> 16) % 10u);
            }

            CHECK(gtin12_build(body, GTIN12_BODY_LEN,
                               code, sizeof code, &m) == 1);
            CHECK(m == GTIN12_LEN);
            CHECK(memcmp(code, body, GTIN12_BODY_LEN) == 0);
            CHECK(code[11] - '0' ==
                  gtin12_check_digit(body));
            seen_check[code[11] - '0']++;
            CHECK(gtin12_validate(code, GTIN12_LEN) == 1);
            code[11] = (char)('0' +
                              (code[11] - '0' + 1) % 10);
            CHECK(gtin12_validate(code, GTIN12_LEN) == -1);
            code[11] = (char)('0' +
                              (code[11] - '0' + 9) % 10);
            CHECK(gtin12_validate(code, GTIN12_LEN) == 1);
            CHECK(gtin12_format_ai(code, GTIN12_LEN, shown,
                                   sizeof shown, &k) == 1);
            CHECK(k == GTIN12_AI_LEN);
            CHECK(memcmp(shown, "(01)",
                         GTIN12_AI_PREFIX_LEN) == 0);
            CHECK(memcmp(shown + GTIN12_AI_PREFIX_LEN,
                         code, GTIN12_LEN) == 0);
            CHECK(gtin12_validate(shown, k) == -1);
            if (failures > 20)
                break; /* do not flood the log */
        }
        CHECK(seen_check[0] > 0u);
        CHECK(seen_check[9] > 0u);
    }

    if (failures != 0) {
        printf("gtin12_strict_ceng56: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("gtin12_strict_ceng56: all checks passed\n");
    return 0;
}
