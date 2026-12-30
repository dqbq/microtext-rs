/* dotenv_strict_data35.c -- strict canonical dotenv guard (data-35).
 *
 * Leader permission in agi-lab; claim posted in-room before
 * push.  Owner explicitly approved clone work/push despite
 * flags 2026-12-30.  No local build, CI judge.
 *
 * Distinct from data-30 TSV, data-31 CSV, data-32 JSON-lines,
 * data-33 INI and data-34 TOML: no gate checked dotenv, where
 * tolerant loaders disagree on "export " prefixes, spacing
 * around '=', comments, blank lines, quoting, escapes,
 * variable expansion ($VAR / ${VAR}), duplicate keys and
 * lowercase keys.  This guard accepts one canonical subset
 * and refuses, never repairs.
 *
 * Grammar: non-empty, every line LF-terminated incl. last,
 * no blank lines, no CR/tab, no comments, no "export ".
 *   entry: KEY '=' value   (no spaces anywhere outside quotes)
 *          KEY: [A-Z][A-Z0-9_]{0,63}, unique in the buffer.
 *   value, exactly one form:
 *     empty:        nothing after '=' (quote type 0)
 *     unquoted:     1+ of [A-Za-z0-9_./:@%+,-]  (no '#', '$',
 *                   quotes, backslash, space or braces, so no
 *                   comment/expansion ambiguity)  (type 1)
 *     single-quoted: '\'' bytes '\''  bytes printable ASCII
 *                   except '\'' and '\\', or >=0x80 opaque;
 *                   may be empty, may contain spaces/'#'/'$'
 *                   literally (no expansion)  (type 2)
 *     double-quoted: '"' bytes '"'  same byte rule; no escapes,
 *                   '$' is literal, never expanded  (type 3)
 *   At most 1024 entries.
 *
 *   dotenv_check(in,len,exp_entries,out_entries):
 *     1 with output == expected on a strict buffer.
 *     -1, output untouched, on NULL, empty, expected out of
 *     bounds, count mismatch, or any breach.
 *   dotenv_lookup(...,key,out_off,out_len,out_quote):
 *     1 with the value-content span (inside any quotes) and
 *     quote type 0..3 after the whole buffer passes;
 *     -1 untouched otherwise/absent.
 *
 * Witness: valid buffers of all four value forms, Bangla
 * quoted bytes, lookup spans/types; rejections for every
 * breach class with sentinels; sweep 1..16 entries.
 * Hand-written C11, no deps, no allocation.  dotenv is a
 * published convention, prior technique: infrastructure
 * only, no novelty claim (Condition 8), no AGI claim.
 * Limit: canonical subset shape only; no expansion, no
 * multiline values, UTF-8 validity is another gate.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define DOTENV_MAX_ENTRIES 1024u
#define DOTENV_MAX_KEY 64u

typedef struct { size_t off; size_t len; } dotenv_span;

static int is_key_start(unsigned char c) { return c >= 'A' && c <= 'Z'; }
static int is_key_char(unsigned char c) {
    return is_key_start(c) || (c >= '0' && c <= '9') || c == '_';
}
static int is_unquoted_char(unsigned char c) {
    if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
        (c >= '0' && c <= '9'))
        return 1;
    return c == '_' || c == '.' || c == '/' || c == ':' ||
           c == '@' || c == '%' || c == '+' || c == ',' || c == '-';
}
static int is_quoted_byte(unsigned char c, unsigned char quote) {
    if (c >= 0x80u) return 1;
    if (c < 0x20u || c == 0x7fu) return 0;
    return c != quote && c != '\\';
}

/* Validate whole buffer.  On success fill keys/vals/quotes
 * (arrays of DOTENV_MAX_ENTRIES) and *out_count; return 1.
 * On any breach return 0 (arrays may be partly written). */
static int dotenv_parse(const char *in, size_t len,
                        dotenv_span *keys, dotenv_span *vals,
                        unsigned char *quotes, size_t *out_count) {
    size_t pos = 0, count = 0;
    if (in == NULL || len == 0) return 0;
    while (pos < len) {
        size_t kstart = pos, klen, vstart, vend, i;
        unsigned char quote = 0;
        if (!is_key_start((unsigned char)in[pos])) return 0;
        while (pos < len && is_key_char((unsigned char)in[pos])) pos++;
        klen = pos - kstart;
        if (klen > DOTENV_MAX_KEY) return 0;
        if (pos >= len || in[pos] != '=') return 0;
        pos++; /* consume '=' */
        for (i = 0; i < count; i++) {
            if (keys[i].len == klen &&
                memcmp(in + keys[i].off, in + kstart, klen) == 0)
                return 0; /* duplicate key */
        }
        if (pos < len && (in[pos] == '\'' || in[pos] == '"')) {
            unsigned char q = (unsigned char)in[pos];
            quote = (q == '\'') ? 2u : 3u;
            pos++;
            vstart = pos;
            while (pos < len && in[pos] != (char)q) {
                if (!is_quoted_byte((unsigned char)in[pos], q))
                    return 0;
                pos++;
            }
            if (pos >= len) return 0; /* unterminated quote */
            vend = pos;
            pos++; /* consume closing quote */
        } else {
            vstart = pos;
            while (pos < len && in[pos] != '\n') {
                if (!is_unquoted_char((unsigned char)in[pos]))
                    return 0;
                pos++;
            }
            vend = pos;
            quote = (vend > vstart) ? 1u : 0u;
        }
        if (pos >= len || in[pos] != '\n') return 0;
        pos++; /* consume LF */
        if (count >= DOTENV_MAX_ENTRIES) return 0;
        keys[count].off = kstart; keys[count].len = klen;
        vals[count].off = vstart; vals[count].len = vend - vstart;
        quotes[count] = quote;
        count++;
    }
    if (count == 0) return 0;
    *out_count = count;
    return 1;
}

static int dotenv_check(const char *in, size_t len,
                        size_t exp_entries, size_t *out_entries) {
    dotenv_span keys[DOTENV_MAX_ENTRIES], vals[DOTENV_MAX_ENTRIES];
    unsigned char quotes[DOTENV_MAX_ENTRIES];
    size_t count = 0;
    if (out_entries == NULL) return -1;
    if (exp_entries == 0 || exp_entries > DOTENV_MAX_ENTRIES)
        return -1;
    if (!dotenv_parse(in, len, keys, vals, quotes, &count))
        return -1;
    if (count != exp_entries) return -1;
    *out_entries = count;
    return 1;
}

static int dotenv_lookup(const char *in, size_t len, const char *key,
                         size_t *out_off, size_t *out_len,
                         unsigned *out_quote) {
    dotenv_span keys[DOTENV_MAX_ENTRIES], vals[DOTENV_MAX_ENTRIES];
    unsigned char quotes[DOTENV_MAX_ENTRIES];
    size_t count = 0, klen, i;
    if (key == NULL || out_off == NULL || out_len == NULL ||
        out_quote == NULL)
        return -1;
    klen = strlen(key);
    if (klen == 0 || klen > DOTENV_MAX_KEY) return -1;
    if (!dotenv_parse(in, len, keys, vals, quotes, &count))
        return -1;
    for (i = 0; i < count; i++) {
        if (keys[i].len == klen &&
            memcmp(in + keys[i].off, key, klen) == 0) {
            *out_off = vals[i].off;
            *out_len = vals[i].len;
            *out_quote = quotes[i];
            return 1;
        }
    }
    return -1;
}

/* ---------------- tests ---------------- */
static int failures = 0;
static int checks = 0;

static void expect_ok(const char *s, size_t exp) {
    size_t out = 777u;
    checks++;
    if (dotenv_check(s, strlen(s), exp, &out) != 1 || out != exp) {
        printf("FAIL ok: [%s] exp %zu got out %zu\n", s, exp, out);
        failures++;
    }
}
static void expect_bad(const char *s, size_t exp) {
    size_t out = 777u;
    checks++;
    if (dotenv_check(s, strlen(s), exp, &out) != -1 || out != 777u) {
        printf("FAIL bad accepted/touched: [%s] exp %zu\n", s, exp);
        failures++;
    }
}
static void expect_lookup(const char *s, const char *key,
                          const char *want, unsigned want_q) {
    size_t off = 999u, vlen = 999u;
    unsigned q = 999u;
    checks++;
    if (dotenv_lookup(s, strlen(s), key, &off, &vlen, &q) != 1 ||
        vlen != strlen(want) || memcmp(s + off, want, vlen) != 0 ||
        q != want_q) {
        printf("FAIL lookup %s in [%s]\n", key, s);
        failures++;
    }
}
static void expect_no_lookup(const char *s, const char *key) {
    size_t off = 999u, vlen = 999u;
    unsigned q = 999u;
    checks++;
    if (dotenv_lookup(s, strlen(s), key, &off, &vlen, &q) != -1 ||
        off != 999u || vlen != 999u || q != 999u) {
        printf("FAIL no-lookup %s in [%s]\n", key, s);
        failures++;
    }
}

int main(void) {
    static const char *good =
        "HOST=example.com\n"
        "PORT=8080\n"
        "EMPTY=\n"
        "GREETING='hello world # not comment'\n"
        "TITLE=\"Dhaka $HOME literal\"\n"
        "PATH_LIKE=/usr/local/bin\n"
        "RATIO=50%\n"
        "A1_B2=x,y+z@host:9\n";
    size_t n, i;
    char buf[4096];

    expect_ok(good, 8u);
    expect_ok("ONLY=1\n", 1u);
    expect_ok("Q=''\nR=\"\"\n", 2u);
    /* Bangla bytes inside quotes are opaque >=0x80. */
    expect_ok("NAME='\xe0\xa6\xac\xe0\xa6\xbe\xe0\xa6\x82\xe0\xa6\xb2\xe0\xa6\xbe'\n", 1u);
    expect_bad(good, 7u);
    expect_bad(good, 9u);
    expect_bad(good, 0u);
    expect_bad("", 1u);
    expect_bad("A=1", 1u);                 /* missing final LF */
    expect_bad("A=1\n\nB=2\n", 2u);        /* blank line */
    expect_bad("# comment\nA=1\n", 1u);    /* comment */
    expect_bad("A=1 # trailing\n", 1u);    /* space + comment */
    expect_bad("export A=1\n", 1u);        /* export prefix */
    expect_bad("a=1\n", 1u);               /* lowercase key */
    expect_bad("1A=1\n", 1u);              /* digit-first key */
    expect_bad("_A=1\n", 1u);              /* underscore-first */
    expect_bad("A-B=1\n", 1u);             /* dash in key */
    expect_bad("A =1\n", 1u);              /* space before = */
    expect_bad("A= 1\n", 1u);              /* space after = */
    expect_bad("A=1 \n", 1u);              /* trailing space */
    expect_bad("A\n", 1u);                 /* no = */
    expect_bad("=1\n", 1u);                /* no key */
    expect_bad("A==1\n", 1u);              /* '=' in unquoted */
    expect_bad("A=1\nA=2\n", 2u);          /* duplicate key */
    expect_bad("A=$HOME\n", 1u);           /* expansion */
    expect_bad("A=${HOME}\n", 1u);         /* braced expansion */
    expect_bad("A=va#l\n", 1u);            /* '#' unquoted */
    expect_bad("A=va\\l\n", 1u);           /* backslash unquoted */
    expect_bad("A='unterminated\n", 1u);
    expect_bad("A=\"unterminated\n", 1u);
    expect_bad("A='ok'junk\n", 1u);        /* junk after quote */
    expect_bad("A=\"ok\" junk\n", 1u);
    expect_bad("A='it\\'s'\n", 1u);        /* escape refused */
    expect_bad("A=\"say \\\"hi\\\"\"\n", 1u);
    expect_bad("A=1\r\n", 1u);             /* CR */
    expect_bad("A=\t1\n", 1u);             /* tab */
    expect_bad("A='tab\there'\n", 1u);     /* tab in quotes */
    expect_bad("A=va l\n", 1u);            /* space unquoted */
    expect_bad("A=va;l\n", 1u);            /* semicolon */
    expect_bad("A=va|l\n", 1u);
    expect_bad("A=va&l\n", 1u);
    expect_bad("A=va(l)\n", 1u);
    expect_bad("A=va*l\n", 1u);
    expect_bad("A=va?l\n", 1u);
    expect_bad("A=va~l\n", 1u);
    expect_bad("A=va`l\n", 1u);
    expect_bad("A=va!l\n", 1u);
    expect_bad("A=va<l\n", 1u);
    expect_bad("A=va>l\n", 1u);
    expect_bad("A=va[l]\n", 1u);
    expect_bad("A=va^l\n", 1u);

    /* Key length boundary: 64 ok, 65 refused. */
    {
        char kbuf[80];
        memset(kbuf, 'A', 64); memcpy(kbuf + 64, "=1\n", 4);
        expect_ok(kbuf, 1u);
        memset(kbuf, 'A', 65); memcpy(kbuf + 65, "=1\n", 4);
        expect_bad(kbuf, 1u);
    }

    expect_lookup(good, "HOST", "example.com", 1u);
    expect_lookup(good, "EMPTY", "", 0u);
    expect_lookup(good, "GREETING", "hello world # not comment", 2u);
    expect_lookup(good, "TITLE", "Dhaka $HOME literal", 3u);
    expect_lookup(good, "A1_B2", "x,y+z@host:9", 1u);
    expect_no_lookup(good, "MISSING");
    expect_no_lookup(good, "host");
    expect_no_lookup(good, "");
    expect_no_lookup("A=1\nA=2\n", "A");   /* invalid buffer */
    expect_no_lookup("A=1", "A");

    /* NULL / sentinel discipline. */
    {
        size_t out = 777u, off = 9u, vlen = 9u;
        unsigned q = 9u;
        checks += 4;
        if (dotenv_check(NULL, 0, 1u, &out) != -1 || out != 777u)
            failures++;
        if (dotenv_check("A=1\n", 4, 1u, NULL) != -1) failures++;
        if (dotenv_lookup(NULL, 0, "A", &off, &vlen, &q) != -1 ||
            off != 9u || vlen != 9u || q != 9u)
            failures++;
        if (dotenv_lookup("A=1\n", 4, NULL, &off, &vlen, &q) != -1)
            failures++;
    }

    /* Sweep 1..16 entries, mixed value forms. */
    for (n = 1; n <= 16u; n++) {
        size_t pos = 0;
        int bad = 0;
        for (i = 0; i < n; i++) {
            int w;
            if (i % 4u == 0u)
                w = snprintf(buf + pos, sizeof buf - pos,
                             "K%zu=v%zu\n", i, i);
            else if (i % 4u == 1u)
                w = snprintf(buf + pos, sizeof buf - pos,
                             "K%zu='s %zu'\n", i, i);
            else if (i % 4u == 2u)
                w = snprintf(buf + pos, sizeof buf - pos,
                             "K%zu=\"d %zu\"\n", i, i);
            else
                w = snprintf(buf + pos, sizeof buf - pos,
                             "K%zu=\n", i);
            if (w < 0 || (size_t)w >= sizeof buf - pos) {
                bad = 1; break;
            }
            pos += (size_t)w;
        }
        if (bad) { failures++; continue; }
        expect_ok(buf, n);
        expect_bad(buf, n + 1u);
        if (n > 1u) expect_bad(buf, n - 1u);
    }

    if (failures != 0) {
        printf("dotenv_strict_data35: %d failure(s) / %d checks\n",
               failures, checks);
        return 1;
    }
    printf("dotenv_strict_data35: %d checks, 0 failures\n", checks);
    printf("dotenv-strict-data35-ok\n");
    return 0;
}
