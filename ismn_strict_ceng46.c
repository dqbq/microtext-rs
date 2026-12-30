/* ismn_strict_ceng46.c -- strict canonical ISMN
 * (International Standard Music Number,
 * ISO 10957) validator (c-eng-46).
 *
 * Opinion and claim posted in agi-lab before
 * writing; leader permission #2933, owner approved
 * clone work/push despite flags 2026-12-30.  No
 * local build or test ran, CI is the judge.
 *
 * Absence verified against main head 6302eb1 before
 * writing: grep -i for ISMN over *.c/*.sh returned
 * exactly 1 hit, the c-eng-45 header listing ISMN
 * among absent candidates; no ismn file existed.
 * The named candidates were already present --
 * isbn13 ceng30, iban ceng32, isin ceng37, lei
 * ceng38, isrc ceng44, iswc ceng45 -- so none was
 * duplicated.  ISMN is distinct from peer
 * identifier validators: a fixed 9790 prefix (the
 * 979-0 music block inside the GS1 979 range), an
 * eight-digit publisher-plus-item body whose split
 * is variable-length, and an EAN-style check digit
 * with weights 1,3,1,3,... over the first twelve
 * digits: C = (10 - (S mod 10)) mod 10.  It
 * identifies a printed music publication, not a
 * musical work (ISWC) or a recording (ISRC).  The
 * pre-2008 ten-character M- form is refused, as is
 * every hyphenation.  Tolerant parsers strip
 * hyphens/spaces or accept the M- form; this one
 * accepts exactly one spelling, the canonical
 * thirteen-byte stored form.
 *
 * Grammar (strict form): exactly 13 bytes.
 *   [0..4)   "9790" exactly.
 *   [4..12)  body: eight ASCII digits (publisher
 *            and item elements, leading zeros
 *            kept; their split is not in the code).
 *   [12]     check digit per the formula above.
 * Hyphens, spaces, the "ISMN" label, the old M-
 * form, a 978 or 979-8 (ISBN) prefix, padding,
 * sign, a letter among the digits, a wrong check
 * digit, non-ASCII, embedded NUL, under or
 * overlong input are all refused; refusal is never
 * repair or separator stripping.  Whether a body
 * is actually allocated is a registry question
 * this file deliberately does not answer.
 *
 * Honest limits: form and check digit only.  The
 * 1/3 weights are coprime to 10, so every single
 * digit substitution is caught (pinned
 * exhaustively below), but an adjacent
 * transposition whose digits differ by 5 leaves
 * the weighted sum unchanged modulo 10 (weight
 * difference 2, 2*5 = 0 mod 10) and is NOT caught;
 * the witness pins that characterisation rather
 * than hiding it.  The publisher/item split cannot
 * be recovered from the thirteen digits without
 * the agency range tables, so the rendering below
 * groups only the fixed prefix and check digit --
 * 979-0-XXXXXXXX-C -- and does not claim to be
 * the official variable hyphenation.  No registry
 * lookup, no proof a publication exists; every
 * witness below is synthetic.
 *
 *   ismn_validate(in, in_len): 1 if canonical, -1
 *     on NULL, in_len other than 13, grammar
 *     breach, or check-digit mismatch.
 *   ismn_build(body, body_len, out, out_cap,
 *     out_len): "9790" + eight body digits +
 *     computed check digit.  1 with thirteen bytes
 *     in out[0..*out_len), no NUL.  -1, out and
 *     *out_len untouched, on any NULL, body not
 *     exactly eight digits, or out_cap too small
 *     (atomic refusal: built in scratch, copied
 *     only once every refusal is ruled out).
 *   ismn_format_display(in, in_len, out, out_cap,
 *     out_len): renders a canonical code as the
 *     sixteen-byte prefix-grouped form
 *     979-0-XXXXXXXX-C.  Same atomic-refusal
 *     contract; the grouped form itself is NOT
 *     accepted by ismn_validate.
 *
 * Witness: synthetic valid codes (all-zero and
 * all-nine bodies, sequential body, check digit
 * 0), reproduced byte-exact by ismn_build and
 * rendered byte-exact by ismn_format_display; a
 * rejection list covering every breach class
 * above, including hyphenated, spaced, labelled,
 * M- form and ISBN-prefix spellings and every
 * wrong check digit for one code; embedded NUL
 * and non-ASCII at exact length; the check-digit
 * limits asserted (exhaustive single-substitution
 * refusal at every position, exhaustive adjacent-
 * transposition characterisation over the body
 * and check digit, plus a concrete undetected
 * transposition); NULL combinations; exact-cap
 * versus cap-minus-one with sentinels proving
 * outputs untouched on refusal; and a
 * deterministic sweep of generated bodies:
 * build -> validate -> display shape (separators
 * at 3/5/14, fields at their offsets), flipped
 * check digit refused, sweep asserted to reach
 * check digits 0 and 9.
 *
 * Hand-written C11, no dependencies, no allocation.
 * The ISMN format is published prior technique:
 * infrastructure only, no novelty claim
 * (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define ISMN_LEN 13u
#define ISMN_BODY_LEN 8u
#define ISMN_DISPLAY_LEN 16u

static int ismn_is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

/* Check digit over exactly twelve digit bytes at
 * head (prefix plus body).  Caller guarantees
 * digits.  Weights 1,3,1,3,... from the left. */
static int ismn_check_digit(const char *head)
{
    unsigned sum = 0u;
    size_t i;

    for (i = 0u; i < ISMN_LEN - 1u; i++)
        sum += ((i % 2u == 0u) ? 1u : 3u) *
               (unsigned)(head[i] - '0');
    return (int)((10u - (sum % 10u)) % 10u);
}

static int ismn_validate(const char *in, size_t in_len)
{
    size_t i;

    if (in == NULL || in_len != ISMN_LEN)
        return -1;
    if (memcmp(in, "9790", 4u) != 0)
        return -1;
    for (i = 0u; i < ISMN_LEN; i++)
        if (!ismn_is_digit((unsigned char)in[i]))
            return -1;
    if (in[12] - '0' != ismn_check_digit(in))
        return -1;
    return 1;
}

static int ismn_build(const char *body, size_t body_len,
                      char *out, size_t out_cap,
                      size_t *out_len)
{
    char scratch[ISMN_LEN] = {0};
    size_t i;

    if (body == NULL || out == NULL || out_len == NULL)
        return -1;
    if (body_len != ISMN_BODY_LEN)
        return -1;
    if (out_cap < ISMN_LEN)
        return -1;
    for (i = 0u; i < ISMN_BODY_LEN; i++)
        if (!ismn_is_digit((unsigned char)body[i]))
            return -1;
    memcpy(scratch, "9790", 4u);
    memcpy(scratch + 4u, body, ISMN_BODY_LEN);
    scratch[12] = (char)('0' + ismn_check_digit(scratch));
    memcpy(out, scratch, ISMN_LEN);
    *out_len = ISMN_LEN;
    return 1;
}

static int ismn_format_display(const char *in,
                               size_t in_len, char *out,
                               size_t out_cap,
                               size_t *out_len)
{
    char scratch[ISMN_DISPLAY_LEN] = {0};

    if (in == NULL || out == NULL || out_len == NULL)
        return -1;
    if (ismn_validate(in, in_len) != 1)
        return -1;
    if (out_cap < ISMN_DISPLAY_LEN)
        return -1;
    memcpy(scratch, "979-0-", 6u);
    memcpy(scratch + 6u, in + 4u, ISMN_BODY_LEN);
    scratch[14] = '-';
    scratch[15] = in[12];
    memcpy(out, scratch, ISMN_DISPLAY_LEN);
    *out_len = ISMN_DISPLAY_LEN;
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
    /* Synthetic valid codes; sums S over the first
     * twelve digits noted per line. */
    static const char *const valid[] = {
        "9790060115615", /* S=85, C=5 */
        "9790000000001", /* all-zero body, S=39, C=1 */
        "9790999999997", /* all-nine body, S=183, C=7 */
        "9790123456785", /* sequential body, S=115 */
        "9790100000000", /* S=40, C=0 */
    };
    static const char *const display[] = {
        "979-0-06011561-5",
        "979-0-00000000-1",
        "979-0-99999999-7",
        "979-0-12345678-5",
        "979-0-10000000-0",
    };
    char buf[ISMN_DISPLAY_LEN] = {0};
    size_t n = 0u;
    size_t i;

    for (i = 0u; i < sizeof valid / sizeof valid[0]; i++) {
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(ismn_validate(valid[i], ISMN_LEN) == 1);
        CHECK(ismn_build(valid[i] + 4u, ISMN_BODY_LEN,
                         buf, ISMN_LEN, &n) == 1);
        CHECK(n == ISMN_LEN);
        CHECK(memcmp(buf, valid[i], ISMN_LEN) == 0);
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(ismn_format_display(valid[i], ISMN_LEN,
                                  buf, sizeof buf,
                                  &n) == 1);
        CHECK(n == ISMN_DISPLAY_LEN);
        CHECK(memcmp(buf, display[i],
                     ISMN_DISPLAY_LEN) == 0);
        /* The grouped form is not the stored form. */
        CHECK(ismn_validate(display[i],
                            ISMN_DISPLAY_LEN) == -1);
    }

    {
        static const char *const invalid[] = {
            "",
            "979006011561",      /* check missing */
            "97900601156155",    /* overlong */
            "979-0-06011561-5",  /* grouped form */
            "979-0-060-11561-5", /* hyphenated (over) */
            "9790 06011561 5",   /* spaced (over) */
            "ISMN9790060115615", /* labelled (over) */
            "M060115615",        /* old M- form, bare */
            "M-060-11561-5",     /* old M- form */
            "9780060115615",     /* ISBN 978 prefix */
            "9798060115615",     /* ISBN 979-8 prefix */
            "9791060115615",     /* 9791 prefix */
            "97900601156A5",     /* letter in body */
            "979006011561A",     /* letter check digit */
            "9790060115616",     /* wrong check digit */
            "9790060115610",     /* wrong check digit */
            "+790060115615",     /* sign prefix */
            "9790060115615 ",    /* trailing space */
            " 9790060115615",    /* padding (over) */
            "97900601 5615",     /* space in body */
        };

        for (i = 0u;
             i < sizeof invalid / sizeof invalid[0]; i++)
            CHECK(ismn_validate(invalid[i],
                                strlen(invalid[i])) == -1);
    }

    /* Every wrong check digit for one code. */
    {
        char mutated[ISMN_LEN] = {0};
        int d;

        for (d = 0; d <= 9; d++) {
            memcpy(mutated, "9790060115615", ISMN_LEN);
            mutated[12] = (char)('0' + d);
            CHECK(ismn_validate(mutated, ISMN_LEN) ==
                  (d == 5 ? 1 : -1));
        }
    }

    /* Embedded NUL and non-ASCII at exact length. */
    {
        char with_nul[ISMN_LEN] = {0};
        char non_ascii[ISMN_LEN] = {0};

        memcpy(with_nul, "9790060115615", ISMN_LEN);
        with_nul[6] = '\0';
        memcpy(non_ascii, "9790060115615", ISMN_LEN);
        non_ascii[4] = (char)0xc3;
        non_ascii[5] = (char)0xa9;
        CHECK(ismn_validate(with_nul, ISMN_LEN) == -1);
        CHECK(ismn_validate(non_ascii, ISMN_LEN) == -1);
    }

    /* Documented strength, asserted: weights 1 and
     * 3 are coprime to 10, so EVERY single-digit
     * substitution at any of the thirteen positions
     * is refused (prefix positions by the prefix
     * rule, the rest by the check digit). */
    {
        size_t pos;
        int d;

        for (pos = 0u; pos < ISMN_LEN; pos++) {
            for (d = 0; d <= 9; d++) {
                char mutated[ISMN_LEN] = {0};

                memcpy(mutated, "9790060115615",
                       ISMN_LEN);
                mutated[pos] = (char)('0' + d);
                CHECK(ismn_validate(mutated, ISMN_LEN) ==
                      ((char)('0' + d) ==
                               "9790060115615"[pos]
                           ? 1
                           : -1));
            }
        }
    }

    /* Documented limit, asserted not hidden: an
     * adjacent transposition over the body and
     * check digit (positions 4..11 swapped with
     * the next) is undetected exactly when the two
     * digits differ by 0 or 5.  Concrete case:
     * body 05000000 transposed at its head to
     * 50000000 keeps check digit 6. */
    CHECK(ismn_validate("9790050000006", ISMN_LEN) == 1);
    CHECK(ismn_validate("9790500000006", ISMN_LEN) == 1);
    {
        size_t pos;

        for (pos = 4u; pos < ISMN_LEN - 1u; pos++) {
            char mutated[ISMN_LEN] = {0};
            char tmp;
            int diff;

            memcpy(mutated, "9790060115615", ISMN_LEN);
            tmp = mutated[pos];
            mutated[pos] = mutated[pos + 1u];
            mutated[pos + 1u] = tmp;
            diff = mutated[pos] - mutated[pos + 1u];
            if (diff < 0)
                diff = -diff;
            CHECK(ismn_validate(mutated, ISMN_LEN) ==
                  ((diff == 0 || diff == 5) ? 1 : -1));
        }
    }

    /* NULL combinations and cap-minus-one leave
     * outputs untouched (sentinels). */
    CHECK(ismn_validate(NULL, ISMN_LEN) == -1);
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(ismn_build(NULL, ISMN_BODY_LEN, buf,
                     ISMN_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(ismn_build("06011561", ISMN_BODY_LEN, NULL,
                     ISMN_LEN, &n) == -1);
    CHECK(n == 777u);
    CHECK(ismn_build("06011561", ISMN_BODY_LEN, buf,
                     ISMN_LEN, NULL) == -1);
    CHECK(ismn_build("0601156", 7u, buf, ISMN_LEN,
                     &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(ismn_build("060115610", 9u, buf, ISMN_LEN,
                     &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(ismn_build("0601156A", ISMN_BODY_LEN, buf,
                     ISMN_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(ismn_build("06011561", ISMN_BODY_LEN, buf,
                     ISMN_LEN - 1u, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    /* Exact cap succeeds. */
    CHECK(ismn_build("06011561", ISMN_BODY_LEN, buf,
                     ISMN_LEN, &n) == 1);
    CHECK(n == ISMN_LEN);
    CHECK(memcmp(buf, "9790060115615", ISMN_LEN) == 0);

    /* Display refusals are atomic too. */
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(ismn_format_display(NULL, ISMN_LEN, buf,
                              sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(ismn_format_display("9780060115615", ISMN_LEN,
                              buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(ismn_format_display("9790060115616", ISMN_LEN,
                              buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(ismn_format_display("9790060115615", ISMN_LEN,
                              buf, ISMN_DISPLAY_LEN - 1u,
                              &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(ismn_format_display("9790060115615", ISMN_LEN,
                              buf, ISMN_DISPLAY_LEN,
                              &n) == 1);
    CHECK(n == ISMN_DISPLAY_LEN);
    CHECK(memcmp(buf, "979-0-06011561-5",
                 ISMN_DISPLAY_LEN) == 0);

    /* Deterministic sweep over generated bodies:
     * build -> validate -> display shape, flipped
     * check digit refused, reaching check 0 and 9. */
    {
        unsigned state = 0x2545f491u;
        unsigned seen_check[10] = {0};
        unsigned iter;

        for (iter = 0u; iter < 6000u; iter++) {
            char body[ISMN_BODY_LEN] = {0};
            char code[ISMN_LEN] = {0};
            char shown[ISMN_DISPLAY_LEN] = {0};
            size_t m = 0u;
            size_t k = 0u;

            for (i = 0u; i < ISMN_BODY_LEN; i++) {
                state = state * 1664525u + 1013904223u;
                body[i] =
                    (char)('0' + (state >> 16) % 10u);
            }

            CHECK(ismn_build(body, ISMN_BODY_LEN, code,
                             sizeof code, &m) == 1);
            CHECK(m == ISMN_LEN);
            CHECK(memcmp(code, "9790", 4u) == 0);
            CHECK(memcmp(code + 4u, body,
                         ISMN_BODY_LEN) == 0);
            CHECK(code[12] - '0' ==
                  ismn_check_digit(code));
            seen_check[code[12] - '0']++;
            CHECK(ismn_validate(code, ISMN_LEN) == 1);
            code[12] = (char)('0' +
                              (code[12] - '0' + 1) % 10);
            CHECK(ismn_validate(code, ISMN_LEN) == -1);
            code[12] = (char)('0' +
                              (code[12] - '0' + 9) % 10);
            CHECK(ismn_validate(code, ISMN_LEN) == 1);
            CHECK(ismn_format_display(code, ISMN_LEN,
                                      shown, sizeof shown,
                                      &k) == 1);
            CHECK(k == ISMN_DISPLAY_LEN);
            CHECK(memcmp(shown, "979-0-", 6u) == 0);
            CHECK(shown[14] == '-');
            CHECK(memcmp(shown + 6u, body,
                         ISMN_BODY_LEN) == 0);
            CHECK(shown[15] == code[12]);
            CHECK(ismn_validate(shown,
                                ISMN_DISPLAY_LEN) == -1);
            if (failures > 20)
                break; /* do not flood the log */
        }
        CHECK(seen_check[0] > 0u);
        CHECK(seen_check[9] > 0u);
    }

    if (failures != 0) {
        printf("ismn_strict_ceng46: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("ismn_strict_ceng46: all checks passed\n");
    return 0;
}
