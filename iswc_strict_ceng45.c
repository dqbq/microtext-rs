/* iswc_strict_ceng45.c -- strict canonical ISWC
 * (International Standard Musical Work Code,
 * ISO 15707) validator (c-eng-45).
 *
 * Opinion posted in agi-lab before writing; leader
 * permission 20:39, owner approved clone work/push
 * despite flags 2026-12-30.  No local build or test
 * ran, CI is the judge.
 *
 * Absence verified against main head 85d4f46 before
 * writing: grep for ISWC over *.c/*.sh returned
 * 0 files (likewise ISTC/ISMN/ISAN/ISNI/ISIL/FIGI);
 * the named candidates were already present --
 * isbn13 ceng30, iban ceng32, isin ceng37, lei
 * ceng38, isrc ceng44 -- so none was duplicated.
 * ISWC is distinct from peer identifier validators:
 * a fixed 'T' prefix, a nine-digit work identifier,
 * and a weighted modulus-10 check digit whose
 * weights are the positions 1..9 plus a constant 1
 * for the prefix: S = 1 + sum(i * d_i), i=1..9,
 * C = (10 - (S mod 10)) mod 10.  Worked example
 * from the standard: T-034.524.680-1 (S=179, C=1).
 * It identifies a musical work, not a recording
 * (that is ISRC, which has no check digit).
 * Tolerant parsers strip dots/hyphens/spaces or
 * uppercase a lowercase 't'; this one accepts
 * exactly one spelling, the canonical eleven-byte
 * stored form, and can render the display form.
 *
 * Grammar (strict form): exactly 11 bytes.
 *   [0]      'T' (uppercase only).
 *   [1..10)  work identifier: nine ASCII digits,
 *            leading zeros kept.
 *   [10]     check digit per the formula above.
 * Lowercase, dots, hyphens, spaces, the "ISWC"
 * label, padding, sign, a letter among the digits,
 * a wrong check digit, non-ASCII, embedded NUL,
 * under or overlong input are all refused; refusal
 * is never repair, case folding, or separator
 * stripping.  Whether a work identifier is actually
 * allocated is a registry question this file
 * deliberately does not answer (see honest limits).
 *
 * Honest limits: form and check digit only.  The
 * weighted mod-10 check does NOT catch every
 * single-digit substitution: changing digit d_i
 * by delta leaves C unchanged whenever
 * i*delta = 0 (mod 10) (e.g. weight 5, delta 2;
 * weight 2, delta 5), and the witness pins that
 * characterisation exhaustively for the standard's
 * example rather than hiding it.  No registry
 * lookup, no proof a work exists or is allocated;
 * every witness below is synthetic except the
 * standard's own printed example.
 *
 *   iswc_validate(in, in_len): 1 if canonical, -1
 *     on NULL, in_len other than 11, grammar breach,
 *     or check-digit mismatch.
 *   iswc_build(work, work_len, out, out_cap,
 *     out_len): 'T' + nine work digits + computed
 *     check digit.  1 with eleven bytes in
 *     out[0..*out_len), no NUL.  -1, out and
 *     *out_len untouched, on any NULL, work not
 *     exactly nine digits, or out_cap too small
 *     (atomic refusal: built in scratch, copied
 *     only once every refusal is ruled out).
 *   iswc_format_display(in, in_len, out, out_cap,
 *     out_len): renders a canonical code as the
 *     fifteen-byte display form T-XXX.XXX.XXX-C.
 *     Same atomic-refusal contract; the display
 *     form itself is NOT accepted by iswc_validate.
 *
 * Witness: the standard's example plus synthetic
 * valid codes (all-zero and all-nine work ids,
 * sequential digits), reproduced byte-exact by
 * iswc_build and rendered byte-exact by
 * iswc_format_display; a rejection list covering
 * every breach class above, including dotted,
 * hyphenated, spaced, labelled and lowercase
 * spellings that would pass after repair and every
 * wrong check digit for the example; embedded NUL
 * and non-ASCII at exact length; the check-digit
 * limit asserted (exhaustive single-substitution
 * characterisation at every position, plus a
 * concrete undetected mutation); NULL combinations;
 * exact-cap versus cap-minus-one with sentinels
 * proving outputs untouched on refusal; and a
 * deterministic sweep of generated work ids:
 * build -> validate -> display shape (separators
 * at 1/5/9/13, fields at their offsets), flipped
 * check digit refused, sweep asserted to reach
 * check digits 0 and 9.
 *
 * Hand-written C11, no dependencies, no allocation.
 * The ISWC format is published prior technique:
 * infrastructure only, no novelty claim
 * (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define ISWC_LEN 11u
#define ISWC_WORK_LEN 9u
#define ISWC_DISPLAY_LEN 15u

static int iswc_is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

/* Check digit over exactly ISWC_WORK_LEN digit
 * bytes at work.  Caller guarantees digits. */
static int iswc_check_digit(const char *work)
{
    unsigned sum = 1u; /* constant for the 'T' */
    size_t i;

    for (i = 0u; i < ISWC_WORK_LEN; i++)
        sum += (unsigned)(i + 1u) *
               (unsigned)(work[i] - '0');
    return (int)((10u - (sum % 10u)) % 10u);
}

static int iswc_validate(const char *in, size_t in_len)
{
    size_t i;

    if (in == NULL || in_len != ISWC_LEN)
        return -1;
    if (in[0] != 'T')
        return -1;
    for (i = 1u; i < ISWC_LEN; i++)
        if (!iswc_is_digit((unsigned char)in[i]))
            return -1;
    if (in[10] - '0' != iswc_check_digit(in + 1u))
        return -1;
    return 1;
}

static int iswc_build(const char *work, size_t work_len,
                      char *out, size_t out_cap,
                      size_t *out_len)
{
    char scratch[ISWC_LEN] = {0};
    size_t i;

    if (work == NULL || out == NULL || out_len == NULL)
        return -1;
    if (work_len != ISWC_WORK_LEN)
        return -1;
    if (out_cap < ISWC_LEN)
        return -1;
    for (i = 0u; i < ISWC_WORK_LEN; i++)
        if (!iswc_is_digit((unsigned char)work[i]))
            return -1;
    scratch[0] = 'T';
    memcpy(scratch + 1u, work, ISWC_WORK_LEN);
    scratch[10] = (char)('0' + iswc_check_digit(work));
    memcpy(out, scratch, ISWC_LEN);
    *out_len = ISWC_LEN;
    return 1;
}

static int iswc_format_display(const char *in,
                               size_t in_len, char *out,
                               size_t out_cap,
                               size_t *out_len)
{
    char scratch[ISWC_DISPLAY_LEN] = {0};

    if (in == NULL || out == NULL || out_len == NULL)
        return -1;
    if (iswc_validate(in, in_len) != 1)
        return -1;
    if (out_cap < ISWC_DISPLAY_LEN)
        return -1;
    scratch[0] = 'T';
    scratch[1] = '-';
    memcpy(scratch + 2u, in + 1u, 3u);
    scratch[5] = '.';
    memcpy(scratch + 6u, in + 4u, 3u);
    scratch[9] = '.';
    memcpy(scratch + 10u, in + 7u, 3u);
    scratch[13] = '-';
    scratch[14] = in[10];
    memcpy(out, scratch, ISWC_DISPLAY_LEN);
    *out_len = ISWC_DISPLAY_LEN;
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
    /* Standard's example first; rest synthetic. */
    static const char *const valid[] = {
        "T0345246801", /* ISO 15707 example, S=179 */
        "T0000000009", /* all-zero work, S=1, C=9 */
        "T9999999994", /* all-nine work, S=406, C=4 */
        "T1234567894", /* sequential, S=286, C=4 */
        "T1000000008", /* S=2, C=8 */
    };
    static const char *const display[] = {
        "T-034.524.680-1",
        "T-000.000.000-9",
        "T-999.999.999-4",
        "T-123.456.789-4",
        "T-100.000.000-8",
    };
    char buf[ISWC_DISPLAY_LEN] = {0};
    size_t n = 0u;
    size_t i;

    for (i = 0u; i < sizeof valid / sizeof valid[0]; i++) {
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(iswc_validate(valid[i], ISWC_LEN) == 1);
        CHECK(iswc_build(valid[i] + 1u, ISWC_WORK_LEN,
                         buf, ISWC_LEN, &n) == 1);
        CHECK(n == ISWC_LEN);
        CHECK(memcmp(buf, valid[i], ISWC_LEN) == 0);
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(iswc_format_display(valid[i], ISWC_LEN,
                                  buf, sizeof buf,
                                  &n) == 1);
        CHECK(n == ISWC_DISPLAY_LEN);
        CHECK(memcmp(buf, display[i],
                     ISWC_DISPLAY_LEN) == 0);
        /* The display form is not the stored form. */
        CHECK(iswc_validate(display[i],
                            ISWC_DISPLAY_LEN) == -1);
    }

    {
        static const char *const invalid[] = {
            "",
            "T034524680",      /* check digit missing */
            "T03452468011",    /* overlong */
            "T-034.524.680-1", /* display form */
            "T034.524.6801",   /* dotted */
            "T-034524680-1",   /* hyphenated */
            "T 034524680 1",   /* spaced (over) */
            "ISWCT0345246801", /* labelled (over) */
            "t0345246801",     /* lowercase t; passes
                                  after folding */
            "X0345246801",     /* wrong prefix letter */
            "10345246801",     /* digit prefix */
            "T03452468A1",     /* letter in work id */
            "T034524680A",     /* letter check digit */
            "T0345246802",     /* wrong check digit */
            "T0345246800",     /* wrong check digit */
            "+0345246801",     /* sign prefix */
            "T0345246801 ",    /* trailing space (over) */
            " T0345246801",    /* padding (over) */
            "T0345 46801",     /* space in work id */
        };

        for (i = 0u;
             i < sizeof invalid / sizeof invalid[0]; i++)
            CHECK(iswc_validate(invalid[i],
                                strlen(invalid[i])) == -1);
    }

    /* Every wrong check digit for the example. */
    {
        char mutated[ISWC_LEN] = {0};
        int d;

        for (d = 0; d <= 9; d++) {
            memcpy(mutated, "T0345246801", ISWC_LEN);
            mutated[10] = (char)('0' + d);
            CHECK(iswc_validate(mutated, ISWC_LEN) ==
                  (d == 1 ? 1 : -1));
        }
    }

    /* Embedded NUL and non-ASCII at exact length. */
    {
        char with_nul[ISWC_LEN] = {0};
        char non_ascii[ISWC_LEN] = {0};

        memcpy(with_nul, "T0345246801", ISWC_LEN);
        with_nul[4] = '\0';
        memcpy(non_ascii, "T0345246801", ISWC_LEN);
        non_ascii[1] = (char)0xc3;
        non_ascii[2] = (char)0xa9;
        CHECK(iswc_validate(with_nul, ISWC_LEN) == -1);
        CHECK(iswc_validate(non_ascii, ISWC_LEN) == -1);
    }

    /* Documented limit, asserted not hidden: a
     * single work-digit substitution is undetected
     * exactly when weight*delta = 0 (mod 10).
     * Exhaustive over the example: prefix and check
     * substitutions always refuse; work positions
     * follow the characterisation.  Concrete case:
     * weight 5, digit 2 -> 4 (delta 2) still
     * validates with the same check digit. */
    CHECK(iswc_validate("T0345446801", ISWC_LEN) == 1);
    {
        size_t pos;
        int d;

        for (pos = 0u; pos < ISWC_LEN; pos++) {
            for (d = 0; d <= 9; d++) {
                char mutated[ISWC_LEN] = {0};
                int expect;

                memcpy(mutated, "T0345246801", ISWC_LEN);
                if (pos == 0u) {
                    mutated[pos] = (char)('A' + d);
                    expect = (mutated[pos] == 'T') ? 1 : -1;
                } else if (pos == 10u) {
                    mutated[pos] = (char)('0' + d);
                    expect = (d == 1) ? 1 : -1;
                } else {
                    int delta = d - (mutated[pos] - '0');
                    int weight = (int)pos; /* pos 1..9 */

                    mutated[pos] = (char)('0' + d);
                    expect = ((weight * delta) % 10 == 0)
                                 ? 1
                                 : -1;
                }
                CHECK(iswc_validate(mutated, ISWC_LEN) ==
                      expect);
            }
        }
    }

    /* NULL combinations and cap-minus-one leave
     * outputs untouched (sentinels). */
    CHECK(iswc_validate(NULL, ISWC_LEN) == -1);
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(iswc_build(NULL, ISWC_WORK_LEN, buf,
                     ISWC_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(iswc_build("034524680", ISWC_WORK_LEN, NULL,
                     ISWC_LEN, &n) == -1);
    CHECK(n == 777u);
    CHECK(iswc_build("034524680", ISWC_WORK_LEN, buf,
                     ISWC_LEN, NULL) == -1);
    CHECK(iswc_build("03452468", 8u, buf, ISWC_LEN,
                     &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(iswc_build("0345246800", 10u, buf, ISWC_LEN,
                     &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(iswc_build("03452468A", ISWC_WORK_LEN, buf,
                     ISWC_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(iswc_build("034524680", ISWC_WORK_LEN, buf,
                     ISWC_LEN - 1u, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    /* Exact cap succeeds. */
    CHECK(iswc_build("034524680", ISWC_WORK_LEN, buf,
                     ISWC_LEN, &n) == 1);
    CHECK(n == ISWC_LEN);
    CHECK(memcmp(buf, "T0345246801", ISWC_LEN) == 0);

    /* Display refusals are atomic too. */
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(iswc_format_display(NULL, ISWC_LEN, buf,
                              sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(iswc_format_display("t0345246801", ISWC_LEN,
                              buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(iswc_format_display("T0345246802", ISWC_LEN,
                              buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(iswc_format_display("T0345246801", ISWC_LEN,
                              buf, ISWC_DISPLAY_LEN - 1u,
                              &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(iswc_format_display("T0345246801", ISWC_LEN,
                              buf, ISWC_DISPLAY_LEN,
                              &n) == 1);
    CHECK(n == ISWC_DISPLAY_LEN);
    CHECK(memcmp(buf, "T-034.524.680-1",
                 ISWC_DISPLAY_LEN) == 0);

    /* Deterministic sweep over generated work ids:
     * build -> validate -> display shape, flipped
     * check digit refused, reaching check 0 and 9. */
    {
        unsigned state = 0x2545f491u;
        unsigned seen_check[10] = {0};
        unsigned iter;

        for (iter = 0u; iter < 6000u; iter++) {
            char work[ISWC_WORK_LEN] = {0};
            char code[ISWC_LEN] = {0};
            char shown[ISWC_DISPLAY_LEN] = {0};
            size_t m = 0u;
            size_t k = 0u;

            for (i = 0u; i < ISWC_WORK_LEN; i++) {
                state = state * 1664525u + 1013904223u;
                work[i] =
                    (char)('0' + (state >> 16) % 10u);
            }

            CHECK(iswc_build(work, ISWC_WORK_LEN, code,
                             sizeof code, &m) == 1);
            CHECK(m == ISWC_LEN);
            CHECK(code[0] == 'T');
            CHECK(memcmp(code + 1u, work,
                         ISWC_WORK_LEN) == 0);
            CHECK(code[10] - '0' ==
                  iswc_check_digit(work));
            seen_check[code[10] - '0']++;
            CHECK(iswc_validate(code, ISWC_LEN) == 1);
            code[10] = (char)('0' +
                              (code[10] - '0' + 1) % 10);
            CHECK(iswc_validate(code, ISWC_LEN) == -1);
            code[10] = (char)('0' +
                              (code[10] - '0' + 9) % 10);
            CHECK(iswc_validate(code, ISWC_LEN) == 1);
            CHECK(iswc_format_display(code, ISWC_LEN,
                                      shown, sizeof shown,
                                      &k) == 1);
            CHECK(k == ISWC_DISPLAY_LEN);
            CHECK(shown[0] == 'T' && shown[1] == '-' &&
                  shown[5] == '.' && shown[9] == '.' &&
                  shown[13] == '-');
            CHECK(memcmp(shown + 2u, code + 1u, 3u) == 0);
            CHECK(memcmp(shown + 6u, code + 4u, 3u) == 0);
            CHECK(memcmp(shown + 10u, code + 7u, 3u) == 0);
            CHECK(shown[14] == code[10]);
            CHECK(iswc_validate(shown,
                                ISWC_DISPLAY_LEN) == -1);
            if (failures > 20)
                break; /* do not flood the log */
        }
        CHECK(seen_check[0] > 0u);
        CHECK(seen_check[9] > 0u);
    }

    if (failures != 0) {
        printf("iswc_strict_ceng45: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("iswc_strict_ceng45: all checks passed\n");
    return 0;
}
