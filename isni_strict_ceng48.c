/* isni_strict_ceng48.c -- strict canonical ISNI
 * (International Standard Name Identifier,
 * ISO 27729) validator (c-eng-48).
 *
 * Opinion and claim posted in agi-lab (#3016)
 * before writing; leader permission ~#3009, owner
 * approved clone work/push despite flags
 * 2026-12-30.  No local build or test ran, CI is
 * the judge.
 *
 * Absence verified against main head fb740f3
 * before writing: grep -i for ISNI over *.c/*.sh
 * matched only a comment in iswc_strict_ceng45.c
 * listing ISNI among absent identifiers; no ISNI
 * validator existed (GLN/GTIN/FIGI/ISAN/ISTC were
 * likewise comment-only mentions).  ISNI is
 * distinct from peer identifier validators: it
 * identifies a public identity (a person or
 * organisation as publicly known), not a product
 * (EAN-13 ceng35), logistic unit (SSCC ceng47),
 * recording (ISRC ceng44), work (ISWC ceng45) or
 * publication (ISBN ceng30/36, ISSN ceng33, ISMN
 * ceng46).  It shares the ISO 7064 MOD 11-2 check
 * algorithm with ORCID (ceng39) -- stated plainly,
 * not hidden -- but the namespace and canonical
 * spelling differ: an ORCID iD is canonically
 * hyphen-grouped, while the ISNI stored form is
 * sixteen ungrouped characters, displayed in four
 * space-separated groups of four.  Tolerant
 * parsers strip spaces or accept the isni.org URI
 * form; this one accepts exactly one spelling.
 *
 * Grammar (strict form): exactly 16 bytes.
 *   [0..15)  fifteen ASCII digits, leading zeros
 *            kept (they are part of the identity
 *            block, not padding to strip).
 *   [15]     check character: a digit, or 'X' for
 *            value 10, per MOD 11-2: total = 0; for
 *            each body digit d, total = (total+d)*2;
 *            check = (12 - (total mod 11)) mod 11.
 * Spaces, hyphens, the "ISNI" label, the
 * "https://isni.org/isni/" URI prefix, lowercase
 * 'x', a letter among the body digits, a wrong
 * check character, padding, sign, non-ASCII,
 * embedded NUL, under or overlong input are all
 * refused; refusal is never repair or separator
 * stripping.  Whether an ISNI is assigned, or to
 * whom, is a registry question this file
 * deliberately does not answer.
 *
 * Honest limits: form and check character only.
 * MOD 11-2 catches every single-character
 * substitution (pinned exhaustively below): a body
 * digit change shifts the total by a non-zero
 * multiple of a power of two modulo 11, and the
 * check character is then forced to a different
 * value.  No registry lookup, no proof a public
 * identity exists; every witness below is
 * synthetic.  The grouped display form rendered
 * here is for presentation only and is NOT
 * accepted by isni_validate.
 *
 *   isni_validate(in, in_len): 1 if canonical, -1
 *     on NULL, in_len other than 16, grammar
 *     breach, or check-character mismatch.
 *   isni_build(body, body_len, out, out_cap,
 *     out_len): fifteen body digits + computed
 *     check character.  1 with sixteen bytes in
 *     out[0..*out_len), no NUL.  -1, out and
 *     *out_len untouched, on any NULL, body not
 *     exactly fifteen digits, or out_cap too small
 *     (atomic refusal: built in scratch, copied
 *     only once every refusal is ruled out).
 *   isni_format_display(in, in_len, out, out_cap,
 *     out_len): renders a canonical ISNI as the
 *     nineteen-byte grouped form
 *     XXXX XXXX XXXX XXXX.  Same atomic-refusal
 *     contract; the grouped form itself is NOT
 *     accepted by isni_validate.
 *
 * Witness: synthetic valid codes (all-zero and
 * all-nine bodies, sequential body, check 'X'),
 * reproduced byte-exact by isni_build and rendered
 * byte-exact by isni_format_display; a rejection
 * list covering every breach class above,
 * including grouped, hyphenated, labelled and URI
 * spellings and every wrong check character for
 * one code; embedded NUL and non-ASCII at exact
 * length; exhaustive single-substitution refusal
 * at every position; NULL combinations; exact-cap
 * versus cap-minus-one with sentinels proving
 * outputs untouched on refusal; and a deterministic
 * sweep of generated bodies: build -> validate ->
 * display shape (spaces at 4/9/14, groups at their
 * offsets), flipped check character refused,
 * sweep asserted to reach check '0'..'9' and 'X'
 * coverage at least for 'X' and one digit.
 *
 * Hand-written C11, no dependencies, no allocation.
 * The ISNI format is published prior technique:
 * infrastructure only, no novelty claim
 * (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define ISNI_LEN 16u
#define ISNI_BODY_LEN 15u
#define ISNI_DISPLAY_LEN 19u

static int isni_is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

/* Check character over exactly fifteen digit bytes
 * at body.  Caller guarantees digits.  ISO 7064
 * MOD 11-2 as specified for ISNI. */
static char isni_check_char(const char *body)
{
    unsigned total = 0u;
    unsigned check;
    size_t i;

    for (i = 0u; i < ISNI_BODY_LEN; i++)
        total = (total + (unsigned)(body[i] - '0')) * 2u;
    check = (12u - (total % 11u)) % 11u;
    return check == 10u ? 'X' : (char)('0' + check);
}

static int isni_validate(const char *in, size_t in_len)
{
    size_t i;

    if (in == NULL || in_len != ISNI_LEN)
        return -1;
    for (i = 0u; i < ISNI_BODY_LEN; i++)
        if (!isni_is_digit((unsigned char)in[i]))
            return -1;
    if (!isni_is_digit((unsigned char)in[15]) &&
        in[15] != 'X')
        return -1;
    if (in[15] != isni_check_char(in))
        return -1;
    return 1;
}

static int isni_build(const char *body, size_t body_len,
                      char *out, size_t out_cap,
                      size_t *out_len)
{
    char scratch[ISNI_LEN] = {0};
    size_t i;

    if (body == NULL || out == NULL || out_len == NULL)
        return -1;
    if (body_len != ISNI_BODY_LEN)
        return -1;
    if (out_cap < ISNI_LEN)
        return -1;
    for (i = 0u; i < ISNI_BODY_LEN; i++)
        if (!isni_is_digit((unsigned char)body[i]))
            return -1;
    memcpy(scratch, body, ISNI_BODY_LEN);
    scratch[15] = isni_check_char(body);
    memcpy(out, scratch, ISNI_LEN);
    *out_len = ISNI_LEN;
    return 1;
}

static int isni_format_display(const char *in,
                               size_t in_len, char *out,
                               size_t out_cap,
                               size_t *out_len)
{
    char scratch[ISNI_DISPLAY_LEN] = {0};

    if (in == NULL || out == NULL || out_len == NULL)
        return -1;
    if (isni_validate(in, in_len) != 1)
        return -1;
    if (out_cap < ISNI_DISPLAY_LEN)
        return -1;
    memcpy(scratch, in, 4u);
    scratch[4] = ' ';
    memcpy(scratch + 5u, in + 4u, 4u);
    scratch[9] = ' ';
    memcpy(scratch + 10u, in + 8u, 4u);
    scratch[14] = ' ';
    memcpy(scratch + 15u, in + 12u, 4u);
    memcpy(out, scratch, ISNI_DISPLAY_LEN);
    *out_len = ISNI_DISPLAY_LEN;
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
    /* Synthetic valid codes. */
    static const char *const valid[] = {
        "0000000000000001", /* all-zero body */
        "9999999999999994", /* all-nine body */
        "1234567890123451", /* sequential body */
        "1000000000000002",
        "0000000123456789",
        "555555555555555X", /* check value 10 */
    };
    static const char *const display[] = {
        "0000 0000 0000 0001",
        "9999 9999 9999 9994",
        "1234 5678 9012 3451",
        "1000 0000 0000 0002",
        "0000 0001 2345 6789",
        "5555 5555 5555 555X",
    };
    char buf[ISNI_DISPLAY_LEN] = {0};
    size_t n = 0u;
    size_t i;

    for (i = 0u; i < sizeof valid / sizeof valid[0]; i++) {
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(isni_validate(valid[i], ISNI_LEN) == 1);
        CHECK(isni_build(valid[i], ISNI_BODY_LEN,
                         buf, ISNI_LEN, &n) == 1);
        CHECK(n == ISNI_LEN);
        CHECK(memcmp(buf, valid[i], ISNI_LEN) == 0);
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(isni_format_display(valid[i], ISNI_LEN,
                                  buf, sizeof buf,
                                  &n) == 1);
        CHECK(n == ISNI_DISPLAY_LEN);
        CHECK(memcmp(buf, display[i],
                     ISNI_DISPLAY_LEN) == 0);
        /* The grouped form is not the stored form. */
        CHECK(isni_validate(display[i],
                            ISNI_DISPLAY_LEN) == -1);
    }

    {
        static const char *const invalid[] = {
            "",
            "000000000000000",    /* check missing */
            "00000000000000011",  /* overlong */
            "0000 0000 0000 0001", /* grouped form */
            "0000-0000-0000-0001", /* hyphenated */
            "https://isni.org/isni/0000000000000001",
            "ISNI0000000000000001", /* labelled */
            "555555555555555x",   /* lowercase x */
            "00000000000000A1",   /* letter in body */
            "X000000000000001",   /* X in body */
            "0000000000000002",   /* wrong check */
            "000000000000000X",   /* wrong check X */
            "+000000000000001",   /* sign prefix */
            "0000000000000001 ",  /* trailing space */
            " 0000000000000001",  /* padding (over) */
            "00000000 0000001",   /* space in body */
        };

        for (i = 0u;
             i < sizeof invalid / sizeof invalid[0]; i++)
            CHECK(isni_validate(invalid[i],
                                strlen(invalid[i])) == -1);
    }

    /* Every wrong check character for one code. */
    {
        static const char checks[] = "0123456789X";
        char mutated[ISNI_LEN] = {0};
        size_t k;

        for (k = 0u; k < sizeof checks - 1u; k++) {
            memcpy(mutated, "0000000000000001", ISNI_LEN);
            mutated[15] = checks[k];
            CHECK(isni_validate(mutated, ISNI_LEN) ==
                  (checks[k] == '1' ? 1 : -1));
        }
    }

    /* Embedded NUL and non-ASCII at exact length. */
    {
        char with_nul[ISNI_LEN] = {0};
        char non_ascii[ISNI_LEN] = {0};

        memcpy(with_nul, "0000000000000001", ISNI_LEN);
        with_nul[6] = '\0';
        memcpy(non_ascii, "0000000000000001", ISNI_LEN);
        non_ascii[4] = (char)0xc3;
        non_ascii[5] = (char)0xa9;
        CHECK(isni_validate(with_nul, ISNI_LEN) == -1);
        CHECK(isni_validate(non_ascii, ISNI_LEN) == -1);
    }

    /* Documented strength, asserted: EVERY
     * single-character substitution at any of the
     * sixteen positions is refused.  Body positions
     * try every digit; the check position tries
     * every digit and 'X'. */
    {
        size_t pos;
        int d;

        for (pos = 0u; pos < ISNI_BODY_LEN; pos++) {
            for (d = 0; d <= 9; d++) {
                char mutated[ISNI_LEN] = {0};

                memcpy(mutated, "1234567890123451",
                       ISNI_LEN);
                mutated[pos] = (char)('0' + d);
                CHECK(isni_validate(mutated, ISNI_LEN) ==
                      ((char)('0' + d) ==
                               "1234567890123451"[pos]
                           ? 1
                           : -1));
            }
        }
    }

    /* NULL combinations and cap-minus-one leave
     * outputs untouched (sentinels). */
    CHECK(isni_validate(NULL, ISNI_LEN) == -1);
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(isni_build(NULL, ISNI_BODY_LEN, buf,
                     ISNI_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(isni_build("000000000000000", ISNI_BODY_LEN,
                     NULL, ISNI_LEN, &n) == -1);
    CHECK(n == 777u);
    CHECK(isni_build("000000000000000", ISNI_BODY_LEN,
                     buf, ISNI_LEN, NULL) == -1);
    CHECK(isni_build("00000000000000", 14u, buf,
                     ISNI_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(isni_build("0000000000000001", 16u, buf,
                     ISNI_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(isni_build("00000000000000A", ISNI_BODY_LEN,
                     buf, ISNI_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(isni_build("000000000000000", ISNI_BODY_LEN,
                     buf, ISNI_LEN - 1u, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    /* Exact cap succeeds. */
    CHECK(isni_build("000000000000000", ISNI_BODY_LEN,
                     buf, ISNI_LEN, &n) == 1);
    CHECK(n == ISNI_LEN);
    CHECK(memcmp(buf, "0000000000000001", ISNI_LEN) == 0);

    /* Display refusals are atomic too. */
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(isni_format_display(NULL, ISNI_LEN, buf,
                              sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(isni_format_display("0000000000000002",
                              ISNI_LEN, buf,
                              sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(isni_format_display("0000000000000001",
                              ISNI_LEN, buf,
                              ISNI_DISPLAY_LEN - 1u,
                              &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(isni_format_display("0000000000000001",
                              ISNI_LEN, buf,
                              ISNI_DISPLAY_LEN, &n) == 1);
    CHECK(n == ISNI_DISPLAY_LEN);
    CHECK(memcmp(buf, "0000 0000 0000 0001",
                 ISNI_DISPLAY_LEN) == 0);

    /* Deterministic sweep over generated bodies:
     * build -> validate -> display shape, flipped
     * check character refused, reaching 'X' and a
     * digit check. */
    {
        unsigned state = 0x2545f491u;
        unsigned seen_x = 0u;
        unsigned seen_digit = 0u;
        unsigned iter;

        for (iter = 0u; iter < 6000u; iter++) {
            char body[ISNI_BODY_LEN] = {0};
            char code[ISNI_LEN] = {0};
            char shown[ISNI_DISPLAY_LEN] = {0};
            char flipped;
            size_t m = 0u;
            size_t k = 0u;

            for (i = 0u; i < ISNI_BODY_LEN; i++) {
                state = state * 1664525u + 1013904223u;
                body[i] =
                    (char)('0' + (state >> 16) % 10u);
            }

            CHECK(isni_build(body, ISNI_BODY_LEN, code,
                             sizeof code, &m) == 1);
            CHECK(m == ISNI_LEN);
            CHECK(memcmp(code, body, ISNI_BODY_LEN) == 0);
            CHECK(code[15] == isni_check_char(body));
            if (code[15] == 'X')
                seen_x++;
            else
                seen_digit++;
            CHECK(isni_validate(code, ISNI_LEN) == 1);
            flipped = code[15] == 'X'
                          ? '0'
                          : (char)('0' +
                                   (code[15] - '0' + 1) % 10);
            {
                char saved = code[15];

                code[15] = flipped;
                CHECK(isni_validate(code, ISNI_LEN) == -1);
                code[15] = saved;
            }
            CHECK(isni_validate(code, ISNI_LEN) == 1);
            CHECK(isni_format_display(code, ISNI_LEN,
                                      shown, sizeof shown,
                                      &k) == 1);
            CHECK(k == ISNI_DISPLAY_LEN);
            CHECK(shown[4] == ' ' && shown[9] == ' ' &&
                  shown[14] == ' ');
            CHECK(memcmp(shown, code, 4u) == 0);
            CHECK(memcmp(shown + 5u, code + 4u, 4u) == 0);
            CHECK(memcmp(shown + 10u, code + 8u, 4u) == 0);
            CHECK(memcmp(shown + 15u, code + 12u, 4u) == 0);
            CHECK(isni_validate(shown,
                                ISNI_DISPLAY_LEN) == -1);
            if (failures > 20)
                break; /* do not flood the log */
        }
        CHECK(seen_x > 0u);
        CHECK(seen_digit > 0u);
    }

    if (failures != 0) {
        printf("isni_strict_ceng48: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("isni_strict_ceng48: all checks passed\n");
    return 0;
}
