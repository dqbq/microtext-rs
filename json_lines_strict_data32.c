/* json_lines_strict_data32.c -- strict canonical JSON-lines
 * guard (data-32).
 *
 * Leader permission brainGAS #2364 in agi-lab; opinion #2373
 * and format claim #2380 posted in-room before push.  Owner
 * explicitly approved clone work/push 2026-12-30; GitHub API
 * route used.  No local build/test ran, CI is the judge.
 *
 * Distinct from data-31's strict CSV row (comma fields with
 * doubled-quote escapes) and data-30's strict TSV row (tab
 * fields, no quotes): no gate checked a JSON-lines corpus,
 * where one tolerant reader silently accepts a truncated last
 * record, a blank line as a dropped example, duplicate keys
 * overwriting a label, or a leading-zero number, and the
 * corpus quietly loses or relabels rows.  This guard accepts
 * exactly one canonical shape and refuses, never repairs.
 *
 * Grammar: a non-empty buffer of records, every record
 * terminated by exactly one LF (including the last), no blank
 * lines, no CR, and no whitespace anywhere outside strings
 * (canonical spacing: none).  Each record is one non-empty
 * JSON object on one line:
 *   object: '{"' key '":' value (',' '"' key '":' value)* '}'
 *     Keys are non-empty, unescaped, printable ASCII except
 *     '"' and '\', at most 32 keys per object, and unique
 *     within their object (a duplicate would overwrite).
 *   value: object (possibly empty when nested), array,
 *     string, number, true, false or null.  Container
 *     nesting depth at most 8 (the record object is depth 1).
 *   string: '"' (printable byte except '"' '\' DEL, or an
 *     escape) '"' where escapes are exactly \" \\ \/ \b \f
 *     \n \r \t or \uXXXX; a high surrogate escape must be
 *     followed immediately by a low surrogate escape, and a
 *     lone low surrogate is refused.  No raw control bytes.
 *   number: JSON form -?(0|[1-9][0-9]*)(\.[0-9]+)?
 *     ([eE][+-]?[0-9]+)?, except -0 is refused as a second
 *     spelling of zero.  No leading zeros, plus sign, bare
 *     fraction point, or empty exponent.
 * Bytes >= 0x80 inside strings are opaque here: UTF-8
 * validity is another gate's job, not re-decided.  No
 * trailing commas, single quotes, unquoted keys, comments,
 * top-level scalars/arrays, or trailing junk.
 *
 *   jsonl_check(in, in_len, expected_records, out_records):
 *     1 with *out_records == expected_records on a strict
 *     buffer.  -1, *out_records untouched, on NULL in/out,
 *     in_len == 0, expected_records outside 1..1024, a wrong
 *     record count, or any grammar breach above.
 *   jsonl_record_span(in, in_len, expected_records, index,
 *                     out_off, out_len):
 *     1 with the raw byte span of record index (0-based, LF
 *     excluded) after the whole buffer passes jsonl_check.
 *     -1, outputs untouched, on any refusal, NULL outputs,
 *     or index >= expected_records.
 *   jsonl_record_key_count(...same..., index, out_keys):
 *     1 with the top-level key count of record index.  Same
 *     refusal contract.
 *
 * Witness: valid single/multi-record buffers incl. Bangla
 * bytes, nested containers, every escape class, a surrogate
 * pair and strict numbers; a rejection list covering every
 * breach class above, each with a sentinel proving the output
 * untouched; record spans and key counts byte-exact; and a
 * sweep building 1..16 records, accepted at their own count
 * and refused at count-1 and count+1.
 *
 * Hand-written C11, no dependencies, no allocation.  JSON is
 * a published format, prior technique: infrastructure only,
 * no novelty claim (Condition 8), no AGI claim.  Limit:
 * shape only -- it does not prove field text is correct
 * Bangla or English, valid UTF-8, or semantically labelled.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define JSONL_MAX_RECORDS 1024u
#define JSONL_MAX_KEYS 32u
#define JSONL_MAX_DEPTH 8u

typedef struct {
    const char *in;
    size_t len;
    size_t pos;
} jsonl_parser;

static int jsonl_peek(const jsonl_parser *p)
{
    if (p->pos >= p->len) return -1;
    return (unsigned char)p->in[p->pos];
}

static int jsonl_hex4(jsonl_parser *p, unsigned *out)
{
    unsigned v = 0;
    size_t i;
    for (i = 0; i < 4u; i++) {
        int c = jsonl_peek(p);
        unsigned d;
        if (c >= '0' && c <= '9') d = (unsigned)(c - '0');
        else if (c >= 'a' && c <= 'f') d = (unsigned)(c - 'a') + 10u;
        else if (c >= 'A' && c <= 'F') d = (unsigned)(c - 'A') + 10u;
        else return -1;
        v = v * 16u + d;
        p->pos++;
    }
    *out = v;
    return 1;
}

/* Parse a string at pos (must be '"').  On success pos is
 * past the closing quote and, when span_off/span_len are
 * non-NULL, they receive the content span (quotes excluded).
 * Keys (is_key) must be non-empty unescaped printable ASCII
 * except '"' and '\'. */
static int jsonl_parse_string(jsonl_parser *p, int is_key,
                              size_t *span_off, size_t *span_len)
{
    size_t start;
    if (jsonl_peek(p) != '"') return -1;
    p->pos++;
    start = p->pos;
    for (;;) {
        int c = jsonl_peek(p);
        if (c < 0) return -1; /* unterminated */
        if (c == '"') {
            if (is_key && p->pos == start) return -1;
            if (span_off != NULL) *span_off = start;
            if (span_len != NULL) *span_len = p->pos - start;
            p->pos++;
            return 1;
        }
        if (c == '\\') {
            int e;
            if (is_key) return -1; /* keys are unescaped */
            p->pos++;
            e = jsonl_peek(p);
            if (e == '"' || e == '\\' || e == '/' || e == 'b' ||
                e == 'f' || e == 'n' || e == 'r' || e == 't') {
                p->pos++;
                continue;
            }
            if (e == 'u') {
                unsigned unit;
                p->pos++;
                if (jsonl_hex4(p, &unit) != 1) return -1;
                if (unit >= 0xD800u && unit <= 0xDBFFu) {
                    unsigned low;
                    /* High surrogate: low must follow. */
                    if (jsonl_peek(p) != '\\') return -1;
                    p->pos++;
                    if (jsonl_peek(p) != 'u') return -1;
                    p->pos++;
                    if (jsonl_hex4(p, &low) != 1) return -1;
                    if (low < 0xDC00u || low > 0xDFFFu) return -1;
                } else if (unit >= 0xDC00u && unit <= 0xDFFFu) {
                    return -1; /* lone low surrogate */
                }
                continue;
            }
            return -1; /* unknown escape */
        }
        if (c < 0x20 || c == 0x7f) return -1;
        if (is_key && c >= 0x80) return -1;
        p->pos++;
    }
}

static int jsonl_parse_number(jsonl_parser *p)
{
    int neg = 0;
    int c = jsonl_peek(p);
    if (c == '-') {
        neg = 1;
        p->pos++;
        c = jsonl_peek(p);
    }
    if (c == '0') {
        p->pos++;
        c = jsonl_peek(p);
        if (c >= '0' && c <= '9') return -1; /* leading zero */
        if (neg && c != '.' && c != 'e' && c != 'E') return -1;
        if (neg) return -1; /* -0 in any spelling */
    } else if (c >= '1' && c <= '9') {
        while (c >= '0' && c <= '9') {
            p->pos++;
            c = jsonl_peek(p);
        }
    } else {
        return -1;
    }
    if (jsonl_peek(p) == '.') {
        p->pos++;
        c = jsonl_peek(p);
        if (c < '0' || c > '9') return -1;
        while (c >= '0' && c <= '9') {
            p->pos++;
            c = jsonl_peek(p);
        }
    }
    c = jsonl_peek(p);
    if (c == 'e' || c == 'E') {
        p->pos++;
        c = jsonl_peek(p);
        if (c == '+' || c == '-') {
            p->pos++;
            c = jsonl_peek(p);
        }
        if (c < '0' || c > '9') return -1;
        while (c >= '0' && c <= '9') {
            p->pos++;
            c = jsonl_peek(p);
        }
    }
    return 1;
}

static int jsonl_parse_literal(jsonl_parser *p, const char *word)
{
    size_t n = strlen(word);
    if (p->len - p->pos < n) return -1;
    if (memcmp(p->in + p->pos, word, n) != 0) return -1;
    p->pos += n;
    return 1;
}

static int jsonl_parse_value(jsonl_parser *p, size_t depth);

/* Parse an object at pos.  top_level objects (records) must
 * be non-empty.  When out_keys is non-NULL it receives the
 * key count on success. */
static int jsonl_parse_object(jsonl_parser *p, size_t depth,
                              int top_level, size_t *out_keys)
{
    size_t key_off[JSONL_MAX_KEYS];
    size_t key_len[JSONL_MAX_KEYS];
    size_t keys = 0;

    if (depth > JSONL_MAX_DEPTH) return -1;
    if (jsonl_peek(p) != '{') return -1;
    p->pos++;
    if (jsonl_peek(p) == '}') {
        if (top_level) return -1; /* empty record */
        p->pos++;
        if (out_keys != NULL) *out_keys = 0;
        return 1;
    }
    for (;;) {
        size_t off = 0;
        size_t klen = 0;
        size_t i;
        if (keys >= JSONL_MAX_KEYS) return -1;
        if (jsonl_parse_string(p, 1, &off, &klen) != 1)
            return -1;
        for (i = 0; i < keys; i++) {
            if (key_len[i] == klen &&
                memcmp(p->in + key_off[i], p->in + off, klen) == 0)
                return -1; /* duplicate key would overwrite */
        }
        key_off[keys] = off;
        key_len[keys] = klen;
        keys++;
        if (jsonl_peek(p) != ':') return -1;
        p->pos++;
        if (jsonl_parse_value(p, depth + 1u) != 1) return -1;
        if (jsonl_peek(p) == ',') {
            p->pos++;
            continue; /* next key must follow: no trailing , */
        }
        if (jsonl_peek(p) == '}') {
            p->pos++;
            break;
        }
        return -1;
    }
    if (out_keys != NULL) *out_keys = keys;
    return 1;
}

static int jsonl_parse_array(jsonl_parser *p, size_t depth)
{
    if (depth > JSONL_MAX_DEPTH) return -1;
    if (jsonl_peek(p) != '[') return -1;
    p->pos++;
    if (jsonl_peek(p) == ']') {
        p->pos++;
        return 1;
    }
    for (;;) {
        if (jsonl_parse_value(p, depth + 1u) != 1) return -1;
        if (jsonl_peek(p) == ',') {
            p->pos++;
            continue; /* next value must follow */
        }
        if (jsonl_peek(p) == ']') {
            p->pos++;
            return 1;
        }
        return -1;
    }
}

static int jsonl_parse_value(jsonl_parser *p, size_t depth)
{
    int c = jsonl_peek(p);
    if (c == '{') return jsonl_parse_object(p, depth, 0, NULL);
    if (c == '[') return jsonl_parse_array(p, depth);
    if (c == '"') return jsonl_parse_string(p, 0, NULL, NULL);
    if (c == 't') return jsonl_parse_literal(p, "true");
    if (c == 'f') return jsonl_parse_literal(p, "false");
    if (c == 'n') return jsonl_parse_literal(p, "null");
    if (c == '-' || (c >= '0' && c <= '9'))
        return jsonl_parse_number(p);
    return -1;
}

/* Walk the whole buffer.  When want_index is not (size_t)-1,
 * record that record's span/key count into the outputs (only
 * written once the whole buffer is known strict, by the
 * caller re-walking; here they are collected locally). */
static int jsonl_walk(const char *in, size_t in_len,
                      size_t *out_records, size_t want_index,
                      size_t *want_off, size_t *want_len,
                      size_t *want_keys)
{
    jsonl_parser p;
    size_t records = 0;
    size_t found_off = 0;
    size_t found_len = 0;
    size_t found_keys = 0;

    p.in = in;
    p.len = in_len;
    p.pos = 0;
    if (in_len == 0) return -1;
    while (p.pos < p.len) {
        size_t rec_start = p.pos;
        size_t keys = 0;
        if (jsonl_parse_object(&p, 1u, 1, &keys) != 1)
            return -1;
        if (records == want_index) {
            found_off = rec_start;
            found_len = p.pos - rec_start;
            found_keys = keys;
        }
        records++;
        if (jsonl_peek(&p) != '\n') return -1;
        p.pos++; /* exactly one LF ends the record */
    }
    if (records == 0) return -1;
    if (want_index != (size_t)-1 && want_index >= records)
        return -1;
    *out_records = records;
    if (want_off != NULL) *want_off = found_off;
    if (want_len != NULL) *want_len = found_len;
    if (want_keys != NULL) *want_keys = found_keys;
    return 1;
}

static int jsonl_check(const char *in, size_t in_len,
                       size_t expected_records,
                       size_t *out_records)
{
    size_t records = 0;
    if (in == NULL || out_records == NULL) return -1;
    if (expected_records < 1u ||
        expected_records > JSONL_MAX_RECORDS)
        return -1;
    if (jsonl_walk(in, in_len, &records, (size_t)-1,
                   NULL, NULL, NULL) != 1)
        return -1;
    if (records != expected_records) return -1;
    *out_records = expected_records;
    return 1;
}

static int jsonl_record_lookup(const char *in, size_t in_len,
                               size_t expected_records,
                               size_t index, size_t *out_off,
                               size_t *out_len, size_t *out_keys)
{
    size_t records = 0;
    size_t off = 0;
    size_t len = 0;
    size_t keys = 0;
    if (in == NULL) return -1;
    if (index >= expected_records) return -1;
    if (jsonl_check(in, in_len, expected_records, &records) != 1)
        return -1;
    if (jsonl_walk(in, in_len, &records, index,
                   &off, &len, &keys) != 1)
        return -1;
    if (out_off != NULL) *out_off = off;
    if (out_len != NULL) *out_len = len;
    if (out_keys != NULL) *out_keys = keys;
    return 1;
}

static int jsonl_record_span(const char *in, size_t in_len,
                             size_t expected_records, size_t index,
                             size_t *out_off, size_t *out_len)
{
    if (out_off == NULL || out_len == NULL) return -1;
    return jsonl_record_lookup(in, in_len, expected_records,
                               index, out_off, out_len, NULL);
}

static int jsonl_record_key_count(const char *in, size_t in_len,
                                  size_t expected_records,
                                  size_t index, size_t *out_keys)
{
    if (out_keys == NULL) return -1;
    return jsonl_record_lookup(in, in_len, expected_records,
                               index, NULL, NULL, out_keys);
}

static int failures = 0;

static void expect_ok(const char *buf, size_t expected)
{
    size_t out = 999u;
    if (jsonl_check(buf, strlen(buf), expected, &out) != 1 ||
        out != expected) {
        printf("FAIL ok expected=%zu buf=[%s] out=%zu\n",
               expected, buf, out);
        failures++;
    }
}

static void expect_bad_len(const char *buf, size_t len,
                           size_t expected)
{
    size_t out = 999u;
    if (jsonl_check(buf, len, expected, &out) != -1 ||
        out != 999u) {
        printf("FAIL bad expected=%zu len=%zu out=%zu\n",
               expected, len, out);
        failures++;
    }
}

static void expect_bad(const char *buf, size_t expected)
{
    expect_bad_len(buf, strlen(buf), expected);
}

static void expect_record(const char *buf, size_t expected,
                          size_t index, const char *want,
                          size_t want_keys)
{
    size_t off = 999u;
    size_t len = 888u;
    size_t keys = 777u;
    size_t want_len = strlen(want);
    if (jsonl_record_span(buf, strlen(buf), expected, index,
                          &off, &len) != 1 ||
        len != want_len ||
        memcmp(buf + off, want, want_len) != 0) {
        printf("FAIL span index=%zu off=%zu len=%zu\n",
               index, off, len);
        failures++;
    }
    if (jsonl_record_key_count(buf, strlen(buf), expected,
                               index, &keys) != 1 ||
        keys != want_keys) {
        printf("FAIL keys index=%zu keys=%zu want=%zu\n",
               index, keys, want_keys);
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
    char buf[1024];
    size_t n;
    size_t i;

    /* Valid buffers: single, multi, nested, escapes. */
    expect_ok("{\"text\":\"hello\",\"lang\":\"en\"}\n", 1);
    expect_ok("{\"a\":1}\n{\"b\":2}\n{\"c\":3}\n", 3);
    expect_ok("{\"a\":[1,2.5,-3e+10,0,true,false,null]}\n", 1);
    expect_ok("{\"a\":{\"b\":{}},\"c\":[]}\n", 1);
    expect_ok("{\"s\":\"a b,c:d{e}[f]\"}\n", 1);
    expect_ok("{\"s\":\"\\\"\\\\\\/\\b\\f\\n\\r\\t\"}\n", 1);
    expect_ok("{\"s\":\"\\u0041\\u09ac\"}\n", 1);
    expect_ok("{\"s\":\"\\uD83D\\uDE00\"}\n", 1); /* pair */
    expect_ok("{\"n\":-12.5E-3}\n", 1);
    expect_ok("{\"a\":[[[[[[[1]]]]]]]}\n", 1); /* depth 8 */
    {
        int w = snprintf(buf, sizeof buf,
                         "{\"text\":\"%s\",\"lang\":\"bn\"}\n"
                         "{\"text\":\"hello\",\"lang\":\"en\"}\n",
                         bangla);
        if (w < 0 || (size_t)w >= sizeof buf) {
            printf("FAIL bangla fixture build\n");
            failures++;
        } else {
            expect_ok(buf, 2);
            expect_record(buf, 2, 1,
                          "{\"text\":\"hello\",\"lang\":\"en\"}",
                          2u);
        }
    }
    expect_record("{\"a\":1}\n{\"b\":2,\"c\":3}\n", 2, 0,
                  "{\"a\":1}", 1u);
    expect_record("{\"a\":1}\n{\"b\":2,\"c\":3}\n", 2, 1,
                  "{\"b\":2,\"c\":3}", 2u);

    /* Wrong record count, both directions. */
    expect_bad("{\"a\":1}\n", 2);
    expect_bad("{\"a\":1}\n{\"b\":2}\n", 1);
    expect_bad("{\"a\":1}\n{\"b\":2}\n", 3);

    /* Line discipline: empty, missing final LF, blank line,
     * CRLF, padding spaces, junk after the object. */
    expect_bad("", 1);
    expect_bad("{\"a\":1}", 1);
    expect_bad("{\"a\":1}\n\n{\"b\":2}\n", 2);
    expect_bad("\n{\"a\":1}\n", 1);
    expect_bad("{\"a\":1}\r\n", 1);
    expect_bad(" {\"a\":1}\n", 1);
    expect_bad("{\"a\":1} \n", 1);
    expect_bad("{\"a\": 1}\n", 1);  /* canonical: no spaces */
    expect_bad("{\"a\" :1}\n", 1);
    expect_bad("{\"a\":1,\"b\":2}extra\n", 1);
    expect_bad("{\"a\":1}{\"b\":2}\n", 1);

    /* Record shape: empty object, top-level array/scalar,
     * duplicate/empty/escaped keys, trailing commas, single
     * quotes, unquoted key, missing colon/comma. */
    expect_bad("{}\n", 1);
    expect_bad("[1,2]\n", 1);
    expect_bad("42\n", 1);
    expect_bad("\"text\"\n", 1);
    expect_bad("{\"a\":1,\"a\":2}\n", 1);
    expect_bad("{\"\":1}\n", 1);
    expect_bad("{\"\\u0061\":1}\n", 1);
    expect_bad("{\"a\":1,}\n", 1);
    expect_bad("{\"a\":[1,]}\n", 1);
    expect_bad("{'a':1}\n", 1);
    expect_bad("{a:1}\n", 1);
    expect_bad("{\"a\" 1}\n", 1);
    expect_bad("{\"a\":1 \"b\":2}\n", 1);
    expect_bad("{\"a\":[[[[[[[[1]]]]]]]]}\n", 1); /* depth 9 */

    /* Numbers and literals, near-misses. */
    expect_bad("{\"a\":01}\n", 1);
    expect_bad("{\"a\":-0}\n", 1);
    expect_bad("{\"a\":-0.5}\n", 1);
    expect_bad("{\"a\":+1}\n", 1);
    expect_bad("{\"a\":.5}\n", 1);
    expect_bad("{\"a\":1.}\n", 1);
    expect_bad("{\"a\":1e}\n", 1);
    expect_bad("{\"a\":1e+}\n", 1);
    expect_bad("{\"a\":NaN}\n", 1);
    expect_bad("{\"a\":True}\n", 1);
    expect_bad("{\"a\":nul}\n", 1);
    expect_bad("{\"a\":truex}\n", 1);

    /* Strings: unterminated, bad escapes, surrogates,
     * raw control/DEL/NUL bytes. */
    expect_bad("{\"a\":\"unterminated}\n", 1);
    expect_bad("{\"a\":\"bad\\xescape\"}\n", 1);
    expect_bad("{\"a\":\"\\u00G0\"}\n", 1);
    expect_bad("{\"a\":\"\\uD83D\"}\n", 1);       /* lone high */
    expect_bad("{\"a\":\"\\uDE00\"}\n", 1);       /* lone low */
    expect_bad("{\"a\":\"\\uD83D\\u0041\"}\n", 1);
    expect_bad("{\"a\":\"tab\there\"}\n", 1);
    expect_bad("{\"a\":\"del\x7f\"}\n", 1);
    expect_bad_len("{\"a\":\"x\0y\"}\n", 12u, 1);

    /* Expected-count bounds and NULLs, outputs untouched. */
    expect_bad("{\"a\":1}\n", 0);
    expect_bad("{\"a\":1}\n", JSONL_MAX_RECORDS + 1u);
    {
        size_t out = 999u;
        if (jsonl_check(NULL, 1, 1, &out) != -1 || out != 999u)
            failures++;
        if (jsonl_check("{\"a\":1}\n", 8, 1, NULL) != -1)
            failures++;
    }

    /* Span/key refusals leave outputs untouched. */
    {
        size_t off = 999u;
        size_t len = 888u;
        size_t keys = 777u;
        const char *two = "{\"a\":1}\n{\"b\":2}\n";
        if (jsonl_record_span(two, strlen(two), 2, 2,
                              &off, &len) != -1 ||
            off != 999u || len != 888u)
            failures++;
        if (jsonl_record_span("{\"a\":1}\n", 8, 2, 0,
                              &off, &len) != -1 ||
            off != 999u || len != 888u)
            failures++;
        if (jsonl_record_span(two, strlen(two), 2, 0,
                              NULL, &len) != -1 ||
            len != 888u)
            failures++;
        if (jsonl_record_key_count(two, strlen(two), 2, 5,
                                   &keys) != -1 ||
            keys != 777u)
            failures++;
        if (jsonl_record_key_count(two, strlen(two), 2, 0,
                                   NULL) != -1)
            failures++;
    }

    /* Sweep: buffers of 1..16 records pass only at their
     * own count. */
    for (n = 1; n <= 16u; n++) {
        size_t pos = 0;
        int bad_build = 0;
        for (i = 0; i < n; i++) {
            int w = snprintf(buf + pos, sizeof buf - pos,
                             "{\"i\":%zu}\n", i);
            if (w < 0 || (size_t)w >= sizeof buf - pos) {
                printf("FAIL sweep build n=%zu\n", n);
                failures++;
                bad_build = 1;
                break;
            }
            pos += (size_t)w;
        }
        if (bad_build) continue;
        expect_ok(buf, n);
        expect_bad(buf, n + 1u);
        if (n > 1u) expect_bad(buf, n - 1u);
    }

    if (failures != 0) {
        printf("json_lines_strict_data32: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("json_lines_strict_data32: ok\n");
    return 0;
}
