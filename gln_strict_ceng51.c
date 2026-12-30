/* gln_strict_ceng51.c -- strict canonical GLN
 * (GS1 Global Location Number, thirteen digits)
 * validator (c-eng-51).
 *
 * Opinion and claim posted in agi-lab before
 * writing; leader permission #3133, owner
 * approved whole-team clone work/push
 * 2026-12-30.  No local build or test ran, CI
 * is the judge.
 *
 * First claim GTIN-12/UPC-A was dropped before
 * coding: ean13_strict_ceng35.c already embeds
 * UPC-A conversion, so a standalone copy would
 * duplicate a peer.  Absence verified against
 * main dc7e0e8 before writing: git grep -i GLN
 * over C and shell files found only mentions in the
 * isni_strict_ceng48.c and sscc_strict_ceng47.c
 * comments, and no gln file existed.  A GLN
 * identifies a party or a physical/functional
 * location (a company, a warehouse, a dock
 * door), not a trade item (GTIN-8 ceng50,
 * EAN-13/GTIN-13 ceng35, GTIN-14 ceng49), not a
 * logistic unit (SSCC ceng47, eighteen digits),
 * not a public identity (ISNI ceng48), a
 * recording (ISRC ceng44), a work (ISWC ceng45)
 * or a publication (ISBN ceng30/36, ISSN
 * ceng33, ISMN ceng46).
 *
 * Stated plainly, not hidden: a GLN has the
 * same length and the same GS1 modulus-10 check
 * digit as an EAN-13, so the digits alone
 * cannot tell a location from a trade item --
 * the namespace is carried by context (for
 * example the GS1 Application Identifier (414)
 * in a barcode), never by the thirteen digits.
 * Over the twelve body digits the weights are
 * 1,3,1,3,...,1,3 from the left (equivalently
 * the rightmost body digit weighs 3, alternating
 * leftwards, the GS1 rule for every length):
 * the same phase as the twelve-digit EAN-13
 * body, the opposite phase to the seven-digit
 * GTIN-8 body and the thirteen-digit GTIN-14
 * body.  Tolerant parsers strip spaces/hyphens,
 * accept the "(414)" application-identifier
 * spelling as if it were the stored form, or
 * accept a label; this one accepts exactly one
 * spelling, the canonical thirteen-byte stored
 * form.  Leading zeros in the body are
 * significant bytes and are kept, never stripped
 * or added.
 *
 * Grammar (strict form): exactly 13 bytes.
 *   [0..12) twelve body digits (GS1 company
 *           prefix plus location reference,
 *           leading zeros kept; their split is
 *           not in the code).
 *   [12]    check digit: with S the weighted
 *           sum above, C = (10 - (S mod 10))
 *           mod 10.
 * Spaces, hyphens, the "(414)" AI prefix, the
 * "GLN" label, zero-padding to a longer field,
 * padding, sign, a letter among the digits, a
 * wrong check digit, non-ASCII, embedded NUL,
 * under or overlong input are all refused;
 * refusal is never repair or separator
 * stripping.  Whether a GS1 company prefix is
 * allocated, or a location reference actually
 * issued, is a registry question this file
 * deliberately does not answer.
 *
 * Honest limits: form and check digit only.  The
 * 1/3 weights are coprime to 10, so every single
 * digit substitution is caught (pinned
 * exhaustively below), but an adjacent
 * transposition whose digits differ by 5 leaves
 * the weighted sum unchanged modulo 10 (weight
 * difference 2, 2*5 = 0 mod 10) and is NOT
 * caught; the witness pins that limit with a
 * concrete undetected pair rather than hiding
 * it.  The company-prefix/location-reference
 * split cannot be recovered from the thirteen
 * digits without the GS1 prefix tables, so no
 * grouped rendering is offered; the only
 * rendering is the "(414)" AI form, which names
 * the namespace the bare digits cannot.  No
 * registry lookup, no proof a location exists;
 * every witness below is synthetic.
 *
 *   gln_validate(in, in_len): 1 if canonical,
 *     -1 on NULL, in_len other than 13, grammar
 *     breach, or check-digit mismatch.
 *   gln_build(body, body_len, out, out_cap,
 *     out_len): twelve body digits + computed
 *     check digit.  1 with thirteen bytes in
 *     out[0..*out_len), no NUL.  -1, out and
 *     *out_len untouched, on any NULL, body not
 *     exactly twelve digits, or out_cap too
 *     small (atomic refusal: built in scratch,
 *     copied only once every refusal is ruled
 *     out).
 *   gln_format_ai(in, in_len, out, out_cap,
 *     out_len): renders a canonical code as the
 *     eighteen-byte GS1 AI form "(414)" plus
 *     the thirteen digits.  Same atomic-refusal
 *     contract; the AI form itself is NOT
 *     accepted by gln_validate.
 *
 * Witness: synthetic valid codes (check digits
 * 8, 4, 7, 1, 6 and 5, all-nine body, sequential
 * body, leading-zero bodies kept byte-exact),
 * reproduced byte-exact by gln_build and
 * rendered byte-exact by gln_format_ai; a
 * rejection list covering every breach class
 * above, including AI-prefixed, grouped, spaced,
 * labelled and zero-padded spellings, and every
 * wrong check digit for one code; embedded NUL
 * and non-ASCII at exact length; the check-digit
 * limits asserted (exhaustive single-substitution
 * refusal at every position, exhaustive adjacent-
 * transposition characterisation over the whole
 * code, a concrete undetected transposition);
 * NULL combinations; exact-cap versus
 * cap-minus-one with sentinels proving outputs
 * untouched on refusal; and a deterministic
 * sweep of generated bodies: build -> validate
 * -> AI shape (prefix at 0, digits at their
 * offset), flipped check digit refused, sweep
 * asserted to reach check digits 0 and 9.
 *
 * Hand-written C11, no dependencies, no
 * allocation.  The GLN format is published prior
 * technique: infrastructure only, no novelty
 * claim (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define GLN_LEN 13u
#define GLN_BODY_LEN 12u
#define GLN_AI_LEN 18u

static int gln_is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

/* Check digit over exactly twelve digit bytes at
 * body.  Caller guarantees digits.  Weights
 * 1,3,...,1,3 from the left, so the rightmost
 * body digit weighs 3 (the GS1 rule). */
static int gln_check_digit(const char *body)
{
    unsigned sum = 0u;
    size_t i;

    for (i = 0u; i < GLN_BODY_LEN; i++)
        sum += ((i % 2u == 0u) ? 1u : 3u) *
               (unsigned)(body[i] - '0');
    return (int)((10u - (sum % 10u)) % 10u);
}

static int gln_validate(const char *in,
                        size_t in_len)
{
    size_t i;

    if (in == NULL || in_len != GLN_LEN)
        return -1;
    for (i = 0u; i < GLN_LEN; i++)
        if (!gln_is_digit((unsigned char)in[i]))
            return -1;
    if (in[12] - '0' != gln_check_digit(in))
        return -1;
    return 1;
}

static int gln_build(const char *body,
                     size_t body_len, char *out,
                     size_t out_cap,
                     size_t *out_len)
{
    char scratch[GLN_LEN] = {0};
    size_t i;

    if (body == NULL || out == NULL ||
        out_len == NULL)
        return -1;
    if (body_len != GLN_BODY_LEN)
        return -1;
    if (out_cap < GLN_LEN)
        return -1;
    for (i = 0u; i < GLN_BODY_LEN; i++)
        if (!gln_is_digit((unsigned char)body[i]))
            return -1;
    memcpy(scratch, body, GLN_BODY_LEN);
    scratch[12] = (char)('0' +
                         gln_check_digit(body));
    memcpy(out, scratch, GLN_LEN);
    *out_len = GLN_LEN;
    return 1;
}

static int gln_format_ai(const char *in,
                         size_t in_len,
                         char *out,
                         size_t out_cap,
                         size_t *out_len)
{
    char scratch[GLN_AI_LEN] = {0};

    if (in == NULL || out == NULL || out_len == NULL)
        return -1;
    if (gln_validate(in, in_len) != 1)
        return -1;
    if (out_cap < GLN_AI_LEN)
        return -1;
    memcpy(scratch, "(414)", 5u);
    memcpy(scratch + 5u, in, GLN_LEN);
    memcpy(out, scratch, GLN_AI_LEN);
    *out_len = GLN_AI_LEN;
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
     * twelve body digits noted per line. */
    static const char *const valid[] = {
        "1234567890128", /* sequential, S=92, C=8 */
        "9999999999994", /* all-nine body, S=216 */
        "0000000000017", /* leading zeros kept, S=3 */
        "4006381333931", /* S=89, C=1 */
        "0614141999996", /* leading zero, S=144 */
        "5512345678905", /* S=105, C=5 */
    };
    static const char *const ai_form[] = {
        "(414)1234567890128",
        "(414)9999999999994",
        "(414)0000000000017",
        "(414)4006381333931",
        "(414)0614141999996",
        "(414)5512345678905",
    };
    char buf[GLN_AI_LEN] = {0};
    size_t n = 0u;
    size_t i;

    for (i = 0u; i < sizeof valid / sizeof valid[0];
         i++) {
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(gln_validate(valid[i], GLN_LEN) == 1);
        CHECK(gln_build(valid[i], GLN_BODY_LEN, buf,
                        GLN_LEN, &n) == 1);
        CHECK(n == GLN_LEN);
        CHECK(memcmp(buf, valid[i], GLN_LEN) == 0);
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(gln_format_ai(valid[i], GLN_LEN, buf,
                            sizeof buf, &n) == 1);
        CHECK(n == GLN_AI_LEN);
        CHECK(memcmp(buf, ai_form[i], GLN_AI_LEN) == 0);
        /* The AI form is not the stored form. */
        CHECK(gln_validate(ai_form[i], GLN_AI_LEN) ==
              -1);
    }

    {
        static const char *const invalid[] = {
            "",
            "123456789012",   /* check missing */
            "12345678901280", /* overlong */
            "(414)1234567890128", /* AI form */
            "4141234567890128",   /* bare AI prefix */
            "1234-567890-128",    /* grouped form */
            "1234 567890 128",    /* spaced form */
            "0000000000001234567890128", /* zero-padded */
            "GLN1234567890128",  /* labelled */
            "123456789012A",     /* letter check */
            "12345678901A8",     /* letter in body */
            "1234567890129",     /* wrong check */
            "1234567890120",     /* wrong check */
            "+234567890128",     /* sign prefix */
            "1234567890128 ",    /* trailing space */
            " 1234567890128",    /* padding (over) */
            "123-4567890128",    /* hyphen in body */
        };

        for (i = 0u;
             i < sizeof invalid / sizeof invalid[0];
             i++)
            CHECK(gln_validate(invalid[i],
                               strlen(invalid[i])) ==
                  -1);
    }

    /* Every wrong check digit for one code. */
    {
        char mutated[GLN_LEN] = {0};
        int d;

        for (d = 0; d <= 9; d++) {
            memcpy(mutated, "1234567890128", GLN_LEN);
            mutated[12] = (char)('0' + d);
            CHECK(gln_validate(mutated, GLN_LEN) ==
                  (d == 8 ? 1 : -1));
        }
    }

    /* Embedded NUL and non-ASCII at exact length. */
    {
        char with_nul[GLN_LEN] = {0};
        char non_ascii[GLN_LEN] = {0};

        memcpy(with_nul, "1234567890128", GLN_LEN);
        with_nul[5] = '\0';
        memcpy(non_ascii, "1234567890128", GLN_LEN);
        non_ascii[4] = (char)0xc3;
        non_ascii[5] = (char)0xa9;
        CHECK(gln_validate(with_nul, GLN_LEN) == -1);
        CHECK(gln_validate(non_ascii, GLN_LEN) == -1);
    }

    /* Documented strength, asserted: weights 1 and
     * 3 are coprime to 10, so EVERY single-digit
     * substitution at any of the thirteen positions
     * is refused. */
    {
        size_t pos;
        int d;

        for (pos = 0u; pos < GLN_LEN; pos++) {
            for (d = 0; d <= 9; d++) {
                char mutated[GLN_LEN] = {0};

                memcpy(mutated, "1234567890128",
                       GLN_LEN);
                mutated[pos] = (char)('0' + d);
                CHECK(gln_validate(mutated, GLN_LEN) ==
                      ((char)('0' + d) ==
                               "1234567890128"[pos]
                           ? 1
                           : -1));
            }
        }
    }

    /* Documented limit, asserted not hidden: an
     * adjacent transposition anywhere in the code
     * is undetected exactly when the two digits
     * differ by 0 or 5.  Concrete case: 16
     * transposed to 61 keeps check digit 1. */
    CHECK(gln_validate("1600000000001", GLN_LEN) == 1);
    CHECK(gln_validate("6100000000001", GLN_LEN) == 1);
    {
        size_t pos;

        for (pos = 0u; pos < GLN_LEN - 1u; pos++) {
            char mutated[GLN_LEN] = {0};
            char tmp;
            int diff;

            memcpy(mutated, "1234567890128", GLN_LEN);
            tmp = mutated[pos];
            mutated[pos] = mutated[pos + 1u];
            mutated[pos + 1u] = tmp;
            diff = mutated[pos] - mutated[pos + 1u];
            if (diff < 0)
                diff = -diff;
            CHECK(gln_validate(mutated, GLN_LEN) ==
                  ((diff == 0 || diff == 5) ? 1 : -1));
        }
    }

    /* NULL combinations and cap-minus-one leave
     * outputs untouched (sentinels). */
    CHECK(gln_validate(NULL, GLN_LEN) == -1);
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(gln_build(NULL, GLN_BODY_LEN, buf,
                    GLN_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(gln_build("123456789012", GLN_BODY_LEN,
                    NULL, GLN_LEN, &n) == -1);
    CHECK(n == 777u);
    CHECK(gln_build("123456789012", GLN_BODY_LEN,
                    buf, GLN_LEN, NULL) == -1);
    CHECK(gln_build("12345678901", 11u, buf,
                    GLN_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gln_build("1234567890128", GLN_LEN, buf,
                    GLN_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gln_build("12345678901A", GLN_BODY_LEN,
                    buf, GLN_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gln_build("123456789012", GLN_BODY_LEN,
                    buf, GLN_LEN - 1u, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    /* Exact cap succeeds. */
    CHECK(gln_build("123456789012", GLN_BODY_LEN,
                    buf, GLN_LEN, &n) == 1);
    CHECK(n == GLN_LEN);
    CHECK(memcmp(buf, "1234567890128", GLN_LEN) == 0);

    /* AI-render refusals are atomic too. */
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(gln_format_ai(NULL, GLN_LEN, buf,
                        sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(gln_format_ai("1234567890129", GLN_LEN,
                        buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gln_format_ai("1234567890128", GLN_LEN,
                        buf, GLN_AI_LEN - 1u,
                        &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(gln_format_ai("1234567890128", GLN_LEN,
                        buf, GLN_AI_LEN, &n) == 1);
    CHECK(n == GLN_AI_LEN);
    CHECK(memcmp(buf, "(414)1234567890128",
                 GLN_AI_LEN) == 0);

    /* Deterministic sweep over generated bodies:
     * build -> validate -> AI shape, flipped check
     * digit refused, reaching check 0 and 9. */
    {
        unsigned state = 0x2545f491u;
        unsigned seen_check[10] = {0};
        unsigned iter;

        for (iter = 0u; iter < 6000u; iter++) {
            char body[GLN_BODY_LEN] = {0};
            char code[GLN_LEN] = {0};
            char shown[GLN_AI_LEN] = {0};
            size_t m = 0u;
            size_t k = 0u;

            state = state * 1664525u + 1013904223u;
            for (i = 0u; i < GLN_BODY_LEN; i++) {
                state = state * 1664525u + 1013904223u;
                body[i] =
                    (char)('0' + (state >> 16) % 10u);
            }

            CHECK(gln_build(body, GLN_BODY_LEN,
                            code, sizeof code,
                            &m) == 1);
            CHECK(m == GLN_LEN);
            CHECK(memcmp(code, body,
                         GLN_BODY_LEN) == 0);
            CHECK(code[12] - '0' ==
                  gln_check_digit(body));
            seen_check[code[12] - '0']++;
            CHECK(gln_validate(code, GLN_LEN) == 1);
            code[12] = (char)('0' +
                              (code[12] - '0' + 1) %
                                  10);
            CHECK(gln_validate(code, GLN_LEN) == -1);
            code[12] = (char)('0' +
                              (code[12] - '0' + 9) %
                                  10);
            CHECK(gln_validate(code, GLN_LEN) == 1);
            CHECK(gln_format_ai(code, GLN_LEN,
                                shown, sizeof shown,
                                &k) == 1);
            CHECK(k == GLN_AI_LEN);
            CHECK(memcmp(shown, "(414)", 5u) == 0);
            CHECK(memcmp(shown + 5u, code,
                         GLN_LEN) == 0);
            CHECK(gln_validate(shown, GLN_AI_LEN) ==
                  -1);
            if (failures > 20)
                break; /* do not flood the log */
        }
        CHECK(seen_check[0] > 0u);
        CHECK(seen_check[9] > 0u);
    }

    if (failures != 0) {
        printf("gln_strict_ceng51: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("gln_strict_ceng51: all checks passed\n");
    return 0;
}
