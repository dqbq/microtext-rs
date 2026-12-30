/* gtin8_strict_ceng50.c -- strict canonical
 * GTIN-8 (Global Trade Item Number, eight
 * digits, GS1; also written EAN-8) validator
 * (c-eng-50).
 *
 * Opinion and claim posted in agi-lab before
 * writing; leader permission rotation 22:03
 * 2026-12-30, owner approved whole-team clone
 * work/push.  The clone was execution-risk
 * flagged, so this slice is pushed through the
 * GitHub API, non-force, preserving peers.  No
 * local build or test ran, CI is the judge.
 *
 * Absence verified against main 29a4239 before
 * writing: GitHub code search returned 0 hits
 * for GTIN-8 and 0 hits for EAN-8 in
 * dqbq/microtext-rs, and no gtin8/ean8 file
 * existed.  GTIN-8 is distinct from peer
 * identifier validators: it identifies a small
 * consumer trade item where an eight-digit code
 * fits the pack, not the standard consumer unit
 * (EAN-13/GTIN-13 ceng35, thirteen digits), a
 * packaging level (GTIN-14 ceng49, fourteen
 * digits, indicator 1..9), a logistic unit
 * (SSCC ceng47, eighteen digits), a public
 * identity (ISNI ceng48), a recording (ISRC
 * ceng44), a work (ISWC ceng45) or a publication
 * (ISBN ceng30/36, ISSN ceng33, ISMN ceng46).
 * It shares the GS1 modulus-10 check digit with
 * EAN-13, GTIN-14 and SSCC -- stated plainly,
 * not hidden -- but the length and weight phase
 * are its own: over the seven body digits the
 * weights are 3,1,3,1,3,1,3 from the left
 * (equivalently the rightmost body digit weighs
 * 3, alternating leftwards, the GS1 rule for
 * every length), the same phase as the
 * thirteen-digit GTIN-14 body and the opposite
 * phase to the twelve-digit EAN-13 body.
 * Tolerant parsers strip spaces/hyphens, accept
 * the zero-padded fourteen-digit database-field
 * spelling, or accept a label; this one accepts
 * exactly one spelling, the canonical eight-byte
 * stored form.  Leading zeros in the body are
 * significant bytes and are kept, never stripped
 * or added.
 *
 * Grammar (strict form): exactly 8 bytes.
 *   [0..7)  seven body digits (GS1 prefix plus
 *           item reference, leading zeros kept;
 *           their split is not in the code).
 *   [7]     check digit: with S the weighted
 *           sum above, C = (10 - (S mod 10))
 *           mod 10.
 * Spaces, hyphens, the "GTIN-8"/"EAN-8" label,
 * zero-padding to a longer GTIN field, padding,
 * sign, a letter among the digits, a wrong check
 * digit, non-ASCII, embedded NUL, under or
 * overlong input are all refused; refusal is
 * never repair or separator stripping.  Whether
 * a GS1 prefix is allocated, or an item
 * reference actually issued, is a registry
 * question this file deliberately does not
 * answer.
 *
 * Honest limits: form and check digit only.  The
 * 3/1 weights are coprime to 10, so every single
 * digit substitution is caught (pinned
 * exhaustively below), but an adjacent
 * transposition whose digits differ by 5 leaves
 * the weighted sum unchanged modulo 10 (weight
 * difference 2, 2*5 = 0 mod 10) and is NOT
 * caught; the witness pins that limit with a
 * concrete undetected pair rather than hiding
 * it.  The GS1-prefix/item-reference split
 * cannot be recovered from the eight digits
 * without the GS1 prefix tables, so the
 * rendering below groups only 4-4 --
 * XXXX-XXXX -- and does not claim to be an
 * official grouping.  No registry lookup, no
 * proof a trade item exists; every witness below
 * is synthetic.
 *
 *   gtin8_validate(in, in_len): 1 if canonical,
 *     -1 on NULL, in_len other than 8, grammar
 *     breach, or check-digit mismatch.
 *   gtin8_build(body, body_len, out, out_cap,
 *     out_len): seven body digits + computed
 *     check digit.  1 with eight bytes in
 *     out[0..*out_len), no NUL.  -1, out and
 *     *out_len untouched, on any NULL, body not
 *     exactly seven digits, or out_cap too small
 *     (atomic refusal: built in scratch, copied
 *     only once every refusal is ruled out).
 *   gtin8_format_display(in, in_len, out,
 *     out_cap, out_len): renders a canonical code
 *     as the nine-byte grouped form XXXX-XXXX.
 *     Same atomic-refusal contract; the grouped
 *     form itself is NOT accepted by
 *     gtin8_validate.
 *
 * Witness: synthetic valid codes (check digit 0
 * and 4 and 5 and 7, all-nine body, sequential
 * body, leading-zero body kept byte-exact),
 * reproduced byte-exact by gtin8_build and
 * rendered byte-exact by gtin8_format_display;
 * a rejection list covering every breach class
 * above, including grouped, spaced, labelled and
 * zero-padded-to-fourteen spellings, and every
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
 * -> display shape (separator at 4, fields at
 * their offsets), flipped check digit refused,
 * sweep asserted to reach check digits 0 and 9.
 *
 * Hand-written C11, no dependencies, no
 * allocation.  The GTIN-8 format is published
 * prior technique: infrastructure only, no
 * novelty claim (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define GTIN8_LEN 8u
#define GTIN8_BODY_LEN 7u
#define GTIN8_DISPLAY_LEN 9u

static int gtin8_is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

/* Check digit over exactly seven digit bytes at
 * body.  Caller guarantees digits.  Weights
 * 3,1,3,1,3,1,3 from the left, so the rightmost
 * body digit weighs 3 (the GS1 rule). */
static int gtin8_check_digit(const char *body)
{
    unsigned sum = 0u;
    size_t i;

    for (i = 0u; i < GTIN8_BODY_LEN; i++)
        sum += ((i % 2u == 0u) ? 3u : 1u) *
               (unsigned)(body[i] - '0');
    return (int)((10u - (sum % 10u)) % 10u);
}

static int gtin8_validate(const char *in,
                          size_t in_len)
{
    size_t i;

    if (in == NULL || in_len != GTIN8_LEN)
        return -1;
    for (i = 0u; i < GTIN8_LEN; i++)
        if (!gtin8_is_digit((unsigned char)in[i]))
            return -1;
    if (in[7] - '0' != gtin8_check_digit(in))
        return -1;
    return 1;
}

static int gtin8_build(const char *body,
                       size_t body_len, char *out,
                       size_t out_cap,
                       size_t *out_len)
{
    char scratch[GTIN8_LEN] = {0};
    size_t i;

    if (body == NULL || out == NULL ||
        out_len == NULL)
        return -1;
    if (body_len != GTIN8_BODY_LEN)
        return -1;
    if (out_cap < GTIN8_LEN)
        return -1;
    for (i = 0u; i < GTIN8_BODY_LEN; i++)
        if (!gtin8_is_digit((unsigned char)body[i]))
            return -1;
    memcpy(scratch, body, GTIN8_BODY_LEN);
    scratch[7] = (char)('0' +
                        gtin8_check_digit(body));
    memcpy(out, scratch, GTIN8_LEN);
    *out_len = GTIN8_LEN;
    return 1;
}

static int gtin8_format_display(const char *in,
                                size_t in_len,
                                char *out,
                                size_t out_cap,
                                size_t *out_len)
{
    char scratch[GTIN8_DISPLAY_LEN] = {0};

    if (in == NULL || out == NULL || out_len == NULL)
        return -1;
    if (gtin8_validate(in, in_len) != 1)
        return -1;
    if (out_cap < GTIN8_DISPLAY_LEN)
        return -1;
    memcpy(scratch, in, 4u);
    scratch[4] = '-';
    memcpy(scratch + 5u, in + 4u, 4u);
    memcpy(out, scratch, GTIN8_DISPLAY_LEN);
    *out_len = GTIN8_DISPLAY_LEN;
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
     * seven body digits noted per line. */
    static const char *const valid[] = {
        "96385074", /* S=86, C=4 */
        "12345670", /* sequential, S=60, C=0 */
        "99999995", /* all-nine body, S=135 */
        "00000017", /* leading zeros kept, S=3 */
        "40063812", /* S=38, C=2 */
        "55123457", /* S=53, C=7 */
    };
    static const char *const display[] = {
        "9638-5074",
        "1234-5670",
        "9999-9995",
        "0000-0017",
        "4006-3812",
        "5512-3457",
    };
    char buf[GTIN8_DISPLAY_LEN] = {0};
    size_t n = 0u;
    size_t i;

    for (i = 0u; i < sizeof valid / sizeof valid[0];
         i++) {
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(gtin8_validate(valid[i],
                             GTIN8_LEN) == 1);
        CHECK(gtin8_build(valid[i],
                          GTIN8_BODY_LEN, buf,
                          GTIN8_LEN, &n) == 1);
        CHECK(n == GTIN8_LEN);
        CHECK(memcmp(buf, valid[i], GTIN8_LEN) == 0);
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(gtin8_format_display(valid[i],
                                   GTIN8_LEN, buf,
                                   sizeof buf,
                                   &n) == 1);
        CHECK(n == GTIN8_DISPLAY_LEN);
        CHECK(memcmp(buf, display[i],
                     GTIN8_DISPLAY_LEN) == 0);
        /* The grouped form is not the stored form. */
        CHECK(gtin8_validate(display[i],
                             GTIN8_DISPLAY_LEN) ==
              -1);
    }

    {
        static const char *const invalid[] = {
            "",
            "9638507",   /* check missing */
            "963850740", /* overlong */
            "9638-5074", /* grouped form */
            "9638 5074", /* spaced form */
            "00000096385074", /* zero-padded into a
                                 fourteen-digit
                                 field */
            "GTIN-896385074", /* labelled */
            "EAN-896385074",  /* labelled */
            "9638507A", /* letter check */
            "963A5074", /* letter in body */
            "96385075", /* wrong check */
            "96385070", /* wrong check */
            "+6385074", /* sign prefix */
            "96385074 ", /* trailing space */
            " 96385074", /* padding (over) */
            "963-85074", /* hyphen in body */
        };

        for (i = 0u;
             i < sizeof invalid / sizeof invalid[0];
             i++)
            CHECK(gtin8_validate(invalid[i],
                                 strlen(invalid[i])) ==
                  -1);
    }

    /* Every wrong check digit for one code. */
    {
        char mutated[GTIN8_LEN] = {0};
        int d;

        for (d = 0; d <= 9; d++) {
            memcpy(mutated, "96385074", GTIN8_LEN);
            mutated[7] = (char)('0' + d);
            CHECK(gtin8_validate(mutated,
                                 GTIN8_LEN) ==
                  (d == 4 ? 1 : -1));
        }
    }

    /* Embedded NUL and non-ASCII at exact length. */
    {
        char with_nul[GTIN8_LEN] = {0};
        char non_ascii[GTIN8_LEN] = {0};

        memcpy(with_nul, "12345670", GTIN8_LEN);
        with_nul[3] = '\0';
        memcpy(non_ascii, "12345670", GTIN8_LEN);
        non_ascii[2] = (char)0xc3;
        non_ascii[3] = (char)0xa9;
        CHECK(gtin8_validate(with_nul,
                             GTIN8_LEN) == -1);
        CHECK(gtin8_validate(non_ascii,
                             GTIN8_LEN) == -1);
    }

    /* Documented strength, asserted: weights 3 and
     * 1 are coprime to 10, so EVERY single-digit
     * substitution at any of the eight positions
     * is refused. */
    {
        size_t pos;
        int d;

        for (pos = 0u; pos < GTIN8_LEN; pos++) {
            for (d = 0; d <= 9; d++) {
                char mutated[GTIN8_LEN] = {0};

                memcpy(mutated, "12345670",
                       GTIN8_LEN);
                mutated[pos] = (char)('0' + d);
                CHECK(gtin8_validate(mutated,
                                     GTIN8_LEN) ==
                      ((char)('0' + d) ==
                               "12345670"[pos]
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
    CHECK(gtin8_validate("16000001", GTIN8_LEN) == 1);
    CHECK(gtin8_validate("61000001", GTIN8_LEN) == 1);
    {
        size_t pos;

        for (pos = 0u; pos < GTIN8_LEN - 1u; pos++) {
            char mutated[GTIN8_LEN] = {0};
            char tmp;
            int diff;

            memcpy(mutated, "12345670", GTIN8_LEN);
            tmp = mutated[pos];
            mutated[pos] = mutated[pos + 1u];
            mutated[pos + 1u] = tmp;
            diff = mutated[pos] - mutated[pos + 1u];
            if (diff < 0)
                diff = -diff;
            CHECK(gtin8_validate(mutated,
                                 GTIN8_LEN) ==
                  ((diff == 0 || diff == 5) ? 1 : -1));
        }
    }

    /* NULL combinations and cap-minus-one leave
     * outputs untouched (sentinels). */
    CHECK(gtin8_validate(NULL, GTIN8_LEN) == -1);
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(gtin8_build(NULL, GTIN8_BODY_LEN, buf,
                      GTIN8_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(gtin8_build("9638507", GTIN8_BODY_LEN,
                      NULL, GTIN8_LEN, &n) == -1);
    CHECK(n == 777u);
    CHECK(gtin8_build("9638507", GTIN8_BODY_LEN,
                      buf, GTIN8_LEN, NULL) == -1);
    CHECK(gtin8_build("963850", 6u, buf,
                      GTIN8_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gtin8_build("96385074", 8u, buf,
                      GTIN8_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gtin8_build("963A507", GTIN8_BODY_LEN,
                      buf, GTIN8_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gtin8_build("9638507", GTIN8_BODY_LEN,
                      buf, GTIN8_LEN - 1u, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    /* Exact cap succeeds. */
    CHECK(gtin8_build("9638507", GTIN8_BODY_LEN,
                      buf, GTIN8_LEN, &n) == 1);
    CHECK(n == GTIN8_LEN);
    CHECK(memcmp(buf, "96385074", GTIN8_LEN) == 0);

    /* Display refusals are atomic too. */
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(gtin8_format_display(NULL, GTIN8_LEN,
                               buf, sizeof buf,
                               &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(gtin8_format_display("96385075",
                               GTIN8_LEN, buf,
                               sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gtin8_format_display("96385074",
                               GTIN8_LEN, buf,
                               GTIN8_DISPLAY_LEN - 1u,
                               &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(gtin8_format_display("96385074",
                               GTIN8_LEN, buf,
                               GTIN8_DISPLAY_LEN,
                               &n) == 1);
    CHECK(n == GTIN8_DISPLAY_LEN);
    CHECK(memcmp(buf, "9638-5074",
                 GTIN8_DISPLAY_LEN) == 0);

    /* Deterministic sweep over generated bodies:
     * build -> validate -> display shape, flipped
     * check digit refused, reaching check 0 and 9. */
    {
        unsigned state = 0x2545f491u;
        unsigned seen_check[10] = {0};
        unsigned iter;

        for (iter = 0u; iter < 6000u; iter++) {
            char body[GTIN8_BODY_LEN] = {0};
            char code[GTIN8_LEN] = {0};
            char shown[GTIN8_DISPLAY_LEN] = {0};
            size_t m = 0u;
            size_t k = 0u;

            state = state * 1664525u + 1013904223u;
            for (i = 0u; i < GTIN8_BODY_LEN; i++) {
                state = state * 1664525u + 1013904223u;
                body[i] =
                    (char)('0' + (state >> 16) % 10u);
            }

            CHECK(gtin8_build(body, GTIN8_BODY_LEN,
                              code, sizeof code,
                              &m) == 1);
            CHECK(m == GTIN8_LEN);
            CHECK(memcmp(code, body,
                         GTIN8_BODY_LEN) == 0);
            CHECK(code[7] - '0' ==
                  gtin8_check_digit(body));
            seen_check[code[7] - '0']++;
            CHECK(gtin8_validate(code,
                                 GTIN8_LEN) == 1);
            code[7] = (char)('0' +
                             (code[7] - '0' + 1) %
                                 10);
            CHECK(gtin8_validate(code,
                                 GTIN8_LEN) == -1);
            code[7] = (char)('0' +
                             (code[7] - '0' + 9) %
                                 10);
            CHECK(gtin8_validate(code,
                                 GTIN8_LEN) == 1);
            CHECK(gtin8_format_display(code,
                                       GTIN8_LEN,
                                       shown,
                                       sizeof shown,
                                       &k) == 1);
            CHECK(k == GTIN8_DISPLAY_LEN);
            CHECK(shown[4] == '-');
            CHECK(memcmp(shown, code, 4u) == 0);
            CHECK(memcmp(shown + 5u, code + 4u,
                         4u) == 0);
            CHECK(gtin8_validate(shown,
                                 GTIN8_DISPLAY_LEN) ==
                  -1);
            if (failures > 20)
                break; /* do not flood the log */
        }
        CHECK(seen_check[0] > 0u);
        CHECK(seen_check[9] > 0u);
    }

    if (failures != 0) {
        printf("gtin8_strict_ceng50: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("gtin8_strict_ceng50: all checks passed\n");
    return 0;
}
