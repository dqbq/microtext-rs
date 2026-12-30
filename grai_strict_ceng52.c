/* grai_strict_ceng52.c -- strict canonical GRAI
 * (GS1 Global Returnable Asset Identifier)
 * validator (c-eng-52).
 *
 * Opinion and claim posted in agi-lab before
 * writing; leader permission #3184, owner
 * approved whole-team clone work/push
 * 2026-12-30.  No local build or test ran, CI
 * is the judge.  The fresh clone was
 * execution-risk flagged, so this slice was
 * read and pushed through the GitHub API as
 * plain text only.
 *
 * First candidates SSCC and GTIN-14 were
 * dropped before coding: sscc_strict_ceng47.c
 * and gtin14_strict_ceng49.c already cover
 * them.  Absence verified against main b35b2ed
 * before writing: code search for grai (and
 * gsrn, gdti, gcn, figi, imei) returned zero
 * hits and no grai file existed.  A GRAI
 * identifies a returnable asset type -- a
 * pallet, crate, keg or roll cage that comes
 * back -- and, with its optional serial
 * component, one individual asset of that
 * type.  It is not a trade item (GTIN-8
 * ceng50, EAN-13/GTIN-13 ceng35, GTIN-14
 * ceng49), not a location (GLN ceng51, thirteen
 * digits), not a logistic unit (SSCC ceng47,
 * eighteen digits), not a public identity
 * (ISNI ceng48), a recording (ISRC ceng44), a
 * work (ISWC ceng45) or a publication (ISBN
 * ceng30/36, ISSN ceng33, ISMN ceng46).
 *
 * Stated plainly, not hidden: the canonical
 * stored form here is the fourteen-digit data
 * portion of GS1 Application Identifier (8003):
 * a mandatory leading zero, twelve body digits
 * (GS1 company prefix plus asset type, split
 * not in the code), and the GS1 modulus-10
 * check digit, followed by the optional serial
 * component of one to sixteen characters.  The
 * thirteen-digit base without the filler zero
 * is a real spelling in some GS1 documents and
 * is refused here: exactly one spelling is
 * accepted, the fourteen-digit form, so the
 * same asset type never has two stored forms.
 * The mandatory zero also separates a GRAI from
 * most GTIN-14s, but a GTIN-14 that happens to
 * start with zero and pass the same check is
 * byte-identical to a serial-less GRAI -- the
 * namespace is carried by context (the (8003)
 * AI in a barcode), never by the digits alone.
 * Over the twelve body digits the weights are
 * 1,3,1,3,...,1,3 from the left (equivalently
 * the rightmost body digit weighs 3,
 * alternating leftwards, the GS1 rule for
 * every length): the same phase as the
 * twelve-digit GLN and EAN-13 bodies, the
 * opposite phase to the seven-digit GTIN-8
 * body and the thirteen-digit GTIN-14 body.
 * Tolerant parsers strip spaces/hyphens, accept
 * the "(8003)" application-identifier spelling
 * as if it were the stored form, drop the
 * leading zero, or accept a label; this one
 * accepts exactly one spelling.  Leading zeros
 * in the body are significant bytes and are
 * kept, never stripped or added.
 *
 * Grammar (strict form): 14 to 30 bytes.
 *   [0]      the digit '0', mandatory.
 *   [1..13)  twelve body digits (GS1 company
 *            prefix plus asset type, leading
 *            zeros kept; their split is not in
 *            the code).
 *   [13]     check digit: with S the weighted
 *            sum above, C = (10 - (S mod 10))
 *            mod 10.
 *   [14..)   optional serial component, one to
 *            sixteen characters, each a digit, an
 *            ASCII letter, '-' or '.'.  GS1
 *            permits a wider AI character set for
 *            serials; symbols beyond '-' and '.'
 *            are refused in this strict canonical
 *            form, stated plainly rather than
 *            silently widened.
 * No separator precedes the serial: the numeric
 * part is fixed-width, so the split at byte 14
 * is unambiguous.  Spaces, hyphens among the
 * digits, the "(8003)" AI prefix, the "GRAI"
 * label, a missing or non-zero leading digit,
 * zero-padding to a longer field, padding, sign,
 * a letter among the fourteen digits, a wrong
 * check digit, a serial over sixteen characters
 * or outside the charset above, non-ASCII,
 * embedded NUL, under or overlong input are all
 * refused; refusal is never repair or separator
 * stripping.  Whether a GS1 company prefix is
 * allocated, or an asset type actually issued,
 * is a registry question this file deliberately
 * does not answer.
 *
 * Honest limits: form and check digit only.
 * The 1/3 weights are coprime to 10, so every
 * single digit substitution in the fourteen
 * numeric bytes is caught (the leading zero by
 * its own rule, the rest by the check digit;
 * pinned exhaustively below), but an adjacent
 * transposition inside the body or check whose
 * digits differ by 5 leaves the weighted sum
 * unchanged modulo 10 (weight difference 2,
 * 2*5 = 0 mod 10) and is NOT caught; the
 * witness pins that limit with a concrete
 * undetected pair.  The serial component has
 * NO check protection at all: any substitution
 * or transposition inside the serial that stays
 * in the charset validates, and that limit is
 * pinned below too, not hidden.  The
 * company-prefix/asset-type split cannot be
 * recovered from the digits without the GS1
 * prefix tables, so no grouped rendering is
 * offered; the only rendering is the "(8003)"
 * AI form, which names the namespace the bare
 * digits cannot.  No registry lookup, no proof
 * an asset exists; every witness below is
 * synthetic except the shape of the first,
 * which follows the GS1 published example
 * 09524141234564 with serial 789.
 *
 *   grai_validate(in, in_len): 1 if canonical,
 *     -1 on NULL, in_len outside 14..30, grammar
 *     breach, or check-digit mismatch.
 *   grai_build(body, body_len, serial,
 *     serial_len, out, out_cap, out_len): twelve
 *     body digits, computed check digit, then
 *     the serial (serial may be NULL only when
 *     serial_len is 0).  1 with 14 + serial_len
 *     bytes in out[0..*out_len), no NUL.  -1,
 *     out and *out_len untouched, on any NULL
 *     that is not allowed, body not exactly
 *     twelve digits, serial over sixteen
 *     characters or outside the charset, or
 *     out_cap too small (atomic refusal: built
 *     in scratch, copied only once every refusal
 *     is ruled out).
 *   grai_format_ai(in, in_len, out, out_cap,
 *     out_len): renders a canonical code as the
 *     GS1 AI form "(8003)" plus the code, 20 to
 *     36 bytes.  Same atomic-refusal contract;
 *     the AI form itself is NOT accepted by
 *     grai_validate.
 *
 * Witness: synthetic valid codes (check digits
 * 4, 8, 4, 7, 6 and 1, all-nine body, sequential
 * body, leading-zero bodies kept byte-exact),
 * with no serial, a short serial, a serial with
 * '-' and '.', and a full sixteen-character
 * serial, reproduced byte-exact by grai_build
 * and rendered byte-exact by grai_format_ai; a
 * rejection list covering every breach class
 * above, including the thirteen-digit base, a
 * non-zero leading digit, AI-prefixed, grouped,
 * spaced, labelled and zero-padded spellings,
 * an overlong serial and serial charset
 * breaches, and every wrong check digit for one
 * code; embedded NUL and non-ASCII at exact
 * length; the check-digit limits asserted
 * (exhaustive single-substitution refusal over
 * the numeric part, exhaustive adjacent-
 * transposition characterisation over the
 * numeric part, a concrete undetected
 * transposition, and the unprotected-serial
 * limit); NULL combinations; exact-cap versus
 * cap-minus-one with sentinels proving outputs
 * untouched on refusal; and a deterministic
 * sweep of generated bodies and serial lengths:
 * build -> validate -> AI shape (prefix at 0,
 * code at its offset), flipped check digit
 * refused, sweep asserted to reach check digits
 * 0 and 9 and both serial extremes.
 *
 * Hand-written C11, no dependencies, no
 * allocation.  The GRAI format is published
 * prior technique: infrastructure only, no
 * novelty claim (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define GRAI_NUM_LEN 14u
#define GRAI_BODY_LEN 12u
#define GRAI_SERIAL_MAX 16u
#define GRAI_MAX_LEN 30u
#define GRAI_AI_PREFIX_LEN 6u
#define GRAI_AI_MAX_LEN 36u

static int grai_is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

static int grai_is_serial_char(unsigned char c)
{
    return grai_is_digit(c) ||
           (c >= 'A' && c <= 'Z') ||
           (c >= 'a' && c <= 'z') || c == '-' ||
           c == '.';
}

/* Check digit over exactly twelve digit bytes at
 * body.  Caller guarantees digits.  Weights
 * 1,3,...,1,3 from the left, so the rightmost
 * body digit weighs 3 (the GS1 rule). */
static int grai_check_digit(const char *body)
{
    unsigned sum = 0u;
    size_t i;

    for (i = 0u; i < GRAI_BODY_LEN; i++)
        sum += ((i % 2u == 0u) ? 1u : 3u) *
               (unsigned)(body[i] - '0');
    return (int)((10u - (sum % 10u)) % 10u);
}

static int grai_validate(const char *in,
                         size_t in_len)
{
    size_t i;

    if (in == NULL || in_len < GRAI_NUM_LEN ||
        in_len > GRAI_MAX_LEN)
        return -1;
    if (in[0] != '0')
        return -1;
    for (i = 1u; i < GRAI_NUM_LEN; i++)
        if (!grai_is_digit((unsigned char)in[i]))
            return -1;
    if (in[13] - '0' != grai_check_digit(in + 1))
        return -1;
    for (i = GRAI_NUM_LEN; i < in_len; i++)
        if (!grai_is_serial_char(
                (unsigned char)in[i]))
            return -1;
    return 1;
}

static int grai_build(const char *body,
                      size_t body_len,
                      const char *serial,
                      size_t serial_len, char *out,
                      size_t out_cap,
                      size_t *out_len)
{
    char scratch[GRAI_MAX_LEN] = {0};
    size_t total;
    size_t i;

    if (body == NULL || out == NULL ||
        out_len == NULL)
        return -1;
    if (serial == NULL && serial_len != 0u)
        return -1;
    if (body_len != GRAI_BODY_LEN)
        return -1;
    if (serial_len > GRAI_SERIAL_MAX)
        return -1;
    total = GRAI_NUM_LEN + serial_len;
    if (out_cap < total)
        return -1;
    for (i = 0u; i < GRAI_BODY_LEN; i++)
        if (!grai_is_digit((unsigned char)body[i]))
            return -1;
    for (i = 0u; i < serial_len; i++)
        if (!grai_is_serial_char(
                (unsigned char)serial[i]))
            return -1;
    scratch[0] = '0';
    memcpy(scratch + 1, body, GRAI_BODY_LEN);
    scratch[13] = (char)('0' +
                         grai_check_digit(body));
    if (serial_len != 0u)
        memcpy(scratch + GRAI_NUM_LEN, serial,
               serial_len);
    memcpy(out, scratch, total);
    *out_len = total;
    return 1;
}

static int grai_format_ai(const char *in,
                          size_t in_len,
                          char *out,
                          size_t out_cap,
                          size_t *out_len)
{
    char scratch[GRAI_AI_MAX_LEN] = {0};
    size_t total;

    if (in == NULL || out == NULL || out_len == NULL)
        return -1;
    if (grai_validate(in, in_len) != 1)
        return -1;
    total = GRAI_AI_PREFIX_LEN + in_len;
    if (out_cap < total)
        return -1;
    memcpy(scratch, "(8003)", GRAI_AI_PREFIX_LEN);
    memcpy(scratch + GRAI_AI_PREFIX_LEN, in, in_len);
    memcpy(out, scratch, total);
    *out_len = total;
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
     * twelve body digits noted per line.  The
     * serial rides after byte 14, unseparated. */
    static const char *const valid[] = {
        "09524141234564",    /* S=96, C=4 */
        "09524141234564789", /* same, serial 789 */
        "01234567890128",    /* sequential, S=92 */
        "01234567890128CRATE-07.A",
        "09999999999994", /* all-nine body, S=216 */
        "09999999999994ABCDEFGHIJKLMNOP", /* 16 */
        "00000000000017", /* leading zeros, S=3 */
        "00614141999996", /* S=144, C=6 */
        "04006381333931", /* S=89, C=1 */
    };
    static const char *const ai_form[] = {
        "(8003)09524141234564",
        "(8003)09524141234564789",
        "(8003)01234567890128",
        "(8003)01234567890128CRATE-07.A",
        "(8003)09999999999994",
        "(8003)09999999999994ABCDEFGHIJKLMNOP",
        "(8003)00000000000017",
        "(8003)00614141999996",
        "(8003)04006381333931",
    };
    char buf[GRAI_AI_MAX_LEN] = {0};
    size_t n = 0u;
    size_t i;

    for (i = 0u; i < sizeof valid / sizeof valid[0];
         i++) {
        size_t len = strlen(valid[i]);
        size_t ai_len = strlen(ai_form[i]);

        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(grai_validate(valid[i], len) == 1);
        CHECK(grai_build(valid[i] + 1,
                         GRAI_BODY_LEN,
                         len > GRAI_NUM_LEN
                             ? valid[i] + GRAI_NUM_LEN
                             : NULL,
                         len - GRAI_NUM_LEN, buf,
                         sizeof buf, &n) == 1);
        CHECK(n == len);
        CHECK(memcmp(buf, valid[i], len) == 0);
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(grai_format_ai(valid[i], len, buf,
                             sizeof buf, &n) == 1);
        CHECK(n == ai_len);
        CHECK(memcmp(buf, ai_form[i], ai_len) == 0);
        /* The AI form is not the stored form. */
        CHECK(grai_validate(ai_form[i], ai_len) ==
              -1);
    }

    {
        static const char *const invalid[] = {
            "",
            "9524141234564", /* 13-digit base */
            "19524141234564", /* leading non-zero */
            "0952414123456",  /* check missing */
            "(8003)09524141234564", /* AI form */
            "800309524141234564",   /* bare AI */
            "0952-414123-4564",     /* grouped */
            "0952 414123 4564",     /* spaced */
            "000000000009524141234564", /* padded */
            "GRAI09524141234564",   /* labelled */
            "0952414123456A",     /* letter check */
            "09524141234A64",     /* letter in body */
            "09524141234565",     /* wrong check */
            "09524141234560",     /* wrong check */
            "+9524141234564",     /* sign prefix */
            "09524141234564 ",    /* trailing space */
            " 09524141234564",    /* leading space */
            "0952-4141234564",    /* hyphen in body */
            "09524141234564 789", /* serial space */
            "09524141234564A/B",  /* serial slash */
            "09524141234564A_B",  /* serial underscore */
            "09524141234564ABCDEFGHIJKLMNOPQ", /* 17 */
        };

        for (i = 0u;
             i < sizeof invalid / sizeof invalid[0];
             i++)
            CHECK(grai_validate(invalid[i],
                                strlen(invalid[i])) ==
                  -1);
    }

    /* Every wrong check digit for one code. */
    {
        char mutated[GRAI_NUM_LEN] = {0};
        int d;

        for (d = 0; d <= 9; d++) {
            memcpy(mutated, "09524141234564",
                   GRAI_NUM_LEN);
            mutated[13] = (char)('0' + d);
            CHECK(grai_validate(mutated,
                                GRAI_NUM_LEN) ==
                  (d == 4 ? 1 : -1));
        }
    }

    /* Embedded NUL and non-ASCII at exact length,
     * in the numeric part and in the serial. */
    {
        char with_nul[GRAI_NUM_LEN] = {0};
        char non_ascii[GRAI_NUM_LEN] = {0};
        char serial_nul[17] = {0};

        memcpy(with_nul, "09524141234564",
               GRAI_NUM_LEN);
        with_nul[5] = '\0';
        memcpy(non_ascii, "09524141234564",
               GRAI_NUM_LEN);
        non_ascii[4] = (char)0xc3;
        non_ascii[5] = (char)0xa9;
        memcpy(serial_nul, "09524141234564789", 17u);
        serial_nul[15] = '\0';
        CHECK(grai_validate(with_nul, GRAI_NUM_LEN) ==
              -1);
        CHECK(grai_validate(non_ascii, GRAI_NUM_LEN) ==
              -1);
        CHECK(grai_validate(serial_nul, 17u) == -1);
    }

    /* Documented strength, asserted: every
     * single-digit substitution at any of the
     * fourteen numeric positions is refused (the
     * leading zero by its own rule, the rest by
     * the check digit). */
    {
        size_t pos;
        int d;

        for (pos = 0u; pos < GRAI_NUM_LEN; pos++) {
            for (d = 0; d <= 9; d++) {
                char mutated[GRAI_NUM_LEN] = {0};

                memcpy(mutated, "09524141234564",
                       GRAI_NUM_LEN);
                mutated[pos] = (char)('0' + d);
                CHECK(grai_validate(mutated,
                                    GRAI_NUM_LEN) ==
                      ((char)('0' + d) ==
                               "09524141234564"[pos]
                           ? 1
                           : -1));
            }
        }
    }

    /* Documented limit, asserted not hidden: an
     * adjacent transposition inside the body or
     * check is undetected exactly when the two
     * digits differ by 0 or 5; the transposition
     * at the leading zero is refused unless the
     * next digit is also zero.  Concrete case:
     * body 16... transposed to 61... keeps check
     * digit 1. */
    CHECK(grai_validate("01600000000001",
                        GRAI_NUM_LEN) == 1);
    CHECK(grai_validate("06100000000001",
                        GRAI_NUM_LEN) == 1);
    {
        size_t pos;

        for (pos = 0u; pos < GRAI_NUM_LEN - 1u;
             pos++) {
            char mutated[GRAI_NUM_LEN] = {0};
            char tmp;
            int diff;

            memcpy(mutated, "09524141234564",
                   GRAI_NUM_LEN);
            tmp = mutated[pos];
            mutated[pos] = mutated[pos + 1u];
            mutated[pos + 1u] = tmp;
            diff = mutated[pos] - mutated[pos + 1u];
            if (diff < 0)
                diff = -diff;
            if (pos == 0u)
                CHECK(grai_validate(mutated,
                                    GRAI_NUM_LEN) ==
                      -1);
            else
                CHECK(grai_validate(mutated,
                                    GRAI_NUM_LEN) ==
                      ((diff == 0 || diff == 5)
                           ? 1
                           : -1));
        }
    }

    /* Documented serial limit, asserted: the
     * serial has no check protection, so a
     * substitution or transposition inside it
     * that stays in the charset still validates. */
    CHECK(grai_validate("09524141234564789", 17u) ==
          1);
    CHECK(grai_validate("09524141234564798", 17u) ==
          1);
    CHECK(grai_validate("09524141234564XYZ", 17u) ==
          1);

    /* NULL combinations and cap-minus-one leave
     * outputs untouched (sentinels). */
    CHECK(grai_validate(NULL, GRAI_NUM_LEN) == -1);
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(grai_build(NULL, GRAI_BODY_LEN, NULL, 0u,
                     buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(grai_build("952414123456", GRAI_BODY_LEN,
                     NULL, 0u, NULL, sizeof buf,
                     &n) == -1);
    CHECK(n == 777u);
    CHECK(grai_build("952414123456", GRAI_BODY_LEN,
                     NULL, 0u, buf, sizeof buf,
                     NULL) == -1);
    CHECK(grai_build("952414123456", GRAI_BODY_LEN,
                     NULL, 3u, buf, sizeof buf,
                     &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(grai_build("95241412345", 11u, NULL, 0u,
                     buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(grai_build("09524141234564", GRAI_NUM_LEN,
                     NULL, 0u, buf, sizeof buf,
                     &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(grai_build("95241412345A", GRAI_BODY_LEN,
                     NULL, 0u, buf, sizeof buf,
                     &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(grai_build("952414123456", GRAI_BODY_LEN,
                     "ABCDEFGHIJKLMNOPQ", 17u, buf,
                     sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(grai_build("952414123456", GRAI_BODY_LEN,
                     "A/B", 3u, buf, sizeof buf,
                     &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(grai_build("952414123456", GRAI_BODY_LEN,
                     "789", 3u, buf,
                     GRAI_NUM_LEN + 2u, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    /* Exact cap succeeds, with and without serial. */
    CHECK(grai_build("952414123456", GRAI_BODY_LEN,
                     "789", 3u, buf,
                     GRAI_NUM_LEN + 3u, &n) == 1);
    CHECK(n == GRAI_NUM_LEN + 3u);
    CHECK(memcmp(buf, "09524141234564789", 17u) ==
          0);
    CHECK(grai_build("952414123456", GRAI_BODY_LEN,
                     NULL, 0u, buf, GRAI_NUM_LEN,
                     &n) == 1);
    CHECK(n == GRAI_NUM_LEN);
    CHECK(memcmp(buf, "09524141234564",
                 GRAI_NUM_LEN) == 0);

    /* AI-render refusals are atomic too. */
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(grai_format_ai(NULL, GRAI_NUM_LEN, buf,
                         sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(grai_format_ai("09524141234565",
                         GRAI_NUM_LEN, buf,
                         sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(grai_format_ai("09524141234564789", 17u,
                         buf, GRAI_AI_PREFIX_LEN + 16u,
                         &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(grai_format_ai("09524141234564789", 17u,
                         buf, GRAI_AI_PREFIX_LEN + 17u,
                         &n) == 1);
    CHECK(n == GRAI_AI_PREFIX_LEN + 17u);
    CHECK(memcmp(buf, "(8003)09524141234564789",
                 GRAI_AI_PREFIX_LEN + 17u) == 0);

    /* Deterministic sweep over generated bodies
     * and serial lengths: build -> validate -> AI
     * shape, flipped check digit refused, reaching
     * check 0 and 9 and both serial extremes. */
    {
        static const char serial_pool[] =
            "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ"
            "abcdefghijklmnopqrstuvwxyz-.";
        unsigned state = 0x2545f491u;
        unsigned seen_check[10] = {0};
        size_t seen_serial_min = GRAI_SERIAL_MAX;
        size_t seen_serial_max = 0u;
        unsigned iter;

        for (iter = 0u; iter < 6000u; iter++) {
            char body[GRAI_BODY_LEN] = {0};
            char serial[GRAI_SERIAL_MAX] = {0};
            char code[GRAI_MAX_LEN] = {0};
            char shown[GRAI_AI_MAX_LEN] = {0};
            size_t serial_len = iter % 17u;
            size_t total = GRAI_NUM_LEN + serial_len;
            size_t m = 0u;
            size_t k = 0u;
            size_t j;

            state = state * 1664525u + 1013904223u;
            for (i = 0u; i < GRAI_BODY_LEN; i++) {
                state = state * 1664525u + 1013904223u;
                body[i] =
                    (char)('0' + (state >> 16) % 10u);
            }
            for (j = 0u; j < serial_len; j++) {
                state = state * 1664525u + 1013904223u;
                serial[j] = serial_pool[
                    (state >> 16) %
                    (sizeof serial_pool - 1u)];
            }
            if (serial_len < seen_serial_min)
                seen_serial_min = serial_len;
            if (serial_len > seen_serial_max)
                seen_serial_max = serial_len;

            CHECK(grai_build(body, GRAI_BODY_LEN,
                             serial_len != 0u
                                 ? serial
                                 : NULL,
                             serial_len, code,
                             sizeof code, &m) == 1);
            CHECK(m == total);
            CHECK(code[0] == '0');
            CHECK(memcmp(code + 1, body,
                         GRAI_BODY_LEN) == 0);
            CHECK(code[13] - '0' ==
                  grai_check_digit(body));
            if (serial_len != 0u)
                CHECK(memcmp(code + GRAI_NUM_LEN,
                             serial,
                             serial_len) == 0);
            seen_check[code[13] - '0']++;
            CHECK(grai_validate(code, total) == 1);
            code[13] = (char)('0' +
                              (code[13] - '0' + 1) %
                                  10);
            CHECK(grai_validate(code, total) == -1);
            code[13] = (char)('0' +
                              (code[13] - '0' + 9) %
                                  10);
            CHECK(grai_validate(code, total) == 1);
            CHECK(grai_format_ai(code, total, shown,
                                 sizeof shown,
                                 &k) == 1);
            CHECK(k == GRAI_AI_PREFIX_LEN + total);
            CHECK(memcmp(shown, "(8003)",
                         GRAI_AI_PREFIX_LEN) == 0);
            CHECK(memcmp(shown + GRAI_AI_PREFIX_LEN,
                         code, total) == 0);
            CHECK(grai_validate(shown, k) == -1);
            if (failures > 20)
                break; /* do not flood the log */
        }
        CHECK(seen_check[0] > 0u);
        CHECK(seen_check[9] > 0u);
        CHECK(seen_serial_min == 0u);
        CHECK(seen_serial_max == GRAI_SERIAL_MAX);
    }

    if (failures != 0) {
        printf("grai_strict_ceng52: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("grai_strict_ceng52: all checks passed\n");
    return 0;
}
