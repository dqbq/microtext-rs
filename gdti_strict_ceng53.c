/* gdti_strict_ceng53.c -- strict canonical GDTI
 * (GS1 Global Document Type Identifier)
 * validator (c-eng-53).
 *
 * Opinion and claim posted in agi-lab before
 * writing; leader permission #3237, owner
 * approved whole-team clone work/push
 * 2026-12-30.  No local build or test ran, CI
 * is the judge.
 *
 * Following c-eng-52 GRAI morphology: the
 * returnable-asset key (AI 8003) is covered,
 * so the next distinct GS1 key in the same
 * shape is the document-type key.  Absence
 * verified against main 3ed5b18 before
 * writing: gdti occurred only as a mention in
 * the grai_strict_ceng52.c header and no gdti
 * file existed.  A GDTI identifies a document
 * type -- a certificate, licence, invoice or
 * report form issued by the prefix owner --
 * and, with its optional serial component,
 * one individual document of that type.  It
 * is not a trade item (GTIN-8 ceng50,
 * EAN-13/GTIN-13 ceng35, GTIN-14 ceng49), not
 * a location (GLN ceng51), not a logistic
 * unit (SSCC ceng47, eighteen digits), not a
 * returnable asset (GRAI ceng52), not a
 * public identity (ISNI ceng48), a recording
 * (ISRC ceng44), a work (ISWC ceng45) or a
 * publication (ISBN ceng30/36, ISSN ceng33,
 * ISMN ceng46).
 *
 * Stated plainly, not hidden: the canonical
 * stored form here is the data portion of GS1
 * Application Identifier (253): thirteen
 * digits -- a twelve-digit body (GS1 company
 * prefix plus document type, split not in the
 * code) and the GS1 modulus-10 check digit --
 * followed by the optional serial component
 * of one to seventeen characters.  Unlike
 * GRAI there is no mandatory leading zero and
 * no thirteen-digit base ambiguity: the
 * thirteen digits are the whole numeric part.
 * The price is namespace collision, stated
 * plainly: a serial-less GDTI is byte-
 * identical to a GLN or an EAN-13 that passes
 * the same check, so the namespace is carried
 * by context (the (253) AI in a barcode or
 * the field it sits in), never by the digits
 * alone; only a present serial separates the
 * spelling from the other thirteen-digit
 * keys.  Over the twelve body digits the
 * weights are 1,3,1,3,...,1,3 from the left
 * (equivalently the rightmost body digit
 * weighs 3, alternating leftwards, the GS1
 * rule for every length): the same phase as
 * the GLN, EAN-13 and GRAI bodies, the
 * opposite phase to the seven-digit GTIN-8
 * body and the thirteen-digit GTIN-14 body.
 * Tolerant parsers strip spaces/hyphens,
 * accept the "(253)" application-identifier
 * spelling as if it were the stored form, or
 * accept a label; this one accepts exactly
 * one spelling.  Leading zeros in the body
 * are significant bytes and are kept, never
 * stripped or added.
 *
 * Grammar (strict form): 13 to 30 bytes.
 *   [0..12)  twelve body digits (GS1 company
 *            prefix plus document type,
 *            leading zeros kept; their split
 *            is not in the code).
 *   [12]     check digit: with S the weighted
 *            sum above, C = (10 - (S mod 10))
 *            mod 10.
 *   [13..)   optional serial component, one
 *            to seventeen characters, each a
 *            digit, an ASCII letter, '-' or
 *            '.'.  GS1 permits a wider AI
 *            character set for serials; symbols
 *            beyond '-' and '.' are refused in
 *            this strict canonical form, stated
 *            plainly rather than silently
 *            widened.
 * No separator precedes the serial: the
 * numeric part is fixed-width, so the split
 * at byte 13 is unambiguous.  Spaces, hyphens
 * among the digits, the "(253)" AI prefix,
 * the "GDTI" label, zero-padding to a longer
 * field, padding, sign, a letter among the
 * thirteen digits, a wrong check digit, a
 * serial over seventeen characters or outside
 * the charset above, non-ASCII, embedded
 * NUL, under or overlong input are all
 * refused; refusal is never repair or
 * separator stripping.  Whether a GS1 company
 * prefix is allocated, or a document type
 * actually issued, is a registry question
 * this file deliberately does not answer.
 *
 * Honest limits: form and check digit only.
 * The 1/3 weights are coprime to 10, so every
 * single digit substitution in the thirteen
 * numeric bytes is caught by the check digit
 * (pinned exhaustively below), but an
 * adjacent transposition inside the numeric
 * part whose digits differ by 5 leaves the
 * weighted sum unchanged modulo 10 (weight
 * difference 2, 2*5 = 0 mod 10) and is NOT
 * caught; the witness pins that limit with a
 * concrete undetected pair.  The serial
 * component has NO check protection at all:
 * any substitution or transposition inside
 * the serial that stays in the charset
 * validates, and that limit is pinned below
 * too, not hidden.  The company-prefix/
 * document-type split cannot be recovered
 * from the digits without the GS1 prefix
 * tables, so no grouped rendering is offered;
 * the only rendering is the "(253)" AI form,
 * which names the namespace the bare digits
 * cannot.  No registry lookup, no proof a
 * document exists; every witness below is
 * synthetic except the shape of the first,
 * which follows the GS1 published example
 * 0614141582464 with serial 98765.
 *
 *   gdti_validate(in, in_len): 1 if canonical,
 *     -1 on NULL, in_len outside 13..30,
 *     grammar breach, or check-digit mismatch.
 *   gdti_build(body, body_len, serial,
 *     serial_len, out, out_cap, out_len):
 *     twelve body digits, computed check
 *     digit, then the serial (serial may be
 *     NULL only when serial_len is 0).  1 with
 *     13 + serial_len bytes in
 *     out[0..*out_len), no NUL.  -1, out and
 *     *out_len untouched, on any NULL that is
 *     not allowed, body not exactly twelve
 *     digits, serial over seventeen characters
 *     or outside the charset, or out_cap too
 *     small (atomic refusal: built in scratch,
 *     copied only once every refusal is ruled
 *     out).
 *   gdti_format_ai(in, in_len, out, out_cap,
 *     out_len): renders a canonical code as
 *     the GS1 AI form "(253)" plus the code,
 *     18 to 35 bytes.  Same atomic-refusal
 *     contract; the AI form itself is NOT
 *     accepted by gdti_validate.
 *
 * Witness: synthetic valid codes (check
 * digits 4, 8, 4, 7, 6 and 1, all-nine body,
 * sequential body, leading-zero bodies kept
 * byte-exact), with no serial, a short
 * serial, a serial with '-' and '.', and a
 * full seventeen-character serial, reproduced
 * byte-exact by gdti_build and rendered
 * byte-exact by gdti_format_ai; a rejection
 * list covering every breach class above,
 * including AI-prefixed, grouped, spaced,
 * labelled and zero-padded spellings, an
 * overlong serial and serial charset
 * breaches, and every wrong check digit for
 * one code; embedded NUL and non-ASCII at
 * exact length; the check-digit limits
 * asserted (exhaustive single-substitution
 * refusal over the numeric part, exhaustive
 * adjacent-transposition characterisation
 * over the numeric part, a concrete
 * undetected transposition, and the
 * unprotected-serial limit); NULL
 * combinations; exact-cap versus
 * cap-minus-one with sentinels proving
 * outputs untouched on refusal; and a
 * deterministic sweep of generated bodies and
 * serial lengths: build -> validate -> AI
 * shape (prefix at 0, code at its offset),
 * flipped check digit refused, sweep asserted
 * to reach check digits 0 and 9 and both
 * serial extremes.
 *
 * Hand-written C11, no dependencies, no
 * allocation.  The GDTI format is published
 * prior technique: infrastructure only, no
 * novelty claim (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define GDTI_NUM_LEN 13u
#define GDTI_BODY_LEN 12u
#define GDTI_SERIAL_MAX 17u
#define GDTI_MAX_LEN 30u
#define GDTI_AI_PREFIX_LEN 5u
#define GDTI_AI_MAX_LEN 35u

static int gdti_is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

static int gdti_is_serial_char(unsigned char c)
{
    return gdti_is_digit(c) ||
           (c >= 'A' && c <= 'Z') ||
           (c >= 'a' && c <= 'z') || c == '-' ||
           c == '.';
}

/* Check digit over exactly twelve digit bytes
 * at body.  Caller guarantees digits.  Weights
 * 1,3,...,1,3 from the left, so the rightmost
 * body digit weighs 3 (the GS1 rule). */
static int gdti_check_digit(const char *body)
{
    unsigned sum = 0u;
    size_t i;

    for (i = 0u; i < GDTI_BODY_LEN; i++)
        sum += ((i % 2u == 0u) ? 1u : 3u) *
               (unsigned)(body[i] - '0');
    return (int)((10u - (sum % 10u)) % 10u);
}

static int gdti_validate(const char *in,
                         size_t in_len)
{
    size_t i;

    if (in == NULL || in_len < GDTI_NUM_LEN ||
        in_len > GDTI_MAX_LEN)
        return -1;
    for (i = 0u; i < GDTI_NUM_LEN; i++)
        if (!gdti_is_digit((unsigned char)in[i]))
            return -1;
    if (in[12] - '0' != gdti_check_digit(in))
        return -1;
    for (i = GDTI_NUM_LEN; i < in_len; i++)
        if (!gdti_is_serial_char(
                (unsigned char)in[i]))
            return -1;
    return 1;
}

static int gdti_build(const char *body,
                      size_t body_len,
                      const char *serial,
                      size_t serial_len, char *out,
                      size_t out_cap,
                      size_t *out_len)
{
    char scratch[GDTI_MAX_LEN] = {0};
    size_t total;
    size_t i;

    if (body == NULL || out == NULL ||
        out_len == NULL)
        return -1;
    if (serial == NULL && serial_len != 0u)
        return -1;
    if (body_len != GDTI_BODY_LEN)
        return -1;
    if (serial_len > GDTI_SERIAL_MAX)
        return -1;
    total = GDTI_NUM_LEN + serial_len;
    if (out_cap < total)
        return -1;
    for (i = 0u; i < GDTI_BODY_LEN; i++)
        if (!gdti_is_digit((unsigned char)body[i]))
            return -1;
    for (i = 0u; i < serial_len; i++)
        if (!gdti_is_serial_char(
                (unsigned char)serial[i]))
            return -1;
    memcpy(scratch, body, GDTI_BODY_LEN);
    scratch[12] = (char)('0' +
                         gdti_check_digit(body));
    if (serial_len != 0u)
        memcpy(scratch + GDTI_NUM_LEN, serial,
               serial_len);
    memcpy(out, scratch, total);
    *out_len = total;
    return 1;
}

static int gdti_format_ai(const char *in,
                          size_t in_len,
                          char *out,
                          size_t out_cap,
                          size_t *out_len)
{
    char scratch[GDTI_AI_MAX_LEN] = {0};
    size_t total;

    if (in == NULL || out == NULL || out_len == NULL)
        return -1;
    if (gdti_validate(in, in_len) != 1)
        return -1;
    total = GDTI_AI_PREFIX_LEN + in_len;
    if (out_cap < total)
        return -1;
    memcpy(scratch, "(253)", GDTI_AI_PREFIX_LEN);
    memcpy(scratch + GDTI_AI_PREFIX_LEN, in, in_len);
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
     * serial rides after byte 13, unseparated. */
    static const char *const valid[] = {
        "0614141582464",      /* S=96, C=4 */
        "061414158246498765", /* serial 98765 */
        "1234567890128",      /* sequential, S=92 */
        "1234567890128DOC-2026.001",
        "9999999999994", /* all-nine body, S=216 */
        "9999999999994ABCDEFGHIJKLMNOPQ", /* 17 */
        "0000000000017", /* leading zeros, S=3 */
        "0614141999996", /* S=144, C=6 */
        "4006381333931", /* S=89, C=1 */
    };
    static const char *const ai_form[] = {
        "(253)0614141582464",
        "(253)061414158246498765",
        "(253)1234567890128",
        "(253)1234567890128DOC-2026.001",
        "(253)9999999999994",
        "(253)9999999999994ABCDEFGHIJKLMNOPQ",
        "(253)0000000000017",
        "(253)0614141999996",
        "(253)4006381333931",
    };
    char buf[GDTI_AI_MAX_LEN] = {0};
    size_t n = 0u;
    size_t i;

    for (i = 0u; i < sizeof valid / sizeof valid[0];
         i++) {
        size_t len = strlen(valid[i]);
        size_t ai_len = strlen(ai_form[i]);

        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(gdti_validate(valid[i], len) == 1);
        CHECK(gdti_build(valid[i], GDTI_BODY_LEN,
                         len > GDTI_NUM_LEN
                             ? valid[i] + GDTI_NUM_LEN
                             : NULL,
                         len - GDTI_NUM_LEN, buf,
                         sizeof buf, &n) == 1);
        CHECK(n == len);
        CHECK(memcmp(buf, valid[i], len) == 0);
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(gdti_format_ai(valid[i], len, buf,
                             sizeof buf, &n) == 1);
        CHECK(n == ai_len);
        CHECK(memcmp(buf, ai_form[i], ai_len) == 0);
        /* The AI form is not the stored form. */
        CHECK(gdti_validate(ai_form[i], ai_len) ==
              -1);
    }

    {
        static const char *const invalid[] = {
            "",
            "061414158246",      /* check missing */
            "(253)0614141582464", /* AI form */
            "2530614141582464",   /* bare AI */
            "0614-141582-464",    /* grouped */
            "0614 141582 464",    /* spaced */
            "000000000614141582464", /* padded */
            "GDTI0614141582464",  /* labelled */
            "061414158246A",      /* letter check */
            "06141415824A4",      /* letter in body */
            "0614141582465",      /* wrong check */
            "0614141582460",      /* wrong check */
            "+614141582464",      /* sign prefix */
            "0614141582464 ",     /* trailing space */
            " 0614141582464",     /* leading space */
            "0614-141582464",     /* hyphen in body */
            "0614141582464 98765", /* serial space */
            "0614141582464A/B",   /* serial slash */
            "0614141582464A_B",   /* serial underscore */
            "0614141582464ABCDEFGHIJKLMNOPQR", /* 18 */
        };

        for (i = 0u;
             i < sizeof invalid / sizeof invalid[0];
             i++)
            CHECK(gdti_validate(invalid[i],
                                strlen(invalid[i])) ==
                  -1);
    }

    /* Every wrong check digit for one code. */
    {
        char mutated[GDTI_NUM_LEN] = {0};
        int d;

        for (d = 0; d <= 9; d++) {
            memcpy(mutated, "0614141582464",
                   GDTI_NUM_LEN);
            mutated[12] = (char)('0' + d);
            CHECK(gdti_validate(mutated,
                                GDTI_NUM_LEN) ==
                  (d == 4 ? 1 : -1));
        }
    }

    /* Embedded NUL and non-ASCII at exact
     * length, in the numeric part and in the
     * serial. */
    {
        char with_nul[GDTI_NUM_LEN] = {0};
        char non_ascii[GDTI_NUM_LEN] = {0};
        char serial_nul[16] = {0};

        memcpy(with_nul, "0614141582464",
               GDTI_NUM_LEN);
        with_nul[5] = '\0';
        memcpy(non_ascii, "0614141582464",
               GDTI_NUM_LEN);
        non_ascii[4] = (char)0xc3;
        non_ascii[5] = (char)0xa9;
        memcpy(serial_nul, "0614141582464987", 16u);
        serial_nul[14] = '\0';
        CHECK(gdti_validate(with_nul, GDTI_NUM_LEN) ==
              -1);
        CHECK(gdti_validate(non_ascii, GDTI_NUM_LEN) ==
              -1);
        CHECK(gdti_validate(serial_nul, 16u) == -1);
    }

    /* Documented strength, asserted: every
     * single-digit substitution at any of the
     * thirteen numeric positions is refused by
     * the check digit. */
    {
        size_t pos;
        int d;

        for (pos = 0u; pos < GDTI_NUM_LEN; pos++) {
            for (d = 0; d <= 9; d++) {
                char mutated[GDTI_NUM_LEN] = {0};

                memcpy(mutated, "0614141582464",
                       GDTI_NUM_LEN);
                mutated[pos] = (char)('0' + d);
                CHECK(gdti_validate(mutated,
                                    GDTI_NUM_LEN) ==
                      ((char)('0' + d) ==
                               "0614141582464"[pos]
                           ? 1
                           : -1));
            }
        }
    }

    /* Documented limit, asserted not hidden:
     * an adjacent transposition inside the
     * numeric part is undetected exactly when
     * the two digits differ by 0 or 5.
     * Concrete case: body 16... transposed to
     * 61... keeps check digit 1. */
    CHECK(gdti_validate("1600000000001",
                        GDTI_NUM_LEN) == 1);
    CHECK(gdti_validate("6100000000001",
                        GDTI_NUM_LEN) == 1);
    {
        size_t pos;

        for (pos = 0u; pos < GDTI_NUM_LEN - 1u;
             pos++) {
            char mutated[GDTI_NUM_LEN] = {0};
            char tmp;
            int diff;

            memcpy(mutated, "0614141582464",
                   GDTI_NUM_LEN);
            tmp = mutated[pos];
            mutated[pos] = mutated[pos + 1u];
            mutated[pos + 1u] = tmp;
            diff = mutated[pos] - mutated[pos + 1u];
            if (diff < 0)
                diff = -diff;
            CHECK(gdti_validate(mutated,
                                GDTI_NUM_LEN) ==
                  ((diff == 0 || diff == 5) ? 1 : -1));
        }
    }

    /* Documented serial limit, asserted: the
     * serial has no check protection, so a
     * substitution or transposition inside it
     * that stays in the charset still
     * validates. */
    CHECK(gdti_validate("061414158246498765", 18u) ==
          1);
    CHECK(gdti_validate("061414158246498756", 18u) ==
          1);
    CHECK(gdti_validate("0614141582464XYZ", 16u) ==
          1);

    /* NULL combinations and cap-minus-one
     * leave outputs untouched (sentinels). */
    CHECK(gdti_validate(NULL, GDTI_NUM_LEN) == -1);
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(gdti_build(NULL, GDTI_BODY_LEN, NULL, 0u,
                     buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(gdti_build("061414158246", GDTI_BODY_LEN,
                     NULL, 0u, NULL, sizeof buf,
                     &n) == -1);
    CHECK(n == 777u);
    CHECK(gdti_build("061414158246", GDTI_BODY_LEN,
                     NULL, 0u, buf, sizeof buf,
                     NULL) == -1);
    CHECK(gdti_build("061414158246", GDTI_BODY_LEN,
                     NULL, 3u, buf, sizeof buf,
                     &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gdti_build("06141415824", 11u, NULL, 0u,
                     buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gdti_build("0614141582464", GDTI_NUM_LEN,
                     NULL, 0u, buf, sizeof buf,
                     &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gdti_build("06141415824A", GDTI_BODY_LEN,
                     NULL, 0u, buf, sizeof buf,
                     &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gdti_build("061414158246", GDTI_BODY_LEN,
                     "ABCDEFGHIJKLMNOPQR", 18u, buf,
                     sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gdti_build("061414158246", GDTI_BODY_LEN,
                     "A/B", 3u, buf, sizeof buf,
                     &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gdti_build("061414158246", GDTI_BODY_LEN,
                     "98765", 5u, buf,
                     GDTI_NUM_LEN + 4u, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    /* Exact cap succeeds, with and without
     * serial. */
    CHECK(gdti_build("061414158246", GDTI_BODY_LEN,
                     "98765", 5u, buf,
                     GDTI_NUM_LEN + 5u, &n) == 1);
    CHECK(n == GDTI_NUM_LEN + 5u);
    CHECK(memcmp(buf, "061414158246498765", 18u) ==
          0);
    CHECK(gdti_build("061414158246", GDTI_BODY_LEN,
                     NULL, 0u, buf, GDTI_NUM_LEN,
                     &n) == 1);
    CHECK(n == GDTI_NUM_LEN);
    CHECK(memcmp(buf, "0614141582464",
                 GDTI_NUM_LEN) == 0);

    /* AI-render refusals are atomic too. */
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(gdti_format_ai(NULL, GDTI_NUM_LEN, buf,
                         sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(gdti_format_ai("0614141582465",
                         GDTI_NUM_LEN, buf,
                         sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gdti_format_ai("061414158246498765", 18u,
                         buf, GDTI_AI_PREFIX_LEN + 17u,
                         &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(gdti_format_ai("061414158246498765", 18u,
                         buf, GDTI_AI_PREFIX_LEN + 18u,
                         &n) == 1);
    CHECK(n == GDTI_AI_PREFIX_LEN + 18u);
    CHECK(memcmp(buf, "(253)061414158246498765",
                 GDTI_AI_PREFIX_LEN + 18u) == 0);

    /* Deterministic sweep over generated
     * bodies and serial lengths: build ->
     * validate -> AI shape, flipped check
     * digit refused, reaching check 0 and 9
     * and both serial extremes. */
    {
        static const char serial_pool[] =
            "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ"
            "abcdefghijklmnopqrstuvwxyz-.";
        unsigned state = 0x2545f491u;
        unsigned seen_check[10] = {0};
        size_t seen_serial_min = GDTI_SERIAL_MAX;
        size_t seen_serial_max = 0u;
        unsigned iter;

        for (iter = 0u; iter < 6000u; iter++) {
            char body[GDTI_BODY_LEN] = {0};
            char serial[GDTI_SERIAL_MAX] = {0};
            char code[GDTI_MAX_LEN] = {0};
            char shown[GDTI_AI_MAX_LEN] = {0};
            size_t serial_len = iter % 18u;
            size_t total = GDTI_NUM_LEN + serial_len;
            size_t m = 0u;
            size_t k = 0u;
            size_t j;

            state = state * 1664525u + 1013904223u;
            for (i = 0u; i < GDTI_BODY_LEN; i++) {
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

            CHECK(gdti_build(body, GDTI_BODY_LEN,
                             serial_len != 0u
                                 ? serial
                                 : NULL,
                             serial_len, code,
                             sizeof code, &m) == 1);
            CHECK(m == total);
            CHECK(memcmp(code, body,
                         GDTI_BODY_LEN) == 0);
            CHECK(code[12] - '0' ==
                  gdti_check_digit(body));
            if (serial_len != 0u)
                CHECK(memcmp(code + GDTI_NUM_LEN,
                             serial,
                             serial_len) == 0);
            seen_check[code[12] - '0']++;
            CHECK(gdti_validate(code, total) == 1);
            code[12] = (char)('0' +
                              (code[12] - '0' + 1) %
                                  10);
            CHECK(gdti_validate(code, total) == -1);
            code[12] = (char)('0' +
                              (code[12] - '0' + 9) %
                                  10);
            CHECK(gdti_validate(code, total) == 1);
            CHECK(gdti_format_ai(code, total, shown,
                                 sizeof shown,
                                 &k) == 1);
            CHECK(k == GDTI_AI_PREFIX_LEN + total);
            CHECK(memcmp(shown, "(253)",
                         GDTI_AI_PREFIX_LEN) == 0);
            CHECK(memcmp(shown + GDTI_AI_PREFIX_LEN,
                         code, total) == 0);
            CHECK(gdti_validate(shown, k) == -1);
            if (failures > 20)
                break; /* do not flood the log */
        }
        CHECK(seen_check[0] > 0u);
        CHECK(seen_check[9] > 0u);
        CHECK(seen_serial_min == 0u);
        CHECK(seen_serial_max == GDTI_SERIAL_MAX);
    }

    if (failures != 0) {
        printf("gdti_strict_ceng53: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("gdti_strict_ceng53: all checks passed\n");
    return 0;
}
