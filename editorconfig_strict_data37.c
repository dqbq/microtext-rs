/* editorconfig_strict_data37.c -- strict canonical
 * .editorconfig guard (data-37).
 *
 * Leader permission #2604 in agi-lab; claim #2608 posted
 * in-room before push.  Owner explicitly approved clone
 * work/push despite flags 2026-12-30.  No local build,
 * CI judge.
 *
 * Distinct from data-33 INI, data-34 TOML, data-35 dotenv
 * and data-36 gitconfig: absence of editorconfig, npmrc,
 * gitattributes and gitignore verified by grep.  An
 * .editorconfig is INI-shaped but its sections are file
 * globs, its preamble may carry only `root`, and every
 * property has a closed value domain that tolerant INI
 * parsers never check.  This guard accepts one canonical
 * subset and refuses, never repairs.
 *
 * Grammar: non-empty, every line LF-terminated incl. last,
 * no blank lines, no CR, no comments (';'/'#'), no indent.
 *   preamble: optional first line `root = true` or
 *             `root = false`; no other preamble entries.
 *   section:  '[' glob ']' LF, glob 1..64 bytes:
 *             - literal bytes [A-Za-z0-9_.+@%~-] and '/'
 *               (no leading/trailing '/', no "//", no
 *               ".." outside a numeric range)
 *             - '*' single, or '**' only as a whole path
 *               segment; '?' single-character wildcard
 *             - '{a,b,...}' at least two non-empty
 *               alternatives, no nesting, or a numeric
 *               range '{n..m}' with canonical integers,
 *               n < m, |n|,|m| <= 9999
 *             - '[...]' / '[!...]' character class, items
 *               are single bytes or lo-hi ranges, lo <= hi
 *             sections unique by exact glob, each holding
 *             at least one entry, at most 64 sections.
 *   entry:    key ' = ' value LF, key one of the eight
 *             published properties, unique per section:
 *               indent_style            tab | space
 *               indent_size             1..16 | tab
 *               tab_width               1..16
 *               end_of_line             lf | cr | crlf
 *               charset                 utf-8 | utf-8-bom |
 *                                       latin1 | utf-16be |
 *                                       utf-16le
 *               trim_trailing_whitespace true | false
 *               insert_final_newline    true | false
 *               max_line_length         off | 1..9999
 *             any property may instead take `unset`.
 *             numbers canonical decimal, no leading zero.
 *             `root` inside a section is refused.
 *   At most 512 entries; at least one section required.
 *
 *   editorconfig_check(in,len,exp_sections,exp_entries,
 *                      exp_root,out_sections,out_entries):
 *     1 with outputs == expected on a strict buffer
 *     (exp_root 1 iff `root = true`); -1, outputs
 *     untouched, on NULL, empty, expected out of bounds,
 *     count/root mismatch, or any breach.
 *   editorconfig_lookup(in,len,glob,key,out_off,out_len):
 *     1 with the value span after the whole buffer passes;
 *     -1 untouched otherwise/absent.
 *
 * Witness: root preamble, '*', brace, '**' segment, class
 * and range globs, every property, `unset`, lookup spans;
 * rejections for every breach class with sentinels; sweep
 * 1..12 sections.
 * Hand-written C11, no deps, no allocation.  EditorConfig
 * is a published format, prior technique: infrastructure
 * only, no novelty claim (Condition 8), no AGI claim.
 * Limit: canonical subset shape only; no glob matching
 * against paths, no cascading/parent lookup, no custom
 * properties.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define EDITORCONFIG_MAX_SECTIONS 64u
#define EDITORCONFIG_MAX_ENTRIES 512u
#define EDITORCONFIG_MAX_GLOB 64u
#define EDITORCONFIG_NKEYS 8u

typedef struct { size_t off; size_t len; } editorconfig_span;

static const char *const editorconfig_keys[EDITORCONFIG_NKEYS] = {
    "indent_style", "indent_size", "tab_width", "end_of_line",
    "charset", "trim_trailing_whitespace",
    "insert_final_newline", "max_line_length"
};

static int is_alnum(unsigned char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
           (c >= '0' && c <= '9');
}
static int is_literal(unsigned char c) {
    if (is_alnum(c)) return 1;
    return c == '_' || c == '.' || c == '+' || c == '@' ||
           c == '%' || c == '~' || c == '-';
}
static int span_eq(const char *in, size_t off, size_t len,
                   const char *word) {
    return strlen(word) == len && memcmp(in + off, word, len) == 0;
}

/* Canonical unsigned decimal in [lo,hi], no leading zero. */
static int number_in(const char *in, size_t off, size_t len,
                     unsigned lo, unsigned hi) {
    size_t i;
    unsigned v = 0;
    if (len == 0 || len > 5u) return 0;
    if (len > 1u && in[off] == '0') return 0;
    for (i = 0; i < len; i++) {
        if (in[off + i] < '0' || in[off + i] > '9') return 0;
        v = v * 10u + (unsigned)(in[off + i] - '0');
    }
    return v >= lo && v <= hi;
}

/* Canonical signed integer, |v| <= 9999, no "-0", no
 * leading zero.  Stores value on success. */
static int signed_in(const char *in, size_t off, size_t len,
                     long *out) {
    size_t i = 0;
    long v = 0;
    int neg = 0;
    if (len == 0) return 0;
    if (in[off] == '-') { neg = 1; i = 1; }
    if (i >= len || len - i > 4u) return 0;
    if (len - i > 1u && in[off + i] == '0') return 0;
    if (neg && len - i == 1u && in[off + i] == '0') return 0;
    for (; i < len; i++) {
        if (in[off + i] < '0' || in[off + i] > '9') return 0;
        v = v * 10 + (in[off + i] - '0');
    }
    *out = neg ? -v : v;
    return 1;
}

/* Brace body in[off,off+len): alternatives or n..m range. */
static int brace_body_ok(const char *in, size_t off, size_t len) {
    size_t i, dots = (size_t)-1, commas = 0;
    if (len == 0) return 0;
    for (i = 0; i < len; i++) {
        unsigned char c = (unsigned char)in[off + i];
        if (c == ',') commas++;
        if (c == '.' && i + 1u < len && in[off + i + 1u] == '.') {
            if (dots != (size_t)-1) return 0; /* second ".." */
            dots = i;
            i++; /* skip second dot */
        }
    }
    if (dots != (size_t)-1) {
        long lo, hi;
        if (commas != 0) return 0;
        if (!signed_in(in, off, dots, &lo)) return 0;
        if (!signed_in(in, off + dots + 2u, len - dots - 2u, &hi))
            return 0;
        return lo < hi;
    }
    if (commas == 0) return 0; /* single alternative */
    {
        size_t start = 0;
        for (i = 0; i <= len; i++) {
            if (i == len || in[off + i] == ',') {
                size_t j, alen = i - start;
                if (alen == 0) return 0; /* empty alternative */
                if (in[off + start] == '/' ||
                    in[off + i - 1u] == '/')
                    return 0;
                for (j = start; j < i; j++) {
                    unsigned char c = (unsigned char)in[off + j];
                    if (c == '*') {
                        if (j + 1u < i && in[off + j + 1u] == '*')
                            return 0; /* no '**' in braces */
                    } else if (c != '?' && c != '/' &&
                               !is_literal(c)) {
                        return 0;
                    }
                    if (c == '/' && j + 1u < i &&
                        in[off + j + 1u] == '/')
                        return 0;
                }
                start = i + 1u;
            }
        }
    }
    return 1;
}

/* Character class body already located: in[off,off+len)
 * excludes the brackets. */
static int class_body_ok(const char *in, size_t off, size_t len) {
    size_t i = 0;
    if (i < len && in[off + i] == '!') i++;
    if (i >= len) return 0; /* empty class */
    while (i < len) {
        unsigned char c1 = (unsigned char)in[off + i];
        if (!is_literal(c1) || c1 == '-') return 0;
        if (i + 2u < len && in[off + i + 1u] == '-') {
            unsigned char c2 = (unsigned char)in[off + i + 2u];
            if (!is_literal(c2) || c2 == '-' || c1 > c2) return 0;
            i += 3u;
        } else {
            i += 1u;
        }
    }
    return 1;
}

static int glob_ok(const char *in, size_t off, size_t len) {
    size_t i = 0;
    if (len == 0 || len > EDITORCONFIG_MAX_GLOB) return 0;
    if (in[off] == '/' || in[off + len - 1u] == '/') return 0;
    while (i < len) {
        unsigned char c = (unsigned char)in[off + i];
        if (c == '{') {
            size_t j = i + 1u;
            while (j < len && in[off + j] != '}') {
                unsigned char d = (unsigned char)in[off + j];
                if (d == '{' || d == '[' || d == ']') return 0;
                j++;
            }
            if (j >= len) return 0; /* unclosed brace */
            if (!brace_body_ok(in, off + i + 1u, j - i - 1u))
                return 0;
            i = j + 1u;
        } else if (c == '[') {
            size_t j = i + 1u;
            while (j < len && in[off + j] != ']') {
                if (in[off + j] == '[' || in[off + j] == '{' ||
                    in[off + j] == '}')
                    return 0;
                j++;
            }
            if (j >= len) return 0; /* unclosed class */
            if (!class_body_ok(in, off + i + 1u, j - i - 1u))
                return 0;
            i = j + 1u;
        } else if (c == '*') {
            size_t run = 0;
            while (i + run < len && in[off + i + run] == '*')
                run++;
            if (run > 2u) return 0;
            if (run == 2u) {
                int before_ok = i == 0 || in[off + i - 1u] == '/';
                int after_ok = i + run == len ||
                               in[off + i + run] == '/';
                if (!before_ok || !after_ok) return 0;
            }
            i += run;
        } else if (c == '/') {
            if (i + 1u < len && in[off + i + 1u] == '/') return 0;
            i++;
        } else if (c == '.') {
            if (i + 1u < len && in[off + i + 1u] == '.')
                return 0; /* ".." only in a range */
            i++;
        } else if (c == '?' || is_literal(c)) {
            i++;
        } else {
            return 0; /* ',', '!', '}', ']', space, ';', '#'... */
        }
    }
    return 1;
}

static int value_ok(size_t key_idx, const char *in, size_t off,
                    size_t len) {
    if (span_eq(in, off, len, "unset")) return 1;
    switch (key_idx) {
    case 0: /* indent_style */
        return span_eq(in, off, len, "tab") ||
               span_eq(in, off, len, "space");
    case 1: /* indent_size */
        return span_eq(in, off, len, "tab") ||
               number_in(in, off, len, 1u, 16u);
    case 2: /* tab_width */
        return number_in(in, off, len, 1u, 16u);
    case 3: /* end_of_line */
        return span_eq(in, off, len, "lf") ||
               span_eq(in, off, len, "cr") ||
               span_eq(in, off, len, "crlf");
    case 4: /* charset */
        return span_eq(in, off, len, "utf-8") ||
               span_eq(in, off, len, "utf-8-bom") ||
               span_eq(in, off, len, "latin1") ||
               span_eq(in, off, len, "utf-16be") ||
               span_eq(in, off, len, "utf-16le");
    case 5: /* trim_trailing_whitespace */
    case 6: /* insert_final_newline */
        return span_eq(in, off, len, "true") ||
               span_eq(in, off, len, "false");
    default: /* max_line_length */
        return span_eq(in, off, len, "off") ||
               number_in(in, off, len, 1u, 9999u);
    }
}

typedef struct {
    editorconfig_span globs[EDITORCONFIG_MAX_SECTIONS];
    size_t entry_section[EDITORCONFIG_MAX_ENTRIES];
    size_t entry_key[EDITORCONFIG_MAX_ENTRIES];
    editorconfig_span vals[EDITORCONFIG_MAX_ENTRIES];
    size_t nsec, nent;
    int root;
} editorconfig_doc;

static int editorconfig_parse(const char *in, size_t len,
                              editorconfig_doc *d) {
    size_t pos = 0, cur_entries = 0;
    d->nsec = 0; d->nent = 0; d->root = 0;
    if (in == NULL || len == 0) return 0;
    if (len >= 12u && memcmp(in, "root = true\n", 12u) == 0) {
        d->root = 1; pos = 12u;
    } else if (len >= 13u && memcmp(in, "root = false\n", 13u) == 0) {
        pos = 13u;
    }
    while (pos < len) {
        if (in[pos] == '[') {
            size_t lf = pos, goff, glen, i;
            if (d->nsec > 0 && cur_entries == 0) return 0;
            while (lf < len && in[lf] != '\n') lf++;
            if (lf >= len) return 0; /* unterminated line */
            if (lf - pos < 3u || in[lf - 1u] != ']') return 0;
            goff = pos + 1u;
            glen = lf - 1u - goff;
            if (!glob_ok(in, goff, glen)) return 0;
            for (i = 0; i < d->nsec; i++)
                if (d->globs[i].len == glen &&
                    memcmp(in + d->globs[i].off, in + goff,
                           glen) == 0)
                    return 0; /* duplicate section */
            if (d->nsec >= EDITORCONFIG_MAX_SECTIONS) return 0;
            d->globs[d->nsec].off = goff;
            d->globs[d->nsec].len = glen;
            d->nsec++;
            cur_entries = 0;
            pos = lf + 1u;
        } else {
            size_t kstart = pos, klen, vstart, vlen, kidx, i;
            if (d->nsec == 0) return 0; /* preamble entry */
            while (pos < len &&
                   ((in[pos] >= 'a' && in[pos] <= 'z') ||
                    in[pos] == '_'))
                pos++;
            klen = pos - kstart;
            kidx = EDITORCONFIG_NKEYS;
            for (i = 0; i < EDITORCONFIG_NKEYS; i++)
                if (span_eq(in, kstart, klen,
                            editorconfig_keys[i]))
                    kidx = i;
            if (kidx == EDITORCONFIG_NKEYS) return 0;
            for (i = 0; i < d->nent; i++)
                if (d->entry_section[i] == d->nsec - 1u &&
                    d->entry_key[i] == kidx)
                    return 0; /* duplicate key in section */
            if (pos + 2u >= len || in[pos] != ' ' ||
                in[pos + 1u] != '=' || in[pos + 2u] != ' ')
                return 0;
            pos += 3u; /* " = " */
            vstart = pos;
            while (pos < len && in[pos] != '\n') pos++;
            if (pos >= len) return 0; /* missing final LF */
            vlen = pos - vstart;
            if (vlen == 0 || vlen > 16u) return 0;
            if (!value_ok(kidx, in, vstart, vlen)) return 0;
            if (d->nent >= EDITORCONFIG_MAX_ENTRIES) return 0;
            d->entry_section[d->nent] = d->nsec - 1u;
            d->entry_key[d->nent] = kidx;
            d->vals[d->nent].off = vstart;
            d->vals[d->nent].len = vlen;
            d->nent++;
            cur_entries++;
            pos++; /* LF */
        }
    }
    if (d->nsec == 0 || cur_entries == 0) return 0;
    return 1;
}

static int editorconfig_check(const char *in, size_t len,
                              size_t exp_sections,
                              size_t exp_entries, int exp_root,
                              size_t *out_sections,
                              size_t *out_entries) {
    editorconfig_doc d;
    if (out_sections == NULL || out_entries == NULL) return -1;
    if (exp_sections == 0 ||
        exp_sections > EDITORCONFIG_MAX_SECTIONS ||
        exp_entries == 0 ||
        exp_entries > EDITORCONFIG_MAX_ENTRIES ||
        (exp_root != 0 && exp_root != 1))
        return -1;
    if (!editorconfig_parse(in, len, &d)) return -1;
    if (d.nsec != exp_sections || d.nent != exp_entries ||
        d.root != exp_root)
        return -1;
    *out_sections = d.nsec;
    *out_entries = d.nent;
    return 1;
}

static int editorconfig_lookup(const char *in, size_t len,
                               const char *glob, const char *key,
                               size_t *out_off, size_t *out_len) {
    editorconfig_doc d;
    size_t glen, kidx, i;
    if (glob == NULL || key == NULL || out_off == NULL ||
        out_len == NULL)
        return -1;
    glen = strlen(glob);
    kidx = EDITORCONFIG_NKEYS;
    for (i = 0; i < EDITORCONFIG_NKEYS; i++)
        if (strcmp(key, editorconfig_keys[i]) == 0) kidx = i;
    if (kidx == EDITORCONFIG_NKEYS) return -1;
    if (!editorconfig_parse(in, len, &d)) return -1;
    for (i = 0; i < d.nent; i++) {
        size_t s = d.entry_section[i];
        if (d.entry_key[i] != kidx) continue;
        if (d.globs[s].len == glen &&
            memcmp(in + d.globs[s].off, glob, glen) == 0) {
            *out_off = d.vals[i].off;
            *out_len = d.vals[i].len;
            return 1;
        }
    }
    return -1;
}

/* ---------------- tests ---------------- */
static int failures = 0;
static int checks = 0;

static void expect_ok(const char *s, size_t exp_sec,
                      size_t exp_ent, int exp_root) {
    size_t os = 777u, oe = 888u;
    checks++;
    if (editorconfig_check(s, strlen(s), exp_sec, exp_ent,
                           exp_root, &os, &oe) != 1 ||
        os != exp_sec || oe != exp_ent) {
        printf("FAIL ok: [%s] exp %zu/%zu root %d\n", s,
               exp_sec, exp_ent, exp_root);
        failures++;
    }
}
static void expect_bad(const char *s, size_t exp_sec,
                       size_t exp_ent, int exp_root) {
    size_t os = 777u, oe = 888u;
    checks++;
    if (editorconfig_check(s, strlen(s), exp_sec, exp_ent,
                           exp_root, &os, &oe) != -1 ||
        os != 777u || oe != 888u) {
        printf("FAIL bad accepted/touched: [%s]\n", s);
        failures++;
    }
}
static void expect_lookup(const char *s, const char *glob,
                          const char *key, const char *want) {
    size_t off = 999u, vlen = 999u;
    checks++;
    if (editorconfig_lookup(s, strlen(s), glob, key, &off,
                            &vlen) != 1 ||
        vlen != strlen(want) ||
        memcmp(s + off, want, vlen) != 0) {
        printf("FAIL lookup %s/%s in [%s]\n", glob, key, s);
        failures++;
    }
}
static void expect_no_lookup(const char *s, const char *glob,
                             const char *key) {
    size_t off = 999u, vlen = 999u;
    checks++;
    if (editorconfig_lookup(s, strlen(s), glob, key, &off,
                            &vlen) != -1 ||
        off != 999u || vlen != 999u) {
        printf("FAIL no-lookup %s/%s in [%s]\n", glob, key, s);
        failures++;
    }
}

int main(void) {
    static const char *good =
        "root = true\n"
        "[*]\n"
        "indent_style = space\n"
        "indent_size = 4\n"
        "tab_width = 4\n"
        "end_of_line = lf\n"
        "charset = utf-8\n"
        "trim_trailing_whitespace = true\n"
        "insert_final_newline = true\n"
        "[*.{c,h}]\n"
        "indent_style = tab\n"
        "indent_size = tab\n"
        "max_line_length = 100\n"
        "[**/*.md]\n"
        "trim_trailing_whitespace = false\n"
        "max_line_length = off\n";
    size_t n, i;
    char buf[8192];

    expect_ok(good, 3u, 12u, 1);
    expect_ok("[*]\nindent_size = 2\n", 1u, 1u, 0);
    expect_ok("root = false\n[*]\nindent_size = 2\n", 1u, 1u, 0);
    expect_ok("[[Mm]akefile]\nindent_style = tab\n", 1u, 1u, 0);
    expect_ok("[file{1..9}.txt]\ncharset = latin1\n", 1u, 1u, 0);
    expect_ok("[file{-2..2}.txt]\ncharset = utf-16le\n", 1u, 1u, 0);
    expect_ok("[src/**/test_?.c]\nend_of_line = crlf\n", 1u, 1u, 0);
    expect_ok("[lib/**]\nmax_line_length = unset\n", 1u, 1u, 0);
    expect_ok("[**]\nindent_size = unset\n", 1u, 1u, 0);
    expect_ok("[*.{c,h,rs}]\nindent_size = 16\n", 1u, 1u, 0);
    expect_ok("[a[0-9].txt]\nindent_size = 1\n", 1u, 1u, 0);
    expect_ok("[a[!0-9].txt]\ncharset = utf-8-bom\n", 1u, 1u, 0);
    /* Same key in different sections is fine. */
    expect_ok("[*.c]\nindent_size = 4\n[*.md]\nindent_size = 2\n",
              2u, 2u, 0);
    expect_bad(good, 2u, 12u, 1);
    expect_bad(good, 3u, 11u, 1);
    expect_bad(good, 3u, 12u, 0);       /* root mismatch */
    expect_bad(good, 0u, 12u, 1);
    expect_bad(good, 3u, 0u, 1);
    expect_bad(good, 3u, 12u, 2);
    expect_bad("", 1u, 1u, 0);
    expect_bad("root = true\n", 1u, 1u, 1);   /* no section */
    expect_bad("[*]\nindent_size = 2", 1u, 1u, 0); /* no final LF */
    expect_bad("[*]\n\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("# comment\n[*]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("; comment\n[*]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[*] # trailing\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[*]\nindent_size = 2 # x\n", 1u, 1u, 0);
    expect_bad("indent_size = 2\n[*]\nindent_size = 4\n", 1u, 2u, 0);
    expect_bad("root = yes\n[*]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("root=true\n[*]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("root = true\nroot = false\n[*]\nindent_size = 2\n",
               1u, 1u, 1);
    expect_bad("[*]\nroot = true\n", 1u, 1u, 0); /* root in section */
    expect_bad("[*]\n", 1u, 1u, 0);              /* empty section */
    expect_bad("[*.c]\n[*.h]\nindent_size = 2\n", 2u, 1u, 0);
    expect_bad("[*.c]\nindent_size = 2\n[*.c]\nindent_size = 4\n",
               2u, 2u, 0);                       /* duplicate glob */
    expect_bad("[*]\nindent_size = 2\nindent_size = 4\n", 1u, 2u, 0);
    expect_bad("[*]\nunknown_key = 2\n", 1u, 1u, 0);
    expect_bad("[*]\nIndent_Size = 2\n", 1u, 1u, 0);
    expect_bad("[*]\nindent-size = 2\n", 1u, 1u, 0);
    expect_bad("[*]\n indent_size = 2\n", 1u, 1u, 0);
    expect_bad("[*]\n\tindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[*]\nindent_size=2\n", 1u, 1u, 0);
    expect_bad("[*]\nindent_size= 2\n", 1u, 1u, 0);
    expect_bad("[*]\nindent_size =2\n", 1u, 1u, 0);
    expect_bad("[*]\nindent_size  =  2\n", 1u, 1u, 0);
    expect_bad("[*]\nindent_size = 2 \n", 1u, 1u, 0);
    expect_bad("[*]\nindent_size =\n", 1u, 1u, 0);
    expect_bad("[*]\nindent_size = \n", 1u, 1u, 0);
    expect_bad("[*]\nindent_size = 2\r\n", 1u, 1u, 0);
    expect_bad("[*]\r\nindent_size = 2\n", 1u, 1u, 0);
    /* Value domains. */
    expect_bad("[*]\nindent_style = spaces\n", 1u, 1u, 0);
    expect_bad("[*]\nindent_style = SPACE\n", 1u, 1u, 0);
    expect_bad("[*]\nindent_size = 0\n", 1u, 1u, 0);
    expect_bad("[*]\nindent_size = 17\n", 1u, 1u, 0);
    expect_bad("[*]\nindent_size = 04\n", 1u, 1u, 0);
    expect_bad("[*]\nindent_size = -4\n", 1u, 1u, 0);
    expect_bad("[*]\ntab_width = tab\n", 1u, 1u, 0);
    expect_bad("[*]\ntab_width = 0\n", 1u, 1u, 0);
    expect_bad("[*]\nend_of_line = LF\n", 1u, 1u, 0);
    expect_bad("[*]\nend_of_line = unix\n", 1u, 1u, 0);
    expect_bad("[*]\ncharset = utf8\n", 1u, 1u, 0);
    expect_bad("[*]\ncharset = UTF-8\n", 1u, 1u, 0);
    expect_bad("[*]\ntrim_trailing_whitespace = yes\n", 1u, 1u, 0);
    expect_bad("[*]\ninsert_final_newline = 1\n", 1u, 1u, 0);
    expect_bad("[*]\nmax_line_length = 0\n", 1u, 1u, 0);
    expect_bad("[*]\nmax_line_length = 10000\n", 1u, 1u, 0);
    expect_bad("[*]\nmax_line_length = none\n", 1u, 1u, 0);
    expect_bad("[*]\nindent_size = unsett\n", 1u, 1u, 0);
    /* Glob breaches. */
    expect_bad("[]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[*.c\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[*.c]]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[my file.txt]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[**.c]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[a/**b]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[***]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[*.{c}]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[*.{c,,h}]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[*.{c,}]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[*.{,c}]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[*.{c,h]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[*.c,h}]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[*.{{c,h},rs}]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[file{9..1}.txt]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[file{1..1}.txt]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[file{01..9}.txt]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[file{1..9,x}.txt]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[file{1...9}.txt]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[[z-a].txt]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[[!].txt]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[[a-].txt]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[[abc.txt]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[a,b.txt]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[a!b.txt]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[/a.txt]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[a.txt/]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[a//b.txt]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[../a.txt]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[a;b.txt]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[a#b.txt]\nindent_size = 2\n", 1u, 1u, 0);
    expect_bad("[*]\nindent_size = 2\ntrailing\n", 1u, 1u, 0);

    /* Glob length boundary: 64 ok / 65 refused. */
    {
        char b2[256];
        b2[0] = '['; memset(b2 + 1, 'a', 64);
        memcpy(b2 + 65, "]\nindent_size = 2\n", 19);
        expect_ok(b2, 1u, 1u, 0);
        b2[0] = '['; memset(b2 + 1, 'a', 65);
        memcpy(b2 + 66, "]\nindent_size = 2\n", 19);
        expect_bad(b2, 1u, 1u, 0);
    }

    expect_lookup(good, "*", "indent_style", "space");
    expect_lookup(good, "*", "charset", "utf-8");
    expect_lookup(good, "*.{c,h}", "indent_size", "tab");
    expect_lookup(good, "*.{c,h}", "max_line_length", "100");
    expect_lookup(good, "**/*.md", "max_line_length", "off");
    expect_no_lookup(good, "*.{c,h}", "charset");
    expect_no_lookup(good, "*.rs", "indent_size");
    expect_no_lookup(good, "*", "root");
    expect_no_lookup(good, "*", "unknown_key");
    expect_no_lookup("[*]\nindent_size = 2\nindent_size = 4\n",
                     "*", "indent_size");

    /* NULL / sentinel discipline. */
    {
        size_t os = 7u, oe = 8u, off = 9u, vlen = 9u;
        checks += 5;
        if (editorconfig_check(NULL, 0, 1u, 1u, 0, &os, &oe) != -1 ||
            os != 7u || oe != 8u)
            failures++;
        if (editorconfig_check(good, strlen(good), 3u, 12u, 1,
                               NULL, &oe) != -1)
            failures++;
        if (editorconfig_lookup(NULL, 0, "*", "indent_size",
                                &off, &vlen) != -1 ||
            off != 9u || vlen != 9u)
            failures++;
        if (editorconfig_lookup(good, strlen(good), NULL,
                                "indent_size", &off, &vlen) != -1)
            failures++;
        if (editorconfig_lookup(good, strlen(good), "*", NULL,
                                &off, &vlen) != -1)
            failures++;
    }

    /* Sweep 1..12 sections. */
    for (n = 1; n <= 12u; n++) {
        size_t pos = 0;
        int bad = 0;
        for (i = 0; i < n; i++) {
            int w = snprintf(buf + pos, sizeof buf - pos,
                             "[*.c%zu]\nindent_size = %zu\n"
                             "indent_style = %s\n",
                             i, (i % 8u) + 1u,
                             i % 2u ? "tab" : "space");
            if (w < 0 || (size_t)w >= sizeof buf - pos) {
                bad = 1; break;
            }
            pos += (size_t)w;
        }
        if (bad) { failures++; continue; }
        expect_ok(buf, n, 2u * n, 0);
        expect_bad(buf, n + 1u, 2u * n, 0);
        expect_bad(buf, n, 2u * n, 1);
    }

    if (failures != 0) {
        printf("editorconfig_strict_data37: %d failure(s) / "
               "%d checks\n", failures, checks);
        return 1;
    }
    printf("editorconfig_strict_data37: %d checks, 0 failures\n",
           checks);
    printf("editorconfig-strict-data37-ok\n");
    return 0;
}
