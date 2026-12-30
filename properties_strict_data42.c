/* properties_strict_data42.c -- strict canonical
 * .properties guard (data-42).
 *
 * Owner approved whole-team push 2026-12-30; opinion
 * and claim posted in agi-lab before push, batch
 * forbidden, own slice only.  No local build/test,
 * CI is judge.  Clone content was flagged, so this
 * lands via the GitHub API.  No Bangla data is added
 * in this slice (nothing unreviewed added) and no
 * Wikipedia or other external material is used;
 * every witness below is own-written synthetic text.
 *
 * Distinct from data-41 gitignore (ignore patterns),
 * data-35 dotenv (shell-style assignments), data-33
 * ini (sections) and data-34 toml (typed tables):
 * this is the Java-style key=value properties list,
 * whose real format also allows ':' and whitespace
 * separators, backslash escapes, \uXXXX sequences,
 * line continuation and duplicate keys (last wins).
 * Everything narrower here is this guard's canonical
 * rule, documented as such, not claimed as a Java
 * rule: exactly one '=' separator, keys sorted
 * ascending and unique, no escapes or continuation
 * at all, so a value is always its literal bytes.
 *
 * Grammar: non-empty, every line LF-terminated incl.
 * last, no blank lines, no CR/tab, printable ASCII
 * only, no leading/trailing space, line <= 256
 * bytes, at most 256 entries, at least one entry.
 *   comment: ('#' | '!') ' ' + printable text (no
 *            trailing space), at most 128 bytes.
 *   entry:   key '=' value
 *   key:     1..64 bytes, first byte a letter, rest
 *            letters/digits/'.'/'_'/'-', no "..",
 *            last byte a letter or digit.  Keys are
 *            unique and strictly ascending bytewise
 *            across the whole buffer (comments do
 *            not reset the order).
 *   value:   1..128 bytes, printable ASCII, no
 *            backslash, no leading/trailing space;
 *            interior spaces, '=', ':', '#', '!' are
 *            literal value bytes.
 *
 *   properties_check(in,len,exp_entries,
 *                    exp_comments,out_entries,
 *                    out_comments):
 *     1 with outputs == expected on a strict buffer;
 *     -1, outputs untouched, on NULL, empty, expected
 *     out of bounds, count mismatch, or any breach.
 *   properties_get(in,len,key,out_off,out_len):
 *     1 after the whole buffer passes, with the span
 *     of the value for the exact key; -1, outputs
 *     untouched, otherwise or when absent.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define PROP_MAX_LINE 256
#define PROP_MAX_ENTRIES 256
#define PROP_MAX_KEY 64
#define PROP_MAX_VALUE 128
#define PROP_MAX_COMMENT 128

static int is_alpha(unsigned char c)
{
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

static int is_alnum(unsigned char c)
{
    return is_alpha(c) || (c >= '0' && c <= '9');
}

static int key_valid(const char *k, size_t n)
{
    size_t i;
    if (n == 0 || n > PROP_MAX_KEY)
        return 0;
    if (!is_alpha((unsigned char)k[0]))
        return 0;
    if (!is_alnum((unsigned char)k[n - 1]))
        return 0;
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)k[i];
        if (!is_alnum(c) && c != '.' && c != '_' && c != '-')
            return 0;
        if (c == '.' && i + 1 < n && k[i + 1] == '.')
            return 0;
    }
    return 1;
}

/* Parse and validate the whole buffer.  On success
 * returns 1 and stores counts; when want_key is not
 * NULL, also stores the value span for that key and
 * returns 1 only if the key is present.  On any
 * breach returns -1 and stores nothing. */
static int properties_parse(const char *in, size_t len,
                            const char *want_key,
                            size_t *out_entries,
                            size_t *out_comments,
                            size_t *out_off, size_t *out_len)
{
    size_t pos = 0, entries = 0, comments = 0;
    size_t found_off = 0, found_len = 0;
    int found = 0;
    char prev_key[PROP_MAX_KEY];
    size_t prev_key_len = 0;

    if (in == NULL || len == 0)
        return -1;
    if (in[len - 1] != '\n')
        return -1;

    while (pos < len) {
        size_t start = pos, line_len, i;
        while (pos < len && in[pos] != '\n')
            pos++;
        line_len = pos - start; /* excludes the LF */
        pos++;                  /* skip the LF */
        if (line_len == 0 || line_len > PROP_MAX_LINE)
            return -1;
        if (in[start] == ' ' || in[start + line_len - 1] == ' ')
            return -1;
        for (i = 0; i < line_len; i++) {
            unsigned char c = (unsigned char)in[start + i];
            if (c < 0x20 || c > 0x7e)
                return -1; /* CR, tab, DEL, non-ASCII */
        }

        if (in[start] == '#' || in[start] == '!') {
            if (line_len > PROP_MAX_COMMENT)
                return -1;
            if (line_len < 3 || in[start + 1] != ' ')
                return -1;
            comments++;
            continue;
        }

        /* Entry: first '=' splits key from value. */
        {
            size_t eq = line_len, key_len, val_off, val_len;
            for (i = 0; i < line_len; i++) {
                if (in[start + i] == '=') {
                    eq = i;
                    break;
                }
            }
            if (eq == line_len)
                return -1; /* no separator (':'/space form) */
            key_len = eq;
            val_off = start + eq + 1;
            val_len = line_len - eq - 1;
            if (!key_valid(in + start, key_len))
                return -1;
            if (val_len == 0 || val_len > PROP_MAX_VALUE)
                return -1;
            if (in[val_off] == ' ' ||
                in[val_off + val_len - 1] == ' ')
                return -1;
            for (i = 0; i < val_len; i++) {
                if (in[val_off + i] == '\\')
                    return -1; /* no escapes/continuation */
            }
            /* Keys strictly ascending bytewise: this one
             * rule refuses both duplicates and disorder. */
            if (entries > 0) {
                size_t m = key_len < prev_key_len
                               ? key_len
                               : prev_key_len;
                int cmp = memcmp(prev_key, in + start, m);
                if (cmp > 0)
                    return -1;
                if (cmp == 0 && prev_key_len >= key_len)
                    return -1; /* duplicate or prefix-after */
            }
            memcpy(prev_key, in + start, key_len);
            prev_key_len = key_len;
            entries++;
            if (entries > PROP_MAX_ENTRIES)
                return -1;
            if (want_key != NULL && !found &&
                strlen(want_key) == key_len &&
                memcmp(in + start, want_key, key_len) == 0) {
                found = 1;
                found_off = val_off;
                found_len = val_len;
            }
        }
    }

    if (entries == 0)
        return -1;
    if (want_key != NULL && !found)
        return -1;
    if (out_entries != NULL)
        *out_entries = entries;
    if (out_comments != NULL)
        *out_comments = comments;
    if (want_key != NULL) {
        *out_off = found_off;
        *out_len = found_len;
    }
    return 1;
}

static int properties_check(const char *in, size_t len,
                            size_t exp_entries,
                            size_t exp_comments,
                            size_t *out_entries,
                            size_t *out_comments)
{
    size_t entries = 0, comments = 0;
    if (out_entries == NULL || out_comments == NULL)
        return -1;
    if (exp_entries == 0 || exp_entries > PROP_MAX_ENTRIES)
        return -1;
    if (properties_parse(in, len, NULL, &entries, &comments,
                         NULL, NULL) != 1)
        return -1;
    if (entries != exp_entries || comments != exp_comments)
        return -1;
    *out_entries = entries;
    *out_comments = comments;
    return 1;
}

static int properties_get(const char *in, size_t len,
                          const char *key,
                          size_t *out_off, size_t *out_len)
{
    size_t off = 0, vlen = 0;
    if (key == NULL || out_off == NULL || out_len == NULL)
        return -1;
    if (!key_valid(key, strlen(key)))
        return -1;
    if (properties_parse(in, len, key, NULL, NULL,
                         &off, &vlen) != 1)
        return -1;
    *out_off = off;
    *out_len = vlen;
    return 1;
}

static int failures = 0;

static void expect_check(const char *name, const char *buf,
                         size_t exp_entries,
                         size_t exp_comments, int want)
{
    size_t e = 777, c = 888;
    int got = properties_check(buf, buf ? strlen(buf) : 0,
                               exp_entries, exp_comments,
                               &e, &c);
    if (got != want) {
        printf("FAIL %s: check got %d want %d\n", name, got,
               want);
        failures++;
        return;
    }
    if (want == 1 && (e != exp_entries || c != exp_comments)) {
        printf("FAIL %s: counts %zu/%zu want %zu/%zu\n", name,
               e, c, exp_entries, exp_comments);
        failures++;
    }
    if (want == -1 && (e != 777 || c != 888)) {
        printf("FAIL %s: outputs touched on refusal\n", name);
        failures++;
    }
}

static void expect_get(const char *name, const char *buf,
                       const char *key, const char *want_val)
{
    size_t off = 777, vlen = 888;
    int got = properties_get(buf, strlen(buf), key, &off,
                             &vlen);
    if (want_val == NULL) {
        if (got != -1 || off != 777 || vlen != 888) {
            printf("FAIL %s: get got %d want -1 untouched\n",
                   name, got);
            failures++;
        }
        return;
    }
    if (got != 1 || vlen != strlen(want_val) ||
        memcmp(buf + off, want_val, vlen) != 0) {
        printf("FAIL %s: get span mismatch\n", name);
        failures++;
    }
}

int main(void)
{
    static const char good[] =
        "# own-written synthetic properties\n"
        "app.name=Micro Text\n"
        "app.version=0.1\n"
        "! bang comment is also a comment\n"
        "greeting.en=Hello = welcome # friend\n"
        "mode=canonical\n"
        "z.last=final:value\n";

    expect_check("good", good, 5, 2, 1);
    expect_check("good-count-mismatch", good, 4, 2, -1);
    expect_check("good-comment-mismatch", good, 5, 1, -1);
    expect_check("single", "a=1\n", 1, 0, 1);
    expect_check("prefix-keys-ascending", "app=1\napp.name=2\n",
                 2, 0, 1);
    expect_check("value-spaces-inside", "k=two words here\n",
                 1, 0, 1);

    expect_get("get-name", good, "app.name", "Micro Text");
    expect_get("get-greeting", good, "greeting.en",
               "Hello = welcome # friend");
    expect_get("get-last", good, "z.last", "final:value");
    expect_get("get-absent", good, "app.missing", NULL);
    expect_get("get-prefix-not-key", good, "app", NULL);
    expect_get("get-bad-key", good, "9bad", NULL);
    expect_get("get-empty-key", good, "", NULL);

    /* Refusals: shape and separators. */
    expect_check("null", NULL, 1, 0, -1);
    expect_check("empty", "", 1, 0, -1);
    expect_check("no-final-lf", "a=1", 1, 0, -1);
    expect_check("crlf", "a=1\r\n", 1, 0, -1);
    expect_check("blank-line", "a=1\n\nb=2\n", 2, 0, -1);
    expect_check("leading-space", " a=1\n", 1, 0, -1);
    expect_check("trailing-space", "a=1 \n", 1, 0, -1);
    expect_check("tab", "a\t=1\n", 1, 0, -1);
    expect_check("colon-separator", "a:1\n", 1, 0, -1);
    expect_check("space-separator", "a 1\n", 1, 0, -1);
    expect_check("space-around-eq", "a =1\n", 1, 0, -1);
    expect_check("space-after-eq", "a= 1\n", 1, 0, -1);
    expect_check("empty-value", "a=\n", 1, 0, -1);
    expect_check("empty-key", "=1\n", 1, 0, -1);
    expect_check("comment-only", "# nothing else\n", 1, 1, -1);
    expect_check("comment-no-space", "#tight\na=1\n", 1, 1, -1);
    expect_check("comment-bare-hash", "#\na=1\n", 1, 1, -1);

    /* Refusals: keys, order, duplicates. */
    expect_check("digit-first-key", "9a=1\n", 1, 0, -1);
    expect_check("dot-first-key", ".a=1\n", 1, 0, -1);
    expect_check("dot-last-key", "a.=1\n", 1, 0, -1);
    expect_check("double-dot-key", "a..b=1\n", 1, 0, -1);
    expect_check("slash-key", "a/b=1\n", 1, 0, -1);
    expect_check("duplicate-key", "a=1\na=2\n", 2, 0, -1);
    expect_check("unsorted", "b=1\na=2\n", 2, 0, -1);
    expect_check("prefix-after-longer", "app.name=1\napp=2\n",
                 2, 0, -1);
    expect_check("comment-keeps-order",
                 "b=1\n# mid\na=2\n", 2, 1, -1);
    expect_check("case-order-bytewise", "a=1\nB=2\n", 2, 0, -1);

    /* Refusals: escapes and non-ASCII bytes. */
    expect_check("unicode-escape", "a=caf\\u00e9\n", 1, 0, -1);
    expect_check("newline-escape", "a=one\\ntwo\n", 1, 0, -1);
    expect_check("continuation", "a=one\\\ntwo\n", 1, 0, -1);
    expect_check("raw-non-ascii", "a=caf\xc3\xa9\n", 1, 0, -1);
    expect_check("del-byte", "a=1\x7f\n", 1, 0, -1);

    /* Expected-count bounds are refused, not clamped. */
    expect_check("exp-zero", good, 0, 2, -1);
    expect_check("exp-too-big", good, PROP_MAX_ENTRIES + 1, 2,
                 -1);

    if (failures != 0) {
        printf("properties_strict_data42: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("properties_strict_data42: all checks passed\n");
    return 0;
}
