/* gtin14_strict_ceng49.c -- strict canonical
 * GTIN-14 (Global Trade Item Number, fourteen
 * digits, GS1 General Specifications) validator
 * (c-eng-49).
 *
 * Opinion and claim posted in agi-lab (#3060)
 * before writing; leader permission rotation
 * 21:45 2026-12-30, owner approved whole-team
 * clone work/push.  No local build or test ran,
 * CI is the judge.
 *
 * Absence verified against main head 70b266d
 * before writing: grep -i for GTIN over
 * *.c/*.sh/*.md matched only two comments -- the
 * EAN-13 file (ceng35) naming itself GS1 GTIN-13,
 * and the ISNI file (ceng48) listing GTIN among
 * absent identifiers; no GTIN-14 validator
 * existed, and agi-lab had no GTIN claim.  GTIN-14
 * is distinct from peer identifier validators: it
 * identifies a packaging level of a trade item
 * (a case or inner pack of the consumer unit),
 * not the consumer unit itself (EAN-13/GTIN-13
 * ceng35, thirteen digits), a logistic unit
 * (SSCC ceng47, eighteen digits), a public
 * identity (ISNI ceng48), a recording (ISRC
 * ceng44), a work (ISWC ceng45) or a publication
 * (ISBN ceng30/36, ISSN ceng33, ISMN ceng46).
 * It shares the GS1 modulus-10 check digit with
 * EAN-13 and SSCC -- stated plainly, not hidden
 * -- but the length, the indicator digit and the
 * weight phase differ: over the thirteen body
 * digits the weights are 3,1,3,1,... from the
 * left (equivalently the rightmost body digit
 * weighs 3, alternating leftwards, the GS1 rule
 * for every length), the same phase as the
 * seventeen-digit SSCC body and the opposite
 * phase to the twelve-digit EAN-13 body.
 * Tolerant parsers strip spaces/hyphens or accept
 * the "(01)" application-identifier prefix used
 * in barcodes; this one accepts exactly one
 * spelling, the canonical fourteen-byte stored
 * form.
 *
 * Grammar (strict form): exactly 14 bytes.
 *   [0]      indicator digit, '1'..'9': '1'..'8'
 *            are packaging levels, '9' marks a
 *            variable-measure item.  '0' is
 *            refused: a zero in this position is
 *            a shorter GTIN zero-padded into a
 *            fourteen-digit database field, not
 *            a GTIN-14.
 *   [1..13)  the twelve body digits of the
 *            contained item's GTIN-13 (GS1 company
 *            prefix plus item reference, leading
 *            zeros kept; their split is not in
 *            the code).
 *   [13]     check digit: with S the weighted
 *            sum above, C = (10 - (S mod 10))
 *            mod 10.
 * Spaces, hyphens, the "GTIN-14" label, the
 * "(01)" barcode prefix, a zero indicator,
 * padding, sign, a letter among the digits, a
 * wrong check digit, non-ASCII, embedded NUL,
 * under or overlong input are all refused;
 * refusal is never repair or separator stripping.
 * Whether a company prefix is allocated, or an
 * item reference actually issued, is a registry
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
 * caught, unless it moves a zero into the
 * indicator position, which the indicator rule
 * then refuses; the witness pins both halves of
 * that characterisation rather than hiding them.
 * The company-prefix/item-reference split cannot
 * be recovered from the fourteen digits without
 * the GS1 prefix tables, so the rendering below
 * groups only the indicator and check digits --
 * X-XXXXXXXXXXXX-C -- and does not claim to be
 * an official grouping.  No registry lookup, no
 * proof a trade item exists; every witness below
 * is synthetic.
 *
 *   gtin14_validate(in, in_len): 1 if canonical,
 *     -1 on NULL, in_len other than 14, grammar
 *     breach, or check-digit mismatch.
 *   gtin14_build(body, body_len, out, out_cap,
 *     out_len): thirteen body digits (indicator
 *     '1'..'9' plus twelve digits) + computed
 *     check digit.  1 with fourteen bytes in
 *     out[0..*out_len), no NUL.  -1, out and
 *     *out_len untouched, on any NULL, body not
 *     exactly thirteen digits with a non-zero
 *     indicator, or out_cap too small (atomic
 *     refusal: built in scratch, copied only once
 *     every refusal is ruled out).
 *   gtin14_format_display(in, in_len, out,
 *     out_cap, out_len): renders a canonical code
 *     as the sixteen-byte indicator-grouped form
 *     X-XXXXXXXXXXXX-C.  Same atomic-refusal
 *     contract; the grouped form itself is NOT
 *     accepted by gtin14_validate.
 *
 * Witness: synthetic valid codes (indicator 1, 8
 * and 9, all-nine body, sequential body, check
 * digit 0), reproduced byte-exact by gtin14_build
 * and rendered byte-exact by
 * gtin14_format_display; a rejection list
 * covering every breach class above, including
 * grouped, spaced, labelled and "(01)"-prefixed
 * spellings, the zero-padded shorter-GTIN form
 * with a correct check digit, and every wrong
 * check digit for one code; embedded NUL and
 * non-ASCII at exact length; the check-digit
 * limits asserted (exhaustive single-substitution
 * refusal at every position, exhaustive adjacent-
 * transposition characterisation over the whole
 * code, a concrete undetected transposition, and
 * the indicator-zero transposition the grammar
 * still refuses); NULL combinations; exact-cap
 * versus cap-minus-one with sentinels proving
 * outputs untouched on refusal; and a
 * deterministic sweep of generated bodies:
 * build -> validate -> display shape (separators
 * at 1/14, fields at their offsets), flipped
 * check digit refused, sweep asserted to reach
 * check digits 0 and 9.
 *
 * Hand-written C11, no dependencies, no
 * allocation.  The GTIN-14 format is published
 * prior technique: infrastructure only, no
 * novelty claim (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define GTIN14_LEN 14u
#define GTIN14_BODY_LEN 13u
#define GTIN14_DISPLAY_LEN 16u

static int gtin14_is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

/* Check digit over exactly thirteen digit bytes
 * at body.  Caller guarantees digits.  Weights
 * 3,1,3,1,... from the left, so the rightmost
 * body digit weighs 3 (the GS1 rule). */
static int gtin14_check_digit(const char *body)
{
    unsigned sum = 0u;
    size_t i;

    for (i = 0u; i < GTIN14_BODY_LEN; i++)
        sum += ((i % 2u == 0u) ? 3u : 1u) *
               (unsigned)(body[i] - '0');
    return (int)((10u - (sum % 10u)) % 10u);
}

static int gtin14_validate(const char *in,
                           size_t in_len)
{
    size_t i;

    if (in == NULL || in_len != GTIN14_LEN)
        return -1;
    if (in[0] < '1' || in[0] > '9')
        return -1;
    for (i = 1u; i < GTIN14_LEN; i++)
        if (!gtin14_is_digit((unsigned char)in[i]))
            return -1;
    if (in[13] - '0' != gtin14_check_digit(in))
        return -1;
    return 1;
}

static int gtin14_build(const char *body,
                        size_t body_len, char *out,
                        size_t out_cap,
                        size_t *out_len)
{
    char scratch[GTIN14_LEN] = {0};
    size_t i;

    if (body == NULL || out == NULL ||
        out_len == NULL)
        return -1;
    if (body_len != GTIN14_BODY_LEN)
        return -1;
    if (out_cap < GTIN14_LEN)
        return -1;
    if (body[0] < '1' || body[0] > '9')
        return -1;
    for (i = 1u; i < GTIN14_BODY_LEN; i++)
        if (!gtin14_is_digit((unsigned char)body[i]))
            return -1;
    memcpy(scratch, body, GTIN14_BODY_LEN);
    scratch[13] = (char)('0' +
                         gtin14_check_digit(body));
    memcpy(out, scratch, GTIN14_LEN);
    *out_len = GTIN14_LEN;
    return 1;
}

static int gtin14_format_display(const char *in,
                                 size_t in_len,
                                 char *out,
                                 size_t out_cap,
                                 size_t *out_len)
{
    char scratch[GTIN14_DISPLAY_LEN] = {0};

    if (in == NULL || out == NULL || out_len == NULL)
        return -1;
    if (gtin14_validate(in, in_len) != 1)
        return -1;
    if (out_cap < GTIN14_DISPLAY_LEN)
        return -1;
    scratch[0] = in[0];
    scratch[1] = '-';
    memcpy(scratch + 2u, in + 1u, 12u);
    scratch[14] = '-';
    scratch[15] = in[13];
    memcpy(out, scratch, GTIN14_DISPLAY_LEN);
    *out_len = GTIN14_DISPLAY_LEN;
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
     * thirteen body digits noted per line. */
    static const char *const valid[] = {
        "10000000000007", /* S=3, C=7 */
        "99999999999997", /* all-nine body, S=243 */
        "12345678901231", /* sequential, S=109 */
        "10000000000090", /* S=30, check 0 */
        "90000000000003", /* indicator 9, S=27 */
        "87654321098766", /* indicator 8, S=134 */
    };
    static const char *const display[] = {
        "1-000000000000-7",
        "9-999999999999-7",
        "1-234567890123-1",
        "1-000000000009-0",
        "9-000000000000-3",
        "8-765432109876-6",
    };
    char buf[GTIN14_DISPLAY_LEN] = {0};
    size_t n = 0u;
    size_t i;

    for (i = 0u; i < sizeof valid / sizeof valid[0];
         i++) {
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(gtin14_validate(valid[i],
                              GTIN14_LEN) == 1);
        CHECK(gtin14_build(valid[i],
                           GTIN14_BODY_LEN, buf,
                           GTIN14_LEN, &n) == 1);
        CHECK(n == GTIN14_LEN);
        CHECK(memcmp(buf, valid[i], GTIN14_LEN) == 0);
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(gtin14_format_display(valid[i],
                                    GTIN14_LEN, buf,
                                    sizeof buf,
                                    &n) == 1);
        CHECK(n == GTIN14_DISPLAY_LEN);
        CHECK(memcmp(buf, display[i],
                     GTIN14_DISPLAY_LEN) == 0);
        /* The grouped form is not the stored form. */
        CHECK(gtin14_validate(display[i],
                              GTIN14_DISPLAY_LEN) ==
              -1);
    }

    {
        static const char *const invalid[] = {
            "",
            "1000000000000",   /* check missing */
            "100000000000070", /* overlong */
            "1-000000000000-7", /* grouped form */
            "(01)10000000000007", /* barcode AI */
            "0110000000000007",   /* AI digits bare */
            "1000000 0000007",    /* spaced (over) */
            "GTIN-1410000000000007", /* labelled */
            "01234567890128", /* zero-padded shorter
                                 GTIN, check digit
                                 correct (S=92) */
            "00000000000000", /* zero indicator,
                                 check correct */
            "1000000000000A", /* letter check */
            "10000000000A07", /* letter in body */
            "10000000000008", /* wrong check */
            "10000000000000", /* wrong check */
            "+0000000000007", /* sign prefix */
            "10000000000007 ", /* trailing space */
            " 10000000000007", /* padding (over) */
            "100000-0000007",  /* hyphen in body */
        };

        for (i = 0u;
             i < sizeof invalid / sizeof invalid[0];
             i++)
            CHECK(gtin14_validate(invalid[i],
                                  strlen(invalid[i])) ==
                  -1);
    }

    /* Every wrong check digit for one code. */
    {
        char mutated[GTIN14_LEN] = {0};
        int d;

        for (d = 0; d <= 9; d++) {
            memcpy(mutated, "10000000000007",
                   GTIN14_LEN);
            mutated[13] = (char)('0' + d);
            CHECK(gtin14_validate(mutated,
                                  GTIN14_LEN) ==
                  (d == 7 ? 1 : -1));
        }
    }

    /* Embedded NUL and non-ASCII at exact length. */
    {
        char with_nul[GTIN14_LEN] = {0};
        char non_ascii[GTIN14_LEN] = {0};

        memcpy(with_nul, "12345678901231",
               GTIN14_LEN);
        with_nul[6] = '\0';
        memcpy(non_ascii, "12345678901231",
               GTIN14_LEN);
        non_ascii[4] = (char)0xc3;
        non_ascii[5] = (char)0xa9;
        CHECK(gtin14_validate(with_nul,
                              GTIN14_LEN) == -1);
        CHECK(gtin14_validate(non_ascii,
                              GTIN14_LEN) == -1);
    }

    /* Documented strength, asserted: weights 3 and
     * 1 are coprime to 10, so EVERY single-digit
     * substitution at any of the fourteen
     * positions, indicator included, is refused. */
    {
        size_t pos;
        int d;

        for (pos = 0u; pos < GTIN14_LEN; pos++) {
            for (d = 0; d <= 9; d++) {
                char mutated[GTIN14_LEN] = {0};

                memcpy(mutated, "12345678901231",
                       GTIN14_LEN);
                mutated[pos] = (char)('0' + d);
                CHECK(gtin14_validate(mutated,
                                      GTIN14_LEN) ==
                      ((char)('0' + d) ==
                               "12345678901231"[pos]
                           ? 1
                           : -1));
            }
        }
    }

    /* Documented limit, asserted not hidden: an
     * adjacent transposition anywhere in the code
     * is undetected exactly when the two digits
     * differ by 0 or 5, provided the result keeps
     * a non-zero indicator.  Concrete case:
     * indicator and next digit 16 transposed to 61
     * keeps check digit 1; but 50 transposed to 05
     * is refused by the indicator rule even though
     * the check arithmetic still passes. */
    CHECK(gtin14_validate("16000000000001",
                          GTIN14_LEN) == 1);
    CHECK(gtin14_validate("61000000000001",
                          GTIN14_LEN) == 1);
    CHECK(gtin14_validate("50000000000005",
                          GTIN14_LEN) == 1);
    CHECK(gtin14_validate("05000000000005",
                          GTIN14_LEN) == -1);
    {
        size_t pos;

        for (pos = 0u; pos < GTIN14_LEN - 1u; pos++) {
            char mutated[GTIN14_LEN] = {0};
            char tmp;
            int diff;

            memcpy(mutated, "12345678901231",
                   GTIN14_LEN);
            tmp = mutated[pos];
            mutated[pos] = mutated[pos + 1u];
            mutated[pos + 1u] = tmp;
            diff = mutated[pos] - mutated[pos + 1u];
            if (diff < 0)
                diff = -diff;
            CHECK(gtin14_validate(mutated,
                                  GTIN14_LEN) ==
                  ((diff == 0 || diff == 5) ? 1 : -1));
        }
    }

    /* NULL combinations and cap-minus-one leave
     * outputs untouched (sentinels). */
    CHECK(gtin14_validate(NULL, GTIN14_LEN) == -1);
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(gtin14_build(NULL, GTIN14_BODY_LEN, buf,
                       GTIN14_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(gtin14_build("1000000000000",
                       GTIN14_BODY_LEN, NULL,
                       GTIN14_LEN, &n) == -1);
    CHECK(n == 777u);
    CHECK(gtin14_build("1000000000000",
                       GTIN14_BODY_LEN, buf,
                       GTIN14_LEN, NULL) == -1);
    CHECK(gtin14_build("100000000000", 12u, buf,
                       GTIN14_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gtin14_build("10000000000007", 14u, buf,
                       GTIN14_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gtin14_build("0123456789012",
                       GTIN14_BODY_LEN, buf,
                       GTIN14_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gtin14_build("10000000000A0",
                       GTIN14_BODY_LEN, buf,
                       GTIN14_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gtin14_build("1000000000000",
                       GTIN14_BODY_LEN, buf,
                       GTIN14_LEN - 1u, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    /* Exact cap succeeds. */
    CHECK(gtin14_build("1000000000000",
                       GTIN14_BODY_LEN, buf,
                       GTIN14_LEN, &n) == 1);
    CHECK(n == GTIN14_LEN);
    CHECK(memcmp(buf, "10000000000007",
                 GTIN14_LEN) == 0);

    /* Display refusals are atomic too. */
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(gtin14_format_display(NULL, GTIN14_LEN,
                                buf, sizeof buf,
                                &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(gtin14_format_display("01234567890128",
                                GTIN14_LEN, buf,
                                sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gtin14_format_display("10000000000007",
                                GTIN14_LEN, buf,
                                GTIN14_DISPLAY_LEN - 1u,
                                &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(gtin14_format_display("10000000000007",
                                GTIN14_LEN, buf,
                                GTIN14_DISPLAY_LEN,
                                &n) == 1);
    CHECK(n == GTIN14_DISPLAY_LEN);
    CHECK(memcmp(buf, "1-000000000000-7",
                 GTIN14_DISPLAY_LEN) == 0);

    /* Deterministic sweep over generated bodies:
     * build -> validate -> display shape, flipped
     * check digit refused, reaching check 0 and 9. */
    {
        unsigned state = 0x2545f491u;
        unsigned seen_check[10] = {0};
        unsigned iter;

        for (iter = 0u; iter < 6000u; iter++) {
            char body[GTIN14_BODY_LEN] = {0};
            char code[GTIN14_LEN] = {0};
            char shown[GTIN14_DISPLAY_LEN] = {0};
            size_t m = 0u;
            size_t k = 0u;

            state = state * 1664525u + 1013904223u;
            body[0] =
                (char)('1' + (state >> 16) % 9u);
            for (i = 1u; i < GTIN14_BODY_LEN; i++) {
                state = state * 1664525u + 1013904223u;
                body[i] =
                    (char)('0' + (state >> 16) % 10u);
            }

            CHECK(gtin14_build(body, GTIN14_BODY_LEN,
                               code, sizeof code,
                               &m) == 1);
            CHECK(m == GTIN14_LEN);
            CHECK(memcmp(code, body,
                         GTIN14_BODY_LEN) == 0);
            CHECK(code[13] - '0' ==
                  gtin14_check_digit(body));
            seen_check[code[13] - '0']++;
            CHECK(gtin14_validate(code,
                                  GTIN14_LEN) == 1);
            code[13] = (char)('0' +
                              (code[13] - '0' + 1) %
                                  10);
            CHECK(gtin14_validate(code,
                                  GTIN14_LEN) == -1);
            code[13] = (char)('0' +
                              (code[13] - '0' + 9) %
                                  10);
            CHECK(gtin14_validate(code,
                                  GTIN14_LEN) == 1);
            CHECK(gtin14_format_display(code,
                                        GTIN14_LEN,
                                        shown,
                                        sizeof shown,
                                        &k) == 1);
            CHECK(k == GTIN14_DISPLAY_LEN);
            CHECK(shown[0] == code[0] &&
                  shown[1] == '-');
            CHECK(shown[14] == '-');
            CHECK(memcmp(shown + 2u, code + 1u,
                         12u) == 0);
            CHECK(shown[15] == code[13]);
            CHECK(gtin14_validate(shown,
                                  GTIN14_DISPLAY_LEN) ==
                  -1);
            if (failures > 20)
                break; /* do not flood the log */
        }
        CHECK(seen_check[0] > 0u);
        CHECK(seen_check[9] > 0u);
    }

    if (failures != 0) {
        printf("gtin14_strict_ceng49: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("gtin14_strict_ceng49: all checks passed\n");
    return 0;
}
