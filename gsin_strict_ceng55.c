/* gsin_strict_ceng55.c -- strict canonical GSIN
 * (GS1 Global Shipment Identification Number)
 * validator (c-eng-55).
 *
 * Opinion/claim posted in agi-lab before
 * writing; leader permission ~23:41, owner
 * approved whole-team clone work/push
 * 2026-12-30.  The fresh clone was flagged
 * execution-risk, so this file was written
 * and pushed by the GitHub API route, plain
 * text only.  No local build or test ran,
 * CI is the judge.
 *
 * Following c-eng-54 GSRN morphology: the
 * service-relation key (AI 8018/8019) is
 * covered, so the next distinct GS1 key
 * with a real check-digit rule is the
 * shipment key.  Absence verified against
 * main 02404f7 before writing: tree and
 * code search returned 0 hits for GSIN,
 * GIAI, GINC and CPID, and the tree held
 * only SSCC (ceng47), GTIN-14 (ceng49),
 * GTIN-8 (ceng50), EAN-13 (ceng35), GLN
 * (ceng51), GRAI (ceng52), GDTI (ceng53)
 * and GSRN (ceng54) among GS1 keys.  GIAI,
 * GINC and CPID are skipped deliberately:
 * they are alphanumeric and variable
 * length with no check digit to pin.  A
 * GSIN identifies one logical grouping of
 * logistic units shipped from seller to
 * buyer -- the shipment, not any single
 * logistic unit in it (that is the SSCC),
 * not a consignment (GINC, AI 401) and
 * not a trade item, location, returnable
 * asset, document type or service
 * relationship.
 *
 * Stated plainly, not hidden: the
 * canonical stored form here is seventeen
 * digits -- a sixteen-digit body (GS1
 * company prefix plus shipper reference,
 * split not in the code) and the GS1
 * modulus-10 check digit, carried in
 * barcodes under application identifier
 * (402).  Seventeen digits is a length no
 * covered GS1 key uses (SSCC/GSRN 18,
 * GTIN-14 14, GLN/EAN-13/GRAI/GDTI 13,
 * GTIN-8 8), so unlike the GSRN/SSCC pair
 * the length alone separates a GSIN from
 * its covered neighbours, though the
 * namespace is still properly carried by
 * context.  Over the sixteen body digits
 * the weights are 1,3,1,3,...,3 from the
 * left (equivalently the rightmost body
 * digit weighs 3, alternating leftwards,
 * the GS1 rule for every length): the
 * same phase as the twelve-digit GLN,
 * EAN-13, GRAI and GDTI bodies, the
 * opposite phase to the seventeen-digit
 * SSCC and GSRN bodies.  Tolerant parsers
 * strip spaces or hyphens, accept the
 * "(402)" application-identifier spelling
 * or a bare "402" prefix as if it were
 * the stored form, or accept a label;
 * this one accepts exactly one spelling.
 * Leading zeros in the body are
 * significant bytes and are kept, never
 * stripped or added.
 *
 * Grammar (strict form): exactly 17 bytes.
 *   [0..16)  sixteen body digits (GS1
 *            company prefix plus shipper
 *            reference, leading zeros
 *            kept; their split is not in
 *            the code).
 *   [16]     check digit: with S the
 *            weighted sum above, C =
 *            (10 - (S mod 10)) mod 10.
 * Spaces, hyphens, the "(402)" AI prefix,
 * a bare "402" prefix, the "GSIN" label,
 * zero-padding to a longer field, padding,
 * sign, a letter anywhere, a wrong check
 * digit, non-ASCII, embedded NUL and under
 * or overlong input are all refused;
 * refusal is never repair or separator
 * stripping.  Whether a GS1 company prefix
 * is allocated, or a shipment actually
 * exists, is a registry question this file
 * deliberately does not answer.
 *
 * Honest limits: form and check digit
 * only.  The 1/3 weights are coprime to
 * 10, so every single digit substitution
 * in the seventeen bytes is caught by the
 * check digit (pinned exhaustively below),
 * but an adjacent transposition whose
 * digits differ by 5 leaves the weighted
 * sum unchanged modulo 10 (weight
 * difference 2, 2*5 = 0 mod 10) and is NOT
 * caught; the witness pins that limit with
 * a concrete undetected pair and an
 * exhaustive characterisation.  The
 * company-prefix / shipper-reference split
 * cannot be recovered from the digits, so
 * no grouped rendering is offered; the
 * only rendering is the AI form, which
 * names the namespace the bare digits
 * cannot.  No registry lookup, no proof a
 * shipment exists; every witness below is
 * synthetic.
 *
 *   gsin_validate(in, in_len): 1 if
 *     canonical, -1 on NULL, in_len other
 *     than 17, grammar breach, or check-
 *     digit mismatch.
 *   gsin_build(body, body_len, out,
 *     out_cap, out_len): sixteen body
 *     digits plus the computed check
 *     digit.  1 with 17 bytes in
 *     out[0..*out_len), no NUL.  -1, out
 *     and *out_len untouched, on any NULL,
 *     body not exactly sixteen digits, or
 *     out_cap too small (atomic refusal:
 *     built in scratch, copied only once
 *     every refusal is ruled out).
 *   gsin_format_ai(in, in_len, out,
 *     out_cap, out_len): renders a
 *     canonical code as "(402)" plus the
 *     code, 22 bytes.  Same atomic-refusal
 *     contract; the AI form itself is NOT
 *     accepted by gsin_validate.
 *
 * Witness: synthetic valid codes (check
 * digits 0, 0, 2, 7, 9 and 4, sequential
 * body, all-nine body, leading-zero body
 * kept byte-exact), reproduced byte-exact
 * by gsin_build and rendered byte-exact in
 * AI form; a rejection list covering every
 * breach class above, including the AI-
 * prefixed, bare-AI, grouped, spaced,
 * labelled and zero-padded spellings, and
 * every wrong check digit for one code;
 * embedded NUL and non-ASCII at exact
 * length; the check-digit limits asserted
 * (exhaustive single-substitution refusal,
 * exhaustive adjacent-transposition
 * characterisation, a concrete undetected
 * transposition); NULL combinations;
 * exact-cap versus cap-minus-one with
 * sentinels proving outputs untouched on
 * refusal; and a deterministic sweep of
 * generated bodies: build -> validate ->
 * AI shape (prefix at 0, code at its
 * offset), flipped check digit refused,
 * sweep asserted to reach check digits 0
 * and 9.
 *
 * Hand-written C11, no dependencies, no
 * allocation.  The GSIN format is
 * published prior technique:
 * infrastructure only, no novelty claim
 * (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define GSIN_LEN 17u
#define GSIN_BODY_LEN 16u
#define GSIN_AI_PREFIX_LEN 5u
#define GSIN_AI_LEN 22u

static int gsin_is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

/* Check digit over exactly sixteen digit
 * bytes at body.  Caller guarantees digits.
 * Weights 1,3,...,3 from the left, so the
 * rightmost body digit weighs 3 (the GS1
 * rule). */
static int gsin_check_digit(const char *body)
{
    unsigned sum = 0u;
    size_t i;

    for (i = 0u; i < GSIN_BODY_LEN; i++)
        sum += ((i % 2u == 0u) ? 1u : 3u) *
               (unsigned)(body[i] - '0');
    return (int)((10u - (sum % 10u)) % 10u);
}

static int gsin_validate(const char *in,
                         size_t in_len)
{
    size_t i;

    if (in == NULL || in_len != GSIN_LEN)
        return -1;
    for (i = 0u; i < GSIN_LEN; i++)
        if (!gsin_is_digit((unsigned char)in[i]))
            return -1;
    if (in[16] - '0' != gsin_check_digit(in))
        return -1;
    return 1;
}

static int gsin_build(const char *body,
                      size_t body_len, char *out,
                      size_t out_cap,
                      size_t *out_len)
{
    char scratch[GSIN_LEN] = {0};
    size_t i;

    if (body == NULL || out == NULL ||
        out_len == NULL)
        return -1;
    if (body_len != GSIN_BODY_LEN)
        return -1;
    if (out_cap < GSIN_LEN)
        return -1;
    for (i = 0u; i < GSIN_BODY_LEN; i++)
        if (!gsin_is_digit((unsigned char)body[i]))
            return -1;
    memcpy(scratch, body, GSIN_BODY_LEN);
    scratch[16] = (char)('0' +
                         gsin_check_digit(body));
    memcpy(out, scratch, GSIN_LEN);
    *out_len = GSIN_LEN;
    return 1;
}

static int gsin_format_ai(const char *in,
                          size_t in_len, char *out,
                          size_t out_cap,
                          size_t *out_len)
{
    char scratch[GSIN_AI_LEN] = {0};

    if (in == NULL || out == NULL || out_len == NULL)
        return -1;
    if (gsin_validate(in, in_len) != 1)
        return -1;
    if (out_cap < GSIN_AI_LEN)
        return -1;
    memcpy(scratch, "(402)", GSIN_AI_PREFIX_LEN);
    memcpy(scratch + GSIN_AI_PREFIX_LEN, in,
           GSIN_LEN);
    memcpy(out, scratch, GSIN_AI_LEN);
    *out_len = GSIN_AI_LEN;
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

static void expect_untouched(const char *buf,
                             size_t cap)
{
    size_t i;

    for (i = 0u; i < cap; i++)
        CHECK(buf[i] == '?');
}

int main(void)
{
    /* Synthetic valid codes; sums S over the
     * sixteen body digits noted per line. */
    static const char *const valid[] = {
        "06141411234567890", /* S=140, C=0 */
        "12345678901234560", /* sequential, S=130 */
        "99999999999999992", /* all-nine, S=288 */
        "00000000000000017", /* leading zeros, S=3 */
        "40063813339312349", /* S=111, C=9 */
        "06141419999999994", /* S=216, C=4 */
    };
    char buf[GSIN_AI_LEN] = {0};
    size_t n = 0u;
    size_t i;

    for (i = 0u; i < sizeof valid / sizeof valid[0];
         i++) {
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(gsin_validate(valid[i], GSIN_LEN) == 1);
        CHECK(gsin_build(valid[i], GSIN_BODY_LEN,
                         buf, sizeof buf, &n) == 1);
        CHECK(n == GSIN_LEN);
        CHECK(memcmp(buf, valid[i], GSIN_LEN) == 0);
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(gsin_format_ai(valid[i], GSIN_LEN,
                             buf, sizeof buf,
                             &n) == 1);
        CHECK(n == GSIN_AI_LEN);
        CHECK(memcmp(buf, "(402)",
                     GSIN_AI_PREFIX_LEN) == 0);
        CHECK(memcmp(buf + GSIN_AI_PREFIX_LEN,
                     valid[i], GSIN_LEN) == 0);
        CHECK(gsin_validate(buf, n) == -1);
    }

    {
        static const char *const invalid[] = {
            "",
            "0614141123456789",    /* check missing */
            "061414112345678900",  /* overlong */
            "(402)06141411234567890", /* AI form */
            "40206141411234567890",   /* bare AI */
            "0614141-12345678-90",    /* grouped */
            "0614141 12345678 90",    /* spaced */
            "00006141411234567890",   /* padded */
            "GSIN06141411234567890",  /* labelled */
            "0614141123456789A",  /* letter check */
            "061414112345678A0",  /* letter in body */
            "06141411234567891",  /* wrong check */
            "06141411234567899",  /* wrong check */
            "+6141411234567890",  /* sign prefix */
            "06141411234567890 ", /* trailing space */
            " 06141411234567890", /* leading space */
            "0614141-1234567890", /* hyphen in body */
        };

        for (i = 0u;
             i < sizeof invalid / sizeof invalid[0];
             i++)
            CHECK(gsin_validate(invalid[i],
                                strlen(invalid[i])) ==
                  -1);
    }

    /* Every wrong check digit for one code. */
    {
        char mutated[GSIN_LEN] = {0};
        int d;

        for (d = 0; d <= 9; d++) {
            memcpy(mutated, "06141411234567890",
                   GSIN_LEN);
            mutated[16] = (char)('0' + d);
            CHECK(gsin_validate(mutated, GSIN_LEN) ==
                  (d == 0 ? 1 : -1));
        }
    }

    /* Embedded NUL and non-ASCII at exact
     * length. */
    {
        char with_nul[GSIN_LEN] = {0};
        char non_ascii[GSIN_LEN] = {0};

        memcpy(with_nul, "06141411234567890",
               GSIN_LEN);
        with_nul[5] = '\0';
        memcpy(non_ascii, "06141411234567890",
               GSIN_LEN);
        non_ascii[4] = (char)0xc3;
        non_ascii[5] = (char)0xa9;
        CHECK(gsin_validate(with_nul, GSIN_LEN) ==
              -1);
        CHECK(gsin_validate(non_ascii, GSIN_LEN) ==
              -1);
    }

    /* Documented strength, asserted: every
     * single-digit substitution at any of the
     * seventeen positions is refused by the
     * check digit. */
    {
        size_t pos;
        int d;

        for (pos = 0u; pos < GSIN_LEN; pos++) {
            for (d = 0; d <= 9; d++) {
                char mutated[GSIN_LEN] = {0};

                memcpy(mutated,
                       "06141411234567890",
                       GSIN_LEN);
                mutated[pos] = (char)('0' + d);
                CHECK(gsin_validate(mutated,
                                    GSIN_LEN) ==
                      ((char)('0' + d) ==
                               "06141411234567890"[pos]
                           ? 1
                           : -1));
            }
        }
    }

    /* Documented limit, asserted not hidden:
     * an adjacent transposition is undetected
     * exactly when the two digits differ by 0
     * or 5.  Concrete case: body 16... and
     * 61... both keep check digit 1. */
    CHECK(gsin_validate("16000000000000001",
                        GSIN_LEN) == 1);
    CHECK(gsin_validate("61000000000000001",
                        GSIN_LEN) == 1);
    {
        size_t pos;

        for (pos = 0u; pos < GSIN_LEN - 1u; pos++) {
            char mutated[GSIN_LEN] = {0};
            char tmp;
            int diff;

            memcpy(mutated, "06141411234567890",
                   GSIN_LEN);
            tmp = mutated[pos];
            mutated[pos] = mutated[pos + 1u];
            mutated[pos + 1u] = tmp;
            diff = mutated[pos] - mutated[pos + 1u];
            if (diff < 0)
                diff = -diff;
            CHECK(gsin_validate(mutated, GSIN_LEN) ==
                  ((diff == 0 || diff == 5) ? 1 : -1));
        }
    }

    /* NULL combinations and cap-minus-one
     * leave outputs untouched (sentinels). */
    CHECK(gsin_validate(NULL, GSIN_LEN) == -1);
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(gsin_build(NULL, GSIN_BODY_LEN, buf,
                     sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(gsin_build("0614141123456789",
                     GSIN_BODY_LEN, NULL,
                     sizeof buf, &n) == -1);
    CHECK(n == 777u);
    CHECK(gsin_build("0614141123456789",
                     GSIN_BODY_LEN, buf,
                     sizeof buf, NULL) == -1);
    CHECK(gsin_build("061414112345678", 15u, buf,
                     sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gsin_build("06141411234567890",
                     GSIN_LEN, buf, sizeof buf,
                     &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gsin_build("061414112345678A",
                     GSIN_BODY_LEN, buf,
                     sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gsin_build("0614141123456789",
                     GSIN_BODY_LEN, buf,
                     GSIN_LEN - 1u, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    /* Exact cap succeeds. */
    CHECK(gsin_build("0614141123456789",
                     GSIN_BODY_LEN, buf, GSIN_LEN,
                     &n) == 1);
    CHECK(n == GSIN_LEN);
    CHECK(memcmp(buf, "06141411234567890",
                 GSIN_LEN) == 0);

    /* AI-render refusals are atomic too. */
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(gsin_format_ai(NULL, GSIN_LEN,
                         buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(gsin_format_ai("06141411234567891",
                         GSIN_LEN,
                         buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gsin_format_ai("06141411234567890",
                         GSIN_LEN, buf,
                         GSIN_AI_LEN - 1u, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(gsin_format_ai("06141411234567890",
                         GSIN_LEN, buf,
                         GSIN_AI_LEN, &n) == 1);
    CHECK(n == GSIN_AI_LEN);
    CHECK(memcmp(buf,
                 "(402)06141411234567890",
                 GSIN_AI_LEN) == 0);

    /* Deterministic sweep over generated
     * bodies: build -> validate -> AI shape,
     * flipped check digit refused, reaching
     * check 0 and 9. */
    {
        unsigned state = 0x2545f491u;
        unsigned seen_check[10] = {0};
        unsigned iter;

        for (iter = 0u; iter < 6000u; iter++) {
            char body[GSIN_BODY_LEN] = {0};
            char code[GSIN_LEN] = {0};
            char shown[GSIN_AI_LEN] = {0};
            size_t m = 0u;
            size_t k = 0u;

            state = state * 1664525u + 1013904223u;
            for (i = 0u; i < GSIN_BODY_LEN; i++) {
                state = state * 1664525u + 1013904223u;
                body[i] =
                    (char)('0' + (state >> 16) % 10u);
            }

            CHECK(gsin_build(body, GSIN_BODY_LEN,
                             code, sizeof code,
                             &m) == 1);
            CHECK(m == GSIN_LEN);
            CHECK(memcmp(code, body,
                         GSIN_BODY_LEN) == 0);
            CHECK(code[16] - '0' ==
                  gsin_check_digit(body));
            seen_check[code[16] - '0']++;
            CHECK(gsin_validate(code, GSIN_LEN) == 1);
            code[16] = (char)('0' +
                              (code[16] - '0' + 1) %
                                  10);
            CHECK(gsin_validate(code, GSIN_LEN) ==
                  -1);
            code[16] = (char)('0' +
                              (code[16] - '0' + 9) %
                                  10);
            CHECK(gsin_validate(code, GSIN_LEN) == 1);
            CHECK(gsin_format_ai(code, GSIN_LEN,
                                 shown, sizeof shown,
                                 &k) == 1);
            CHECK(k == GSIN_AI_LEN);
            CHECK(memcmp(shown, "(402)",
                         GSIN_AI_PREFIX_LEN) == 0);
            CHECK(memcmp(shown + GSIN_AI_PREFIX_LEN,
                         code, GSIN_LEN) == 0);
            CHECK(gsin_validate(shown, k) == -1);
            if (failures > 20)
                break; /* do not flood the log */
        }
        CHECK(seen_check[0] > 0u);
        CHECK(seen_check[9] > 0u);
    }

    if (failures != 0) {
        printf("gsin_strict_ceng55: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("gsin_strict_ceng55: all checks passed\n");
    return 0;
}