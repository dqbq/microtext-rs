/* csv_quoting_strict_data31.c -- strict CSV row quoting guard
 * (data-31).
 *
 * RETRY after a flag-block last rotation.  Owner explicitly
 * approved clone work/push 2026-12-30; leader permission
 * brainGAS #2325 in agi-lab says use the GitHub API route;
 * opinion posted in-room (#2333) before push.  No local
 * build/test ran, CI is the judge.
 *
 * Distinct from data-30's strict TSV row (which refuses every
 * quote: TSV has no quoting) and data-02's markdown manifest
 * row shape: no gate checked a comma-separated corpus row.
 * A tolerant CSV reader silently shifts columns when a quote
 * is left bare, a quoted comma is split, or a doubled-quote
 * escape is misread, so later columns are read as the wrong
 * language / split / label.  This guard accepts exactly one
 * row shape and refuses, never repairs.
 *
 * Grammar: one row, no newline.  expected_fields in 1..64.
 * Fields are separated by exactly one comma each.  A field is
 * either unquoted or quoted, never mixed:
 *   unquoted: non-empty, contains no comma, quote, NUL, CR,
 *     LF, other C0 control or DEL, and does not start or end
 *     with a space (internal spaces are content).
 *   quoted: '"' content '"' where content is any sequence of
 *     bytes except C0/DEL, a quote appears only as the doubled
 *     escape '""', and commas/spaces inside are content.  The
 *     empty quoted field '""' is allowed: it is an explicit
 *     empty value, unlike an empty unquoted field, which is
 *     refused as a dropped column.  After the closing quote
 *     must come a comma or end of row -- no space padding, no
 *     trailing junk, no unterminated quote.
 * Bytes >= 0x80 are opaque here: encoding validity is
 * c-eng-05's job, not re-decided.  No leading/trailing comma,
 * no consecutive commas, no trailing newline, no trimming,
 * unquoting-in-place or field invention on refusal.
 *
 *   csv_row_check(in, in_len, expected_fields, out_fields):
 *     1 with *out_fields == expected_fields on a strict row.
 *     -1, *out_fields untouched, on NULL in/out, in_len == 0,
 *     expected_fields outside 1..64, a wrong field count, an
 *     empty unquoted / space-padded field, a bare or
 *     unterminated quote, junk after a closing quote, or a
 *     forbidden byte.
 *   csv_field_span(in, in_len, expected_fields, index,
 *                  out_off, out_len, out_quoted):
 *     1 with the raw byte span of field index (0-based,
 *     quotes included when quoted) and *out_quoted 0/1, after
 *     the whole row passes csv_row_check.  -1, all outputs
 *     untouched, on any row refusal, NULL outputs, or
 *     index >= expected_fields.
 *   csv_field_decoded_len(...same..., out_len):
 *     1 with the decoded length: raw length for unquoted,
 *     content length with each '""' counted once for quoted.
 *     Same refusal contract.
 *
 * Witness: valid unquoted/quoted/mixed rows incl. Bangla
 * bytes, a quoted comma, a doubled quote and an explicit
 * empty quoted field; a rejection list covering every breach
 * class above, each with a sentinel proving the output
 * untouched; spans and decoded lengths byte-exact; and a
 * sweep building rows of 1..16 fields, accepted at their own
 * count and refused at count-1 and count+1.
 *
 * Hand-written C11, no dependencies, no allocation.  CSV is
 * a published format, prior technique: infrastructure only,
 * no novelty claim (Condition 8), no AGI claim.  Limit:
 * shape only -- it does not prove field text is correct
 * Bangla or English, valid UTF-8, or in the right column
 * semantically.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define CSV_MAX_FIELDS 64u

/* Parse one field starting at *pos.  On success returns 1,
 * sets *field_start/*field_len to the raw span, *quoted to
 * 0/1, *decoded to the decoded length, and advances *pos to
 * the comma after the field or to in_len.  Returns -1 on any
 * breach; outputs then unspecified (callers do not read). */
static int csv_parse_field(const char *in, size_t in_len,
                           size_t *pos, size_t *field_start,
                           size_t *field_len, int *quoted,
                           size_t *decoded)
{
    size_t i = *pos;
    size_t start = i;

    if (i >= in_len) return -1; /* empty unquoted field */

    if (in[i] == '"') {
        size_t dec = 0;
        i++; /* opening quote */
        for (;;) {
            unsigned char c;
            if (i >= in_len) return -1; /* unterminated */
            c = (unsigned char)in[i];
            if (c == '"') {
                if (i + 1 < in_len && in[i + 1] == '"') {
                    dec++; /* doubled-quote escape */
                    i += 2;
                    continue;
                }
                i++; /* closing quote */
                break;
            }
            if (c < 0x20u || c == 0x7fu) return -1;
            dec++;
            i++;
        }
        /* After closing quote: comma or end only. */
        if (i < in_len && in[i] != ',') return -1;
        *field_start = start;
        *field_len = i - start;
        *quoted = 1;
        *decoded = dec;
        *pos = i;
        return 1;
    }

    /* Unquoted: non-empty, no quote/comma/control, no
     * leading or trailing space. */
    if (in[i] == ' ' || in[i] == ',') return -1;
    while (i < in_len && in[i] != ',') {
        unsigned char c = (unsigned char)in[i];
        if (c == '"' || c < 0x20u || c == 0x7fu) return -1;
        i++;
    }
    if (i == start) return -1;
    if (in[i - 1] == ' ') return -1;
    *field_start = start;
    *field_len = i - start;
    *quoted = 0;
    *decoded = i - start;
    *pos = i;
    return 1;
}

static int csv_row_check(const char *in, size_t in_len,
                         size_t expected_fields,
                         size_t *out_fields)
{
    size_t pos = 0;
    size_t fields = 0;

    if (in == NULL || out_fields == NULL) return -1;
    if (in_len == 0) return -1;
    if (expected_fields < 1u || expected_fields > CSV_MAX_FIELDS)
        return -1;

    for (;;) {
        size_t fs, fl, dec;
        int q;
        if (csv_parse_field(in, in_len, &pos, &fs, &fl, &q,
                            &dec) != 1)
            return -1;
        fields++;
        if (pos >= in_len) break;
        pos++; /* the comma; next field must exist */
        if (pos >= in_len) return -1; /* trailing comma */
    }
    if (fields != expected_fields) return -1;

    *out_fields = expected_fields;
    return 1;
}

/* Shared span lookup: validates the whole row first, then
 * re-walks to index.  Writes outputs only on success. */
static int csv_field_lookup(const char *in, size_t in_len,
                            size_t expected_fields, size_t index,
                            size_t *out_off, size_t *out_len,
                            int *out_quoted, size_t *out_decoded)
{
    size_t fields = 0;
    size_t pos = 0;
    size_t seen = 0;

    if (index >= expected_fields) return -1;
    if (csv_row_check(in, in_len, expected_fields, &fields) != 1)
        return -1;

    for (;;) {
        size_t fs, fl, dec;
        int q;
        /* Row already strict, so this cannot fail. */
        if (csv_parse_field(in, in_len, &pos, &fs, &fl, &q,
                            &dec) != 1)
            return -1;
        if (seen == index) {
            if (out_off != NULL) *out_off = fs;
            if (out_len != NULL) *out_len = fl;
            if (out_quoted != NULL) *out_quoted = q;
            if (out_decoded != NULL) *out_decoded = dec;
            return 1;
        }
        seen++;
        pos++; /* comma, present because index not reached */
    }
}

static int csv_field_span(const char *in, size_t in_len,
                          size_t expected_fields, size_t index,
                          size_t *out_off, size_t *out_len,
                          int *out_quoted)
{
    if (out_off == NULL || out_len == NULL || out_quoted == NULL)
        return -1;
    return csv_field_lookup(in, in_len, expected_fields, index,
                            out_off, out_len, out_quoted, NULL);
}

static int csv_field_decoded_len(const char *in, size_t in_len,
                                 size_t expected_fields,
                                 size_t index, size_t *out_len)
{
    if (out_len == NULL) return -1;
    return csv_field_lookup(in, in_len, expected_fields, index,
                            NULL, NULL, NULL, out_len);
}

static int failures = 0;

static void expect_ok(const char *row, size_t expected)
{
    size_t out = 999u;
    if (csv_row_check(row, strlen(row), expected, &out) != 1 ||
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
    if (csv_row_check(row, len, expected, &out) != -1 ||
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
                        size_t index, const char *want,
                        int want_quoted, size_t want_decoded)
{
    size_t off = 999u;
    size_t len = 888u;
    int quoted = -7;
    size_t dec = 777u;
    size_t want_len = strlen(want);
    if (csv_field_span(row, strlen(row), expected, index,
                       &off, &len, &quoted) != 1 ||
        len != want_len || quoted != want_quoted ||
        memcmp(row + off, want, want_len) != 0) {
        printf("FAIL span index=%zu off=%zu len=%zu q=%d\n",
               index, off, len, quoted);
        failures++;
    }
    if (csv_field_decoded_len(row, strlen(row), expected, index,
                              &dec) != 1 ||
        dec != want_decoded) {
        printf("FAIL decoded index=%zu dec=%zu want=%zu\n",
               index, dec, want_decoded);
        failures++;
    }
}

int main(void)
{
    /* Bangla bytes, explicit UTF-8: U+09AC U+09BE U+0982
     * U+09B2 U+09BE. */
    static const char bangla[] =
        "\xE0\xA6\xAC\xE0\xA6\xBE\xE0\xA6\x82"
        "\xE0\xA6\xB2\xE0\xA6\xBE";
    char row[256];
    size_t n;
    size_t i;

    /* Valid rows: unquoted, quoted, mixed. */
    expect_ok("hello", 1);
    expect_ok("hello,world", 2);
    expect_ok("train,hello world,label", 3);
    expect_ok("\"hello, world\",label", 2);   /* quoted comma */
    expect_ok("\"say \"\"hi\"\" now\",x", 2); /* doubled quote */
    expect_ok("\"\",x", 2);                  /* explicit empty */
    expect_ok("a,\"\",c", 3);
    expect_ok("\" spaced \",x", 2); /* spaces inside quotes */
    expect_ok("\"\"\"\",c", 2); /* quoted field holding one quote */
    {
        int w = snprintf(row, sizeof row, "%s,english,train",
                         bangla);
        if (w < 0 || (size_t)w >= sizeof row) {
            printf("FAIL bangla fixture build\n");
            failures++;
        } else {
            expect_ok(row, 3);
            expect_span(row, 3, 0, bangla, 0, strlen(bangla));
            expect_span(row, 3, 1, "english", 0, 7u);
            expect_span(row, 3, 2, "train", 0, 5u);
        }
    }
    expect_span("\"hello, world\",label", 2, 0,
                "\"hello, world\"", 1, 12u);
    expect_span("\"say \"\"hi\"\" now\",x", 2, 0,
                "\"say \"\"hi\"\" now\"", 1, 12u);
    expect_span("\"\",x", 2, 0, "\"\"", 1, 0u);
    expect_span("a,\"b,c\",d", 3, 1, "\"b,c\"", 1, 3u);

    /* Wrong field count, both directions.  A quoted comma
     * must not inflate the count. */
    expect_bad("hello", 2);
    expect_bad("a,b", 1);
    expect_bad("a,b", 3);
    expect_bad("\"a,b\",c", 3);
    expect_bad("\"a,b\",c", 1);

    /* Empty unquoted / padded fields, stray separators. */
    expect_bad("", 1);
    expect_bad(",a", 2);
    expect_bad("a,", 2);
    expect_bad("a,,b", 3);
    expect_bad(",", 2);
    expect_bad(" a,b", 2);
    expect_bad("a ,b", 2);
    expect_bad("a, b", 2);
    expect_bad("a,b ", 2);
    expect_bad(" ", 1);

    /* Quoting breaches: bare quote, unterminated, junk or
     * space after closing quote, space before opening quote,
     * single-quote-as-escape confusion. */
    expect_bad("a\"b,c", 2);
    expect_bad("\"abc,c", 2);
    expect_bad("\"abc\"x,c", 2);
    expect_bad("\"abc\" ,c", 2);
    expect_bad(" \"abc\",c", 2);
    expect_ok("\"a\"\"b\",c", 2); /* doubled quote mid-content */
    expect_bad("\"\"\"\",c", 3);   /* valid 2-field, wrong count */

    /* Forbidden bytes: newline, CR, tab, C0, DEL, NUL,
     * inside quotes too. */
    expect_bad("a,b\n", 2);
    expect_bad("a\r,b", 2);
    expect_bad("a\tb,c", 2);
    expect_bad("a\x01,b", 2);
    expect_bad("a\x7f,b", 2);
    expect_bad("\"a\nb\",c", 2);
    expect_bad("\"a\tb\",c", 2);
    expect_bad_len("a\0b,c", 5u, 2);

    /* Expected-count bounds and NULLs, outputs untouched. */
    expect_bad("a", 0);
    expect_bad("a", CSV_MAX_FIELDS + 1u);
    {
        size_t out = 999u;
        if (csv_row_check(NULL, 1, 1, &out) != -1 || out != 999u)
            failures++;
        if (csv_row_check("a", 1, 1, NULL) != -1)
            failures++;
    }

    /* Span/decoded refusals leave outputs untouched. */
    {
        size_t off = 999u;
        size_t len = 888u;
        int quoted = -7;
        size_t dec = 777u;
        if (csv_field_span("a,b", 3, 2, 2, &off, &len,
                           &quoted) != -1 ||
            off != 999u || len != 888u || quoted != -7)
            failures++;
        if (csv_field_span("a,,b", 4, 3, 0, &off, &len,
                           &quoted) != -1 ||
            off != 999u || len != 888u || quoted != -7)
            failures++;
        if (csv_field_span("a,b", 3, 2, 0, NULL, &len,
                           &quoted) != -1 ||
            len != 888u || quoted != -7)
            failures++;
        if (csv_field_decoded_len("a,b", 3, 2, 5, &dec) != -1 ||
            dec != 777u)
            failures++;
        if (csv_field_decoded_len("a,b", 3, 2, 0, NULL) != -1)
            failures++;
    }

    /* Sweep: rows of 1..16 fields (alternating quoted with a
     * comma inside / unquoted) pass only at their count. */
    for (n = 1; n <= 16u; n++) {
        size_t pos = 0;
        int bad_build = 0;
        for (i = 0; i < n; i++) {
            int w = snprintf(row + pos, sizeof row - pos,
                             "%s%s",
                             i == 0 ? "" : ",",
                             (i % 2u == 0u) ? "\"x,y\"" : "z");
            if (w < 0 || (size_t)w >= sizeof row - pos) {
                printf("FAIL sweep build n=%zu\n", n);
                failures++;
                bad_build = 1;
                break;
            }
            pos += (size_t)w;
        }
        if (bad_build) continue;
        expect_ok(row, n);
        expect_bad(row, n + 1u);
        if (n > 1u) expect_bad(row, n - 1u);
    }

    if (failures != 0) {
        printf("csv_quoting_strict_data31: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("csv_quoting_strict_data31: ok\n");
    return 0;
}
