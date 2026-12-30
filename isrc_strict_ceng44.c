/* isrc_strict_ceng44.c -- strict canonical ISRC
 * (International Standard Recording Code, ISO 3901)
 * validator (c-eng-44).
 *
 * Opinion posted in agi-lab before writing; leader
 * permission 20:22, owner approved clone work/push
 * despite flags 2026-12-30.  No local build or test
 * ran, CI is the judge.
 *
 * Absence verified against main head b549337 before
 * writing: the assigned candidates were already
 * present -- isbn13_strict_ceng30,
 * iban_mod97_strict_ceng32, isin_strict_ceng37 --
 * so none was duplicated.  GitHub code search for
 * ISRC in this repo returned 0 hits and no isrc
 * path exists in the main tree.  ISRC is distinct
 * from the peer identifier validators (uuid, isbn13,
 * luhn, iban, issn, vin, ean13, isbn10, isin, lei,
 * orcid, cas_rn, cusip, sedol, s10_upu): it has NO
 * check digit at all, a mixed alphanumeric registrant
 * field between a letter-only prefix and a seven-digit
 * tail, and a hyphenated display form that is not the
 * stored form.  Tolerant parsers strip hyphens/spaces
 * or uppercase lowercase input; this one accepts
 * exactly one spelling, the canonical twelve-byte
 * stored form, and can render the display form.
 *
 * Grammar (strict form): exactly 12 bytes.
 *   [0..2)   country/agency prefix: two uppercase
 *            ASCII letters.
 *   [2..5)   registrant code: three uppercase ASCII
 *            letters or digits (the only mixed field).
 *   [5..7)   year of reference: two ASCII digits
 *            (00..99; century is not encoded).
 *   [7..12)  designation code: five ASCII digits
 *            (00000..99999, leading zeros kept).
 * Lowercase, hyphens, spaces, the "ISRC" label,
 * padding, sign, a digit in the prefix, a letter in
 * the year/designation tail, non-ASCII, embedded
 * NUL, under or overlong input are all refused;
 * refusal is never repair, case folding, or separator
 * stripping.  Whether a prefix/registrant pair is
 * actually allocated is a registry question this file
 * deliberately does not answer (see honest limits).
 *
 * Honest limits: form only, and weaker than every
 * check-digit peer -- with no check digit, ANY
 * substitution that stays inside its field's
 * character class validates (a wrong designation
 * digit, a transposed year, a different registrant
 * letter); the witness pins that rather than hiding
 * it.  No registry lookup, no proof a prefix or
 * registrant is allocated, no proof any recording
 * exists; every witness below is synthetic.  The
 * two-digit year cannot distinguish centuries.
 *
 *   isrc_validate(in, in_len): 1 if canonical, -1 on
 *     NULL, in_len other than 12, or a grammar breach.
 *   isrc_build(prefix, prefix_len, registrant,
 *     registrant_len, year, year_len, designation,
 *     designation_len, out, out_cap, out_len): the
 *     four fields concatenated in canonical order.
 *     1 with twelve bytes in out[0..*out_len), no NUL.
 *     -1, out and *out_len untouched, on any NULL, a
 *     field of the wrong length or outside the
 *     grammar, or out_cap too small (atomic refusal:
 *     built in scratch, copied only once every
 *     refusal is ruled out).
 *   isrc_format_display(in, in_len, out, out_cap,
 *     out_len): renders a canonical code as the
 *     fifteen-byte display form CC-XXX-YY-NNNNN.
 *     Same atomic-refusal contract; the display form
 *     itself is NOT accepted by isrc_validate.
 *
 * Witness: synthetic valid codes covering letter-only,
 * digit-only and mixed registrants, year 00 and 99,
 * designation 00000, 00001 and 99999, reproduced
 * byte-exact by isrc_build and rendered byte-exact by
 * isrc_format_display; a rejection list covering every
 * breach class above, including hyphenated, spaced,
 * labelled and lowercase spellings that would pass
 * after repair; embedded NUL and non-ASCII at exact
 * length; the no-check-digit limit asserted (in-class
 * substitutions and transpositions validate, class
 * breaches at every position refuse); NULL
 * combinations; exact-cap versus cap-minus-one with
 * sentinels proving outputs untouched on refusal; and
 * a deterministic sweep of generated fields:
 * build -> validate -> display shape (hyphens at
 * 2/6/9, fields at their offsets), with the sweep
 * asserted to reach digit-only and letter-only
 * registrants.
 *
 * Hand-written C11, no dependencies, no allocation.
 * The ISRC format is published prior technique:
 * infrastructure only, no novelty claim (Condition 8),
 * no AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define ISRC_LEN 12u
#define ISRC_PREFIX_LEN 2u
#define ISRC_REGISTRANT_LEN 3u
#define ISRC_YEAR_LEN 2u
#define ISRC_DESIGNATION_LEN 5u
#define ISRC_DISPLAY_LEN 15u

static int isrc_is_upper(unsigned char c)
{
    return c >= 'A' && c <= 'Z';
}

static int isrc_is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

static int isrc_is_alnum_upper(unsigned char c)
{
    return isrc_is_upper(c) || isrc_is_digit(c);
}

/* Grammar over exactly ISRC_LEN bytes at in.
 * Caller guarantees the bytes exist. */
static int isrc_grammar_ok(const char *in)
{
    size_t i;

    if (!isrc_is_upper((unsigned char)in[0]) ||
        !isrc_is_upper((unsigned char)in[1]))
        return 0;
    for (i = 2u; i < 5u; i++)
        if (!isrc_is_alnum_upper((unsigned char)in[i]))
            return 0;
    for (i = 5u; i < ISRC_LEN; i++)
        if (!isrc_is_digit((unsigned char)in[i]))
            return 0;
    return 1;
}

static int isrc_validate(const char *in, size_t in_len)
{
    if (in == NULL || in_len != ISRC_LEN)
        return -1;
    return isrc_grammar_ok(in) ? 1 : -1;
}

static int isrc_build(const char *prefix, size_t prefix_len,
                      const char *registrant,
                      size_t registrant_len,
                      const char *year, size_t year_len,
                      const char *designation,
                      size_t designation_len,
                      char *out, size_t out_cap,
                      size_t *out_len)
{
    char scratch[ISRC_LEN] = {0};

    if (prefix == NULL || registrant == NULL ||
        year == NULL || designation == NULL ||
        out == NULL || out_len == NULL)
        return -1;
    if (prefix_len != ISRC_PREFIX_LEN ||
        registrant_len != ISRC_REGISTRANT_LEN ||
        year_len != ISRC_YEAR_LEN ||
        designation_len != ISRC_DESIGNATION_LEN)
        return -1;
    if (out_cap < ISRC_LEN)
        return -1;
    memcpy(scratch, prefix, ISRC_PREFIX_LEN);
    memcpy(scratch + 2u, registrant, ISRC_REGISTRANT_LEN);
    memcpy(scratch + 5u, year, ISRC_YEAR_LEN);
    memcpy(scratch + 7u, designation,
           ISRC_DESIGNATION_LEN);
    if (!isrc_grammar_ok(scratch))
        return -1;
    memcpy(out, scratch, ISRC_LEN);
    *out_len = ISRC_LEN;
    return 1;
}

static int isrc_format_display(const char *in, size_t in_len,
                               char *out, size_t out_cap,
                               size_t *out_len)
{
    char scratch[ISRC_DISPLAY_LEN] = {0};

    if (in == NULL || out == NULL || out_len == NULL)
        return -1;
    if (isrc_validate(in, in_len) != 1)
        return -1;
    if (out_cap < ISRC_DISPLAY_LEN)
        return -1;
    memcpy(scratch, in, 2u);
    scratch[2] = '-';
    memcpy(scratch + 3u, in + 2u, 3u);
    scratch[6] = '-';
    memcpy(scratch + 7u, in + 5u, 2u);
    scratch[9] = '-';
    memcpy(scratch + 10u, in + 7u, 5u);
    memcpy(out, scratch, ISRC_DISPLAY_LEN);
    *out_len = ISRC_DISPLAY_LEN;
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
    /* All synthetic. */
    static const char *const valid[] = {
        "USABC2600001", /* letter registrant */
        "GB1230000000", /* digit registrant, year 00,
                           designation 00000 */
        "DEA1B9999999", /* mixed registrant, year 99,
                           designation 99999 */
        "FRZ039700212", /* mixed, leading zeros kept */
        "QM0002600001", /* agency-style prefix */
    };
    static const char *const display[] = {
        "US-ABC-26-00001",
        "GB-123-00-00000",
        "DE-A1B-99-99999",
        "FR-Z03-97-00212",
        "QM-000-26-00001",
    };
    char buf[ISRC_DISPLAY_LEN] = {0};
    size_t n = 0u;
    size_t i;

    for (i = 0u; i < sizeof valid / sizeof valid[0]; i++) {
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(isrc_validate(valid[i], ISRC_LEN) == 1);
        CHECK(isrc_build(valid[i], ISRC_PREFIX_LEN,
                         valid[i] + 2u,
                         ISRC_REGISTRANT_LEN,
                         valid[i] + 5u, ISRC_YEAR_LEN,
                         valid[i] + 7u,
                         ISRC_DESIGNATION_LEN,
                         buf, ISRC_LEN, &n) == 1);
        CHECK(n == ISRC_LEN);
        CHECK(memcmp(buf, valid[i], ISRC_LEN) == 0);
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(isrc_format_display(valid[i], ISRC_LEN,
                                  buf, sizeof buf,
                                  &n) == 1);
        CHECK(n == ISRC_DISPLAY_LEN);
        CHECK(memcmp(buf, display[i],
                     ISRC_DISPLAY_LEN) == 0);
        /* The display form is not the stored form. */
        CHECK(isrc_validate(display[i],
                            ISRC_DISPLAY_LEN) == -1);
    }

    {
        static const char *const invalid[] = {
            "",
            "USABC260001",     /* designation short */
            "USABC26000011",   /* overlong */
            "US-ABC-26-00001", /* hyphenated display */
            "US ABC 26 00001", /* spaced */
            "ISRCUSABC2600001",/* labelled (over) */
            "usABC2600001",    /* lowercase prefix;
                                  passes after folding */
            "USabc2600001",    /* lowercase registrant */
            "U1ABC2600001",    /* digit in prefix */
            "USAB-2600001",    /* hyphen in registrant */
            "USABC2A00001",    /* letter in year */
            "USABC26000A1",    /* letter in designation */
            "USABC260000X",    /* letter at tail */
            "+SABC2600001",    /* sign in prefix */
            "USABC2600001 ",   /* trailing space (over) */
            " USABC2600001",   /* padding (over) */
            "USABC 600001",    /* space in year */
        };

        for (i = 0u;
             i < sizeof invalid / sizeof invalid[0]; i++)
            CHECK(isrc_validate(invalid[i],
                                strlen(invalid[i])) == -1);
    }

    /* Embedded NUL and non-ASCII at exact length. */
    {
        char with_nul[ISRC_LEN] = {0};
        char non_ascii[ISRC_LEN] = {0};

        memcpy(with_nul, "USABC2600001", ISRC_LEN);
        with_nul[4] = '\0';
        memcpy(non_ascii, "USABC2600001", ISRC_LEN);
        non_ascii[0] = (char)0xc3;
        non_ascii[1] = (char)0xa9;
        CHECK(isrc_validate(with_nul, ISRC_LEN) == -1);
        CHECK(isrc_validate(non_ascii, ISRC_LEN) == -1);
    }

    /* Documented limit, asserted not hidden: no check
     * digit, so in-class substitutions and a year
     * transposition all validate. */
    CHECK(isrc_validate("ZZZZZ0000000", ISRC_LEN) == 1);
    CHECK(isrc_validate("USABC2600002", ISRC_LEN) == 1);
    CHECK(isrc_validate("USABC6200001", ISRC_LEN) == 1);
    CHECK(isrc_validate("USABD2600001", ISRC_LEN) == 1);
    /* But a class breach at every position refuses:
     * digit/lowercase in prefix, lowercase/punct in
     * registrant, letter in each tail position. */
    {
        size_t pos;

        for (pos = 0u; pos < ISRC_LEN; pos++) {
            char mutated[ISRC_LEN] = {0};

            memcpy(mutated, "USABC2600001", ISRC_LEN);
            mutated[pos] = (pos < 5u) ? 'a' : 'A';
            CHECK(isrc_validate(mutated, ISRC_LEN) == -1);
            memcpy(mutated, "USABC2600001", ISRC_LEN);
            mutated[pos] = '-';
            CHECK(isrc_validate(mutated, ISRC_LEN) == -1);
        }
    }

    /* NULL combinations and cap-minus-one leave
     * outputs untouched (sentinels). */
    CHECK(isrc_validate(NULL, ISRC_LEN) == -1);
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(isrc_build(NULL, 2u, "ABC", 3u, "26", 2u,
                     "00001", 5u, buf, ISRC_LEN,
                     &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(isrc_build("US", 2u, NULL, 3u, "26", 2u,
                     "00001", 5u, buf, ISRC_LEN,
                     &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(isrc_build("US", 2u, "ABC", 3u, NULL, 2u,
                     "00001", 5u, buf, ISRC_LEN,
                     &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(isrc_build("US", 2u, "ABC", 3u, "26", 2u,
                     NULL, 5u, buf, ISRC_LEN,
                     &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(isrc_build("US", 2u, "ABC", 3u, "26", 2u,
                     "00001", 5u, NULL, ISRC_LEN,
                     &n) == -1);
    CHECK(n == 777u);
    CHECK(isrc_build("US", 2u, "ABC", 3u, "26", 2u,
                     "00001", 5u, buf, ISRC_LEN,
                     NULL) == -1);
    CHECK(isrc_build("U", 1u, "ABC", 3u, "26", 2u,
                     "00001", 5u, buf, ISRC_LEN,
                     &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(isrc_build("US", 2u, "ABCD", 4u, "26", 2u,
                     "00001", 5u, buf, ISRC_LEN,
                     &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(isrc_build("us", 2u, "ABC", 3u, "26", 2u,
                     "00001", 5u, buf, ISRC_LEN,
                     &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(isrc_build("US", 2u, "ABC", 3u, "2A", 2u,
                     "00001", 5u, buf, ISRC_LEN,
                     &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(isrc_build("US", 2u, "ABC", 3u, "26", 2u,
                     "0000A", 5u, buf, ISRC_LEN,
                     &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(isrc_build("US", 2u, "ABC", 3u, "26", 2u,
                     "00001", 5u, buf, ISRC_LEN - 1u,
                     &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    /* Exact cap succeeds. */
    CHECK(isrc_build("US", 2u, "ABC", 3u, "26", 2u,
                     "00001", 5u, buf, ISRC_LEN,
                     &n) == 1);
    CHECK(n == ISRC_LEN);
    CHECK(memcmp(buf, "USABC2600001", ISRC_LEN) == 0);

    /* Display refusals are atomic too. */
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(isrc_format_display(NULL, ISRC_LEN, buf,
                              sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(isrc_format_display("usABC2600001", ISRC_LEN,
                              buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(isrc_format_display("USABC2600001", ISRC_LEN,
                              buf, ISRC_DISPLAY_LEN - 1u,
                              &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(isrc_format_display("USABC2600001", ISRC_LEN,
                              buf, ISRC_DISPLAY_LEN,
                              &n) == 1);
    CHECK(n == ISRC_DISPLAY_LEN);
    CHECK(memcmp(buf, "US-ABC-26-00001",
                 ISRC_DISPLAY_LEN) == 0);

    /* Deterministic sweep over generated fields:
     * build -> validate -> display shape, reaching
     * digit-only and letter-only registrants. */
    {
        static const char alnum[] =
            "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
        unsigned state = 0x2545f491u;
        unsigned digit_registrants = 0u;
        unsigned letter_registrants = 0u;
        unsigned iter;

        for (iter = 0u; iter < 6000u; iter++) {
            char prefix[ISRC_PREFIX_LEN] = {0};
            char registrant[ISRC_REGISTRANT_LEN] = {0};
            char year[ISRC_YEAR_LEN] = {0};
            char designation[ISRC_DESIGNATION_LEN] = {0};
            char code[ISRC_LEN] = {0};
            char shown[ISRC_DISPLAY_LEN] = {0};
            size_t m = 0u;
            size_t k = 0u;
            unsigned digits = 0u;
            unsigned letters = 0u;

            for (i = 0u; i < ISRC_PREFIX_LEN; i++) {
                state = state * 1664525u + 1013904223u;
                prefix[i] =
                    (char)('A' + (state >> 16) % 26u);
            }
            for (i = 0u; i < ISRC_REGISTRANT_LEN; i++) {
                state = state * 1664525u + 1013904223u;
                registrant[i] = alnum[(state >> 16) % 36u];
                if (isrc_is_digit(
                        (unsigned char)registrant[i]))
                    digits++;
                else
                    letters++;
            }
            if (digits == ISRC_REGISTRANT_LEN)
                digit_registrants++;
            if (letters == ISRC_REGISTRANT_LEN)
                letter_registrants++;
            for (i = 0u; i < ISRC_YEAR_LEN; i++) {
                state = state * 1664525u + 1013904223u;
                year[i] =
                    (char)('0' + (state >> 16) % 10u);
            }
            for (i = 0u; i < ISRC_DESIGNATION_LEN; i++) {
                state = state * 1664525u + 1013904223u;
                designation[i] =
                    (char)('0' + (state >> 16) % 10u);
            }

            CHECK(isrc_build(prefix, ISRC_PREFIX_LEN,
                             registrant,
                             ISRC_REGISTRANT_LEN,
                             year, ISRC_YEAR_LEN,
                             designation,
                             ISRC_DESIGNATION_LEN,
                             code, sizeof code,
                             &m) == 1);
            CHECK(m == ISRC_LEN);
            CHECK(memcmp(code, prefix, 2u) == 0);
            CHECK(memcmp(code + 2u, registrant, 3u) == 0);
            CHECK(memcmp(code + 5u, year, 2u) == 0);
            CHECK(memcmp(code + 7u, designation, 5u) == 0);
            CHECK(isrc_validate(code, ISRC_LEN) == 1);
            CHECK(isrc_format_display(code, ISRC_LEN,
                                      shown, sizeof shown,
                                      &k) == 1);
            CHECK(k == ISRC_DISPLAY_LEN);
            CHECK(shown[2] == '-' && shown[6] == '-' &&
                  shown[9] == '-');
            CHECK(memcmp(shown, code, 2u) == 0);
            CHECK(memcmp(shown + 3u, code + 2u, 3u) == 0);
            CHECK(memcmp(shown + 7u, code + 5u, 2u) == 0);
            CHECK(memcmp(shown + 10u, code + 7u, 5u) == 0);
            CHECK(isrc_validate(shown,
                                ISRC_DISPLAY_LEN) == -1);
            if (failures > 20)
                break; /* do not flood the log */
        }
        CHECK(digit_registrants > 0u);
        CHECK(letter_registrants > 0u);
    }

    if (failures != 0) {
        printf("isrc_strict_ceng44: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("isrc_strict_ceng44: all checks passed\n");
    return 0;
}
