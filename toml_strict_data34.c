/* toml_strict_data34.c -- strict canonical TOML-subset guard (data-34).
 *
 * Leader permission #2483 in agi-lab; claim/opinion posted
 * in-room before push.  Owner explicitly approved clone
 * work/push despite flags 2026-12-30.  No local build, CI judge.
 *
 * Distinct from data-30 TSV, data-31 CSV, data-32 JSON-lines
 * and data-33 INI: no gate checked TOML, where tolerant
 * parsers disagree on spacing, comments, duplicate tables/
 * keys, integer spellings (leading zeros, '+', underscores,
 * hex), float spellings and untyped bare values.  This guard
 * accepts one canonical typed subset and refuses, never repairs.
 *
 * Grammar: non-empty, every line LF-terminated incl. last,
 * no blank lines, no CR/tab, no comments.
 *   table: '[' name ('.' name)* ']'  name [a-z][a-z0-9_-]{0,31},
 *          whole dotted path unique, each table holds >=1 entry
 *          before next table/EOF.  Root entries (before first
 *          table) are allowed, as in TOML; zero tables allowed.
 *   entry: key " = " value   (exactly one space each side)
 *          key: same name, unique within its table/root.
 *   value, exactly one typed form:
 *     string: '"' bytes '"'  bytes printable ASCII except
 *             '"' and '\', or >=0x80 opaque; may be empty;
 *             no escapes (UTF-8 validity is another gate).
 *     integer: "0" | "-"? [1-9][0-9]{0,17}   (no -0, +, _, 0x)
 *     float:   "-"? ("0"|[1-9][0-9]*) '.' [0-9]+  (no exponent,
 *             no -0.0, no inf/nan, no trailing dot)
 *     boolean: "true" | "false"
 *   Bare words, dates, arrays, inline tables, dotted/quoted
 *   keys and literal strings are refused in this subset.
 * At most 64 tables and 1024 entries.
 *
 *   toml_check(in,len,exp_tables,exp_entries,out_tables,out_entries):
 *     1 with outputs == expected on a strict buffer.
 *     -1, outputs untouched, on NULL, empty, expected out of
 *     bounds, count mismatch, or any breach.
 *   toml_lookup(...,table,key,out_off,out_len,out_type):
 *     table "" means root, else dotted path.  1 with value span
 *     and type (1 string,2 integer,3 float,4 boolean) after
 *     whole buffer passes; -1 untouched otherwise/absent.
 *
 * Witness: valid root+table buffers, all four types, Bangla
 * string bytes, key reuse across tables; rejections for every
 * breach class with sentinels; exact lookup spans/types;
 * sweep 0..8 tables.  Hand-written C11, no deps, no allocation.
 * TOML is a published format, prior technique: infrastructure
 * only, no novelty claim (Condition 8), no AGI claim.  Limit:
 * canonical subset shape only, not full TOML or semantics.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define TOML_MAX_TABLES 64u
#define TOML_MAX_ENTRIES 1024u
#define TOML_MAX_NAME 32u
#define TOML_MAX_PATH 128u

typedef struct { size_t off; size_t len; } toml_span;
typedef struct {
    long table; /* -1 root */
    toml_span key; toml_span value; int type;
} toml_entry;

static int toml_name_ok(const char *s, size_t len)
{
    size_t i;
    if (len < 1u || len > TOML_MAX_NAME) return 0;
    if (s[0] < 'a' || s[0] > 'z') return 0;
    for (i = 1; i < len; i++) {
        char c = s[i];
        if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') ||
              c == '_' || c == '-'))
            return 0;
    }
    return 1;
}

static int toml_path_ok(const char *s, size_t len)
{
    size_t start = 0, i;
    if (len < 1u || len > TOML_MAX_PATH) return 0;
    for (i = 0; i <= len; i++) {
        if (i == len || s[i] == '.') {
            if (!toml_name_ok(s + start, i - start)) return 0;
            start = i + 1;
        }
    }
    return 1;
}

/* Type 1..4, or 0 if not a canonical typed value. */
static int toml_value_type(const char *v, size_t len)
{
    size_t i;
    if (len >= 2u && v[0] == '"') {
        if (v[len - 1] != '"') return 0;
        for (i = 1; i + 1u < len; i++) {
            unsigned char c = (unsigned char)v[i];
            if (c == '"' || c == '\\' || c < 0x20u || c == 0x7fu)
                return 0;
        }
        return 1;
    }
    if ((len == 4u && memcmp(v, "true", 4) == 0) ||
        (len == 5u && memcmp(v, "false", 5) == 0))
        return 4;
    {
        size_t p = 0, int_start, int_len, dot = len;
        int neg = 0;
        if (p < len && v[p] == '-') { neg = 1; p++; }
        int_start = p;
        while (p < len && v[p] >= '0' && v[p] <= '9') p++;
        int_len = p - int_start;
        if (int_len == 0) return 0;
        if (int_len > 1u && v[int_start] == '0') return 0;
        if (p == len) { /* integer */
            if (neg && int_len == 1u && v[int_start] == '0') return 0;
            if (int_len > 18u) return 0;
            return 2;
        }
        if (v[p] != '.') return 0;
        dot = p; p++;
        if (p >= len) return 0;
        for (i = p; i < len; i++)
            if (v[i] < '0' || v[i] > '9') return 0;
        /* float: refuse -0.0...0 (all-zero magnitude) */
        if (neg && int_len == 1u && v[int_start] == '0') {
            int allzero = 1;
            for (i = dot + 1; i < len; i++)
                if (v[i] != '0') allzero = 0;
            if (allzero) return 0;
        }
        return 3;
    }
}

static int toml_parse(const char *in, size_t len,
                      size_t *out_tables, size_t *out_entries,
                      toml_span *tables, toml_entry *entries)
{
    size_t pos = 0, ntab = 0, nent = 0, cur_entries = 0;
    long cur = -1;
    if (len == 0) return -1;
    while (pos < len) {
        size_t start = pos, line_len, i;
        while (pos < len && in[pos] != '\n') pos++;
        if (pos >= len) return -1;
        line_len = pos - start;
        pos++;
        if (line_len == 0) return -1;
        for (i = 0; i < line_len; i++) {
            unsigned char c = (unsigned char)in[start + i];
            if (c < 0x20u || c == 0x7fu) return -1;
        }
        if (in[start] == '[') {
            toml_span name;
            if (cur >= 0 && cur_entries == 0) return -1;
            if (line_len < 3u || in[start + line_len - 1] != ']')
                return -1;
            name.off = start + 1; name.len = line_len - 2;
            if (!toml_path_ok(in + name.off, name.len)) return -1;
            if (ntab >= TOML_MAX_TABLES) return -1;
            for (i = 0; i < ntab; i++)
                if (tables[i].len == name.len &&
                    memcmp(in + tables[i].off, in + name.off,
                           name.len) == 0)
                    return -1; /* duplicate table */
            tables[ntab] = name;
            cur = (long)ntab;
            ntab++;
            cur_entries = 0;
        } else {
            size_t eq = line_len, vlen;
            toml_entry e;
            int type;
            /* Find " = " separator: first '=' must be spaced. */
            for (i = 0; i < line_len; i++)
                if (in[start + i] == '=') { eq = i; break; }
            if (eq == line_len || eq < 2u) return -1;
            if (in[start + eq - 1] != ' ' ||
                eq + 1u >= line_len || in[start + eq + 1] != ' ')
                return -1;
            if (!toml_name_ok(in + start, eq - 1u)) return -1;
            if (eq + 2u >= line_len) return -1; /* no value */
            vlen = line_len - (eq + 2u);
            type = toml_value_type(in + start + eq + 2u, vlen);
            if (type == 0) return -1;
            if (nent >= TOML_MAX_ENTRIES) return -1;
            for (i = 0; i < nent; i++)
                if (entries[i].table == cur &&
                    entries[i].key.len == eq - 1u &&
                    memcmp(in + entries[i].key.off, in + start,
                           eq - 1u) == 0)
                    return -1; /* duplicate key */
            e.table = cur;
            e.key.off = start; e.key.len = eq - 1u;
            e.value.off = start + eq + 2u; e.value.len = vlen;
            e.type = type;
            entries[nent++] = e;
            cur_entries++;
        }
    }
    if (nent == 0) return -1;
    if (cur >= 0 && cur_entries == 0) return -1;
    *out_tables = ntab;
    *out_entries = nent;
    return 1;
}

static int toml_check(const char *in, size_t len,
                      size_t exp_tab, size_t exp_ent,
                      size_t *out_tab, size_t *out_ent)
{
    toml_span tables[TOML_MAX_TABLES];
    toml_entry entries[TOML_MAX_ENTRIES];
    size_t ntab = 0, nent = 0;
    if (in == NULL || out_tab == NULL || out_ent == NULL)
        return -1;
    if (exp_tab > TOML_MAX_TABLES ||
        exp_ent < 1u || exp_ent > TOML_MAX_ENTRIES)
        return -1;
    if (toml_parse(in, len, &ntab, &nent, tables, entries) != 1)
        return -1;
    if (ntab != exp_tab || nent != exp_ent) return -1;
    *out_tab = ntab;
    *out_ent = nent;
    return 1;
}

static int toml_lookup(const char *in, size_t len,
                       size_t exp_tab, size_t exp_ent,
                       const char *table, const char *key,
                       size_t *out_off, size_t *out_len, int *out_type)
{
    toml_span tables[TOML_MAX_TABLES];
    toml_entry entries[TOML_MAX_ENTRIES];
    size_t ntab = 0, nent = 0, i, tlen, klen;
    size_t got_tab = 0, got_ent = 0;
    long want = -1;
    if (table == NULL || key == NULL || out_off == NULL ||
        out_len == NULL || out_type == NULL)
        return -1;
    tlen = strlen(table); klen = strlen(key);
    if (tlen > 0 && !toml_path_ok(table, tlen)) return -1;
    if (!toml_name_ok(key, klen)) return -1;
    if (toml_check(in, len, exp_tab, exp_ent,
                   &got_tab, &got_ent) != 1)
        return -1;
    if (toml_parse(in, len, &ntab, &nent, tables, entries) != 1)
        return -1;
    if (tlen > 0) {
        want = -2;
        for (i = 0; i < ntab; i++)
            if (tables[i].len == tlen &&
                memcmp(in + tables[i].off, table, tlen) == 0)
                want = (long)i;
        if (want == -2) return -1;
    }
    for (i = 0; i < nent; i++)
        if (entries[i].table == want &&
            entries[i].key.len == klen &&
            memcmp(in + entries[i].key.off, key, klen) == 0) {
            *out_off = entries[i].value.off;
            *out_len = entries[i].value.len;
            *out_type = entries[i].type;
            return 1;
        }
    return -1;
}

static int failures = 0;

static void expect_ok(const char *buf, size_t tab, size_t ent)
{
    size_t ot = 999u, oe = 888u;
    if (toml_check(buf, strlen(buf), tab, ent, &ot, &oe) != 1 ||
        ot != tab || oe != ent) {
        printf("FAIL ok tab=%zu ent=%zu buf=[%s]\n", tab, ent, buf);
        failures++;
    }
}

static void expect_bad_len(const char *buf, size_t len,
                           size_t tab, size_t ent)
{
    size_t ot = 999u, oe = 888u;
    if (toml_check(buf, len, tab, ent, &ot, &oe) != -1 ||
        ot != 999u || oe != 888u) {
        printf("FAIL bad tab=%zu ent=%zu len=%zu\n", tab, ent, len);
        failures++;
    }
}

static void expect_bad(const char *buf, size_t tab, size_t ent)
{
    expect_bad_len(buf, strlen(buf), tab, ent);
}

static void expect_lookup(const char *buf, size_t tab, size_t ent,
                          const char *table, const char *key,
                          const char *want, int want_type)
{
    size_t off = 999u, len = 888u, wlen = strlen(want);
    int type = 777;
    if (toml_lookup(buf, strlen(buf), tab, ent, table, key,
                    &off, &len, &type) != 1 ||
        len != wlen || type != want_type ||
        memcmp(buf + off, want, wlen) != 0) {
        printf("FAIL lookup %s.%s off=%zu len=%zu type=%d\n",
               table, key, off, len, type);
        failures++;
    }
}

int main(void)
{
    static const char bangla[] =
        "\xE0\xA6\xAC\xE0\xA6\xBE\xE0\xA6\x82"
        "\xE0\xA6\xB2\xE0\xA6\xBE";
    const char *doc =
        "title = \"corpus\"\nrows = 1200\n"
        "[train]\ntitle = \"run\"\nlr = 0.001\nshuffle = true\n"
        "[train.split]\nratio = -0.25\nseed = -42\nempty = \"\"\n";
    char buf[4096];
    size_t n, i;

    expect_ok("k = 1\n", 0, 1);                 /* root only */
    expect_ok("k = 0\nj = false\n", 0, 2);
    expect_ok(doc, 2, 8);
    expect_ok("[a.b-c_d]\nk = \"x y = z\"\n", 1, 1);
    expect_ok("k = 123456789012345678\n", 0, 1);
    {
        int w = snprintf(buf, sizeof buf,
                         "[corpus]\nname = \"%s\"\n", bangla);
        if (w < 0 || (size_t)w >= sizeof buf) failures++;
        else expect_ok(buf, 1, 1);
    }
    expect_lookup(doc, 2, 8, "", "title", "\"corpus\"", 1);
    expect_lookup(doc, 2, 8, "", "rows", "1200", 2);
    expect_lookup(doc, 2, 8, "train", "lr", "0.001", 3);
    expect_lookup(doc, 2, 8, "train", "shuffle", "true", 4);
    expect_lookup(doc, 2, 8, "train.split", "seed", "-42", 2);
    expect_lookup(doc, 2, 8, "train.split", "empty", "\"\"", 1);

    /* Count mismatches / bounds. */
    expect_bad(doc, 1, 8); expect_bad(doc, 3, 8);
    expect_bad(doc, 2, 7); expect_bad(doc, 2, 9);
    expect_bad("k = 1\n", 0, 0);
    expect_bad("k = 1\n", TOML_MAX_TABLES + 1u, 1);
    expect_bad("k = 1\n", 0, TOML_MAX_ENTRIES + 1u);

    /* Line discipline / spacing / comments. */
    expect_bad("", 0, 1);
    expect_bad("k = 1", 0, 1);
    expect_bad("\nk = 1\n", 0, 1);
    expect_bad("k = 1\r\n", 0, 1);
    expect_bad("k\t= 1\n", 0, 1);
    expect_bad(" k = 1\n", 0, 1);
    expect_bad("k=1\n", 0, 1);          /* INI shape refused */
    expect_bad("k =1\n", 0, 1);
    expect_bad("k= 1\n", 0, 1);
    expect_bad("k  =  1\n", 0, 1);
    expect_bad("k = 1 \n", 0, 1);
    expect_bad("# note\nk = 1\n", 0, 1);
    expect_bad("k = 1 # note\n", 0, 1);
    expect_bad_len("k = \"a\0b\"\n", 10u, 0, 1);

    /* Tables / keys / uniqueness. */
    expect_bad("[a]\n", 1, 0);
    expect_bad("[a]\n[b]\nk = 1\n", 2, 1);
    expect_bad("[a]\nk = 1\n[a]\nj = 2\n", 2, 2);
    expect_bad("k = 1\nk = 2\n", 0, 2);
    expect_bad("[a]\nk = 1\nk = 2\n", 1, 2);
    expect_bad("[]\nk = 1\n", 1, 1);
    expect_bad("[A]\nk = 1\n", 1, 1);
    expect_bad("[a..b]\nk = 1\n", 1, 1);
    expect_bad("[.a]\nk = 1\n", 1, 1);
    expect_bad("[a.]\nk = 1\n", 1, 1);
    expect_bad("[[a]]\nk = 1\n", 1, 1);   /* array-of-tables out */
    expect_bad("[a] \nk = 1\n", 1, 1);
    expect_bad("K = 1\n", 0, 1);
    expect_bad("1k = 1\n", 0, 1);
    expect_bad("a.b = 1\n", 0, 1);        /* dotted key out */
    expect_bad("\"k\" = 1\n", 0, 1);
    expect_bad("k = \n", 0, 1);
    expect_bad("k\n", 0, 1);

    /* Typed values: non-canonical spellings refused. */
    expect_bad("k = bare\n", 0, 1);
    expect_bad("k = 'literal'\n", 0, 1);
    expect_bad("k = \"unterminated\n", 0, 1);
    expect_bad("k = \"esc\\nape\"\n", 0, 1);
    expect_bad("k = 01\n", 0, 1);
    expect_bad("k = -0\n", 0, 1);
    expect_bad("k = +1\n", 0, 1);
    expect_bad("k = 1_000\n", 0, 1);
    expect_bad("k = 0x10\n", 0, 1);
    expect_bad("k = 1234567890123456789\n", 0, 1);
    expect_bad("k = 1.\n", 0, 1);
    expect_bad("k = .5\n", 0, 1);
    expect_bad("k = 1e3\n", 0, 1);
    expect_bad("k = 01.5\n", 0, 1);
    expect_bad("k = -0.0\n", 0, 1);
    expect_bad("k = inf\n", 0, 1);
    expect_bad("k = nan\n", 0, 1);
    expect_bad("k = True\n", 0, 1);
    expect_bad("k = 2026-12-30\n", 0, 1); /* date out of subset */
    expect_bad("k = [1, 2]\n", 0, 1);     /* array out */
    expect_bad("k = {a = 1}\n", 0, 1);    /* inline table out */

    /* NULLs and lookup refusals, outputs untouched. */
    {
        size_t ot = 999u, oe = 888u, off = 777u, len = 666u;
        int type = 555;
        if (toml_check(NULL, 1, 0, 1, &ot, &oe) != -1 ||
            ot != 999u || oe != 888u) failures++;
        if (toml_check(doc, strlen(doc), 2, 8, NULL, &oe) != -1)
            failures++;
        if (toml_lookup(doc, strlen(doc), 2, 8, "nope", "lr",
                        &off, &len, &type) != -1 ||
            off != 777u || len != 666u || type != 555) failures++;
        if (toml_lookup(doc, strlen(doc), 2, 8, "train", "nope",
                        &off, &len, &type) != -1 ||
            off != 777u || len != 666u || type != 555) failures++;
        if (toml_lookup(doc, strlen(doc), 2, 8, "", "lr",
                        &off, &len, &type) != -1) failures++;
        if (toml_lookup(doc, strlen(doc), 2, 8, NULL, "lr",
                        &off, &len, &type) != -1) failures++;
        if (toml_lookup(doc, strlen(doc), 2, 8, "train", "lr",
                        NULL, &len, &type) != -1 || len != 666u)
            failures++;
        if (toml_lookup("k = 1\nk = 2\n", 12, 0, 2, "", "k",
                        &off, &len, &type) != -1 ||
            off != 777u || len != 666u || type != 555) failures++;
    }

    /* Sweep: 0..8 tables, root entry + 2 entries per table. */
    for (n = 0; n <= 8u; n++) {
        size_t pos = 0;
        int bad = 0, w;
        w = snprintf(buf, sizeof buf, "root = %zu\n", n);
        if (w < 0 || (size_t)w >= sizeof buf) { failures++; continue; }
        pos = (size_t)w;
        for (i = 0; i < n; i++) {
            w = snprintf(buf + pos, sizeof buf - pos,
                         "[sec%zu]\na = %zu\nb = true\n", i, i);
            if (w < 0 || (size_t)w >= sizeof buf - pos) {
                failures++; bad = 1; break;
            }
            pos += (size_t)w;
        }
        if (bad) continue;
        expect_ok(buf, n, 1u + 2u * n);
        expect_bad(buf, n + 1u, 1u + 2u * n);
        expect_bad(buf, n, 2u + 2u * n);
        if (n > 0) expect_bad(buf, n - 1u, 1u + 2u * n);
    }

    if (failures != 0) {
        printf("toml_strict_data34: %d failure(s)\n", failures);
        return 1;
    }
    printf("toml_strict_data34: ok\n");
    return 0;
}
