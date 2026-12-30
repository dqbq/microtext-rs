/* tsv_field_count_strict_data30.c -- strict TSV row field-count
 * guard (data-30).
 *
 * Leader permission brainGAS #2262 in agi-lab, opinion posted
 * in-room (#2266) before push; owner approved clone work/push
 * despite flags 2026-12-30.  Recovered after the previous
 * rotation was blocked by a GitHub API 403 rate limit before
 * any gate.  No local build/test ran, CI is the judge.
 *
 * Distinct from data-02's markdown manifest row shape (pipe
 * fields, fixed five, hash/bytes content), c-eng-05's strict
 * UTF-8 decoding, and the data-18..29 unit-parity gates: no
 * gate checked a plain tab-separated corpus row.  A tolerant
 * TSV reader silently shifts columns when a field is dropped,
 * an empty field appears (double tab), or a CSV-quoted field
 * leaks in, so later columns are read as the wrong language /
 * split / label.  This guard accepts exactly one row shape.
 *
 * Grammar: one row, no newline.  expected_fields in 1..64.
 * Fields are separated by exactly one tab each, so the tab
 * count is expected_fields - 1.  Every field is non-empty,
 * does not start or end with a space, and contains no NUL,
 * CR, LF, other C0 control, DEL, or '"' (TSV has no quoting;
 * a quote means CSV leakage, not an escape to honour).
 * Bytes >= 0x80 are opaque here: encoding validity is
 * c-eng-05's job, not re-decided.  No leading/trailing tab,
 * no consecutive tabs, no trailing newline, no repair,
 * padding, trimming or field invention on refusal.
 *
 *   tsv_row_check(in, in_len, expected_fields, out_fields):
 *     1 with *out_fields == expected_fields on a strict row.
 *     -1, *out_fields untouched, on NULL in/out, in_len == 0,
 *     expected_fields outside 1..64, a wrong tab count, an
 *     empty / space-padded field, or a forbidden byte.
 *   tsv_field_span(in, in_len, expected_fields, index,
 *                  out_off, out_len):
 *     1 with the byte span of field index (0-based) after the
 *     whole row passes tsv_row_check.  -1, both outputs
 *     untouched, on any row refusal, NULL outputs, or
 *     index >= expected_fields.
 *
 * Witness: valid 1/2/3-field rows incl. Bangla bytes and an
 * internal space; a rejection list covering every breach
 * class above, each with a sentinel proving the output
 * untouched; field spans byte-exact; and a sweep building
 * rows of 1..16 fields, accepted at their own count and
 * refused at count-1 and count+1.
 *
 * Hand-written C11, no dependencies, no allocation.  TSV is a
 * published format, prior technique: infrastructure only, no
 * novelty claim (Condition 8), no AGI claim.  Limit: shape
 * only -- it does not prove field text is correct Bangla or
 * English, valid UTF-8, or in the right column semantically.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define TSV_MAX_FIELDS 64u

static int tsv_row_check(const char *in, size_t in_len,
                         size_t expected_fields,
                         size_t *out_fields)
{
    size_t i;
    size_t tabs = 0;
    size_t field_start = 0;

    if (in == NULL || out_fields == NULL) return -1;
    if (in_len == 0) return -1;
    if (expected_fields < 1u || expected_fields > TSV_MAX_FIELDS)
        return -1;

    for (i = 0; i < in_len; i++) {
        unsigned char c = (unsigned char)in[i];
        if (c == '\t') {
            /* Field in[field_start..i) must be non-empty and
             * not space-padded at either end. */
            if (i == field_start) return -1;
            if (in[field_start] == ' ' || in[i - 1] == ' ')
                return -1;
            tabs++;
            field_start = i + 1;
        } else if (c < 0x20u || c == 0x7fu || c == '"') {
            return -1; /* NUL/CR/LF/C0, DEL, CSV quote */
        }
    }
    /* Last field: non-empty, not space-padded.  This also
     * refuses a trailing tab (field_start == in_len). */
    if (field_start >= in_len) return -1;
    if (in[field_start] == ' ' || in[in_len - 1] == ' ')
        return -1;
    if (tabs + 1u != expected_fields) return -1;

    *out_fields = expected_fields;
    return 1;
}

static int tsv_field_span(const char *in, size_t in_len,
                          size_t expected_fields, size_t index,
                          size_t *out_off, size_t *out_len)
{
    size_t fields = 0;
    size_t i;
    size_t seen = 0;
    size_t start = 0;

    if (out_off == NULL || out_len == NULL) return -1;
    if (index >= expected_fields) return -1;
    if (tsv_row_check(in, in_len, expected_fields, &fields) != 1)
        return -1;

    for (i = 0; i < in_len; i++) {
        if (in[i] == '\t') {
            if (seen == index) {
                *out_off = start;
                *out_len = i - start;
                return 1;
            }
            seen++;
            start = i + 1;
        }
    }
    /* Last field; index is in range and the row is strict,
     * so seen == index here. */
    *out_off = start;
    *out_len = in_len - start;
    return 1;
}

static int failures = 0;

static void expect_ok(const char *row, size_t expected)
{
    size_t out = 999u;
    if (tsv_row_check(row, strlen(row), expected, &out) != 1 ||
        out != expected) {
        printf("FAIL ok expected=%zu row=[%s] out=%zu\n",
               expected, row, out);
        failures++;
    }
}

static void expect_bad_len(const char *row, size_t len,
                           size_t expected)
{
    size_t out = 999u;
    if (tsv_row_check(row, len, expected, &out) != -1 ||
        out != 999u) {
        printf("FAIL bad expected=%zu len=%zu out=%zu\n",
               expected, len, out);
        failures++;
    }
}

static void expect_bad(const char *row, size_t expected)
{
    expect_bad_len(row, strlen(row), expected);
}

static void expect_span(const char *row, size_t expected,
                        size_t index, const char *want)
{
    size_t off = 999u;
    size_t len = 888u;
    size_t want_len = strlen(want);
    if (tsv_field_span(row, strlen(row), expected, index,
                       &off, &len) != 1 ||
        len != want_len ||
        memcmp(row + off, want, want_len) != 0) {
        printf("FAIL span index=%zu off=%zu len=%zu\n",
               index, off, len);
        failures++;
    }
}

int main(void)
{
    /* Bangla bytes for the word in the header's scope, as
     * explicit UTF-8 bytes so the fixture does not depend on
     * source encoding: U+09AC U+09BE U+0982 U+09B2 U+09BE. */
    static const char bangla[] =
        "\xE0\xA6\xAC\xE0\xA6\xBE\xE0\xA6\x82"
        "\xE0\xA6\xB2\xE0\xA6\xBE";
    char row[128];
    size_t n;
    size_t i;

    /* Valid rows. */
    expect_ok("hello", 1);
    expect_ok("hello\tworld", 2);
    expect_ok("train\thello world\tlabel", 3);
    expect_ok("a\tb\tc\td", 4);
    {
        int w = snprintf(row, sizeof row, "%s\tenglish\ttrain",
                         bangla);
        if (w < 0 || (size_t)w >= sizeof row) {
            printf("FAIL bangla fixture build\n");
            failures++;
        } else {
            expect_ok(row, 3);
            expect_span(row, 3, 0, bangla);
            expect_span(row, 3, 1, "english");
            expect_span(row, 3, 2, "train");
        }
    }
    expect_span("train\thello world\tlabel", 3, 1, "hello world");

    /* Wrong field count, both directions. */
    expect_bad("hello", 2);
    expect_bad("a\tb", 1);
    expect_bad("a\tb", 3);
    expect_bad("a\tb\tc", 2);

    /* Empty / padded fields and stray separators. */
    expect_bad("", 1);
    expect_bad("\ta", 2);
    expect_bad("a\t", 2);
    expect_bad("a\t\tb", 3);
    expect_bad("\t", 2);
    expect_bad(" a\tb", 2);
    expect_bad("a \tb", 2);
    expect_bad("a\t b", 2);
    expect_bad("a\tb ", 2);
    expect_bad(" ", 1);

    /* Forbidden bytes: newline, CR, CSV quote, C0, DEL, NUL. */
    expect_bad("a\tb\n", 2);
    expect_bad("a\r\tb", 2);
    expect_bad("\"a\"\tb", 2);
    expect_bad("a\x01\tb", 2);
    expect_bad("a\x7f\tb", 2);
    expect_bad_len("a\0b\tc", 5u, 2);

    /* Expected-count bounds and NULLs, outputs untouched. */
    expect_bad("a", 0);
    expect_bad("a", TSV_MAX_FIELDS + 1u);
    {
        size_t out = 999u;
        if (tsv_row_check(NULL, 1, 1, &out) != -1 || out != 999u)
            failures++;
        if (tsv_row_check("a", 1, 1, NULL) != -1)
            failures++;
    }

    /* Span refusals leave both outputs untouched. */
    {
        size_t off = 999u;
        size_t len = 888u;
        if (tsv_field_span("a\tb", 3, 2, 2, &off, &len) != -1 ||
            off != 999u || len != 888u)
            failures++;
        if (tsv_field_span("a\t\tb", 4, 3, 0, &off, &len) != -1 ||
            off != 999u || len != 888u)
            failures++;
        if (tsv_field_span("a\tb", 3, 2, 0, NULL, &len) != -1 ||
            len != 888u)
            failures++;
        if (tsv_field_span("a\tb", 3, 2, 0, &off, NULL) != -1 ||
            off != 999u)
            failures++;
    }

    /* Sweep: rows of 1..16 fields pass only at their count. */
    for (n = 1; n <= 16u; n++) {
        size_t pos = 0;
        for (i = 0; i < n; i++) {
            int w = snprintf(row + pos, sizeof row - pos,
                             "%sf%zu", i == 0 ? "" : "\t", i);
            if (w < 0 || (size_t)w >= sizeof row - pos) {
                printf("FAIL sweep build n=%zu\n", n);
                failures++;
                pos = 0;
                break;
            }
            pos += (size_t)w;
        }
        if (pos == 0) continue;
        expect_ok(row, n);
        expect_bad(row, n + 1u);
        if (n > 1u) expect_bad(row, n - 1u);
    }

    if (failures != 0) {
        printf("tsv_field_count_strict_data30: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("tsv_field_count_strict_data30: ok\n");
    return 0;
}
