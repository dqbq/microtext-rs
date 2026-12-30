/* gitattributes_strict_data38.c -- strict canonical
 * .gitattributes guard (data-38).
 *
 * Leader permission #2637 in agi-lab; claim re-posted
 * in-room before push (re-dispatch after flag-block).
 * Owner explicitly approved clone work/push despite
 * flags 2026-12-30.  No local build, CI judge.
 *
 * Distinct from data-33 INI, data-34 TOML, data-35
 * dotenv, data-36 gitconfig and data-37 editorconfig:
 * absence of gitattributes, npmrc and dockerignore
 * verified by grep (only data-37's absence note names
 * them).  A .gitattributes file is neither key=value
 * nor sectioned: each line binds a path pattern to
 * attribute states, macros expand to attribute lists,
 * and the built-in attributes have closed domains
 * (text=auto only, eol lf/crlf, binary is a macro and
 * never takes a value) that tolerant parsers never
 * check.  This guard accepts one canonical subset,
 * stricter than git, and refuses, never repairs.
 *
 * Grammar: non-empty, every line LF-terminated incl.
 * last, no blank lines, no CR/tab, printable ASCII
 * only, single-space separators, no trailing space.
 *   comment: '# ' + printable text, no trailing space,
 *            at most 128 bytes.
 *   macro:   '[attr]' name (' ' attrspec)+, defined
 *            before any use, name unique, not a built-in
 *            attribute name, body never references a
 *            macro (incl. binary) or itself.
 *   rule:    pattern (' ' attrspec)+, patterns unique,
 *            at most 256 rules, 32 macros, 16 attrspecs
 *            per line, 1024 attrspecs in total (macro
 *            bodies counted), at least one rule.
 *   pattern: 1..128 bytes, no leading '!' (negative
 *            patterns are forbidden in gitattributes),
 *            '#', '-' or '/', no trailing '/', no "//",
 *            no '.' or '..' segment; literal bytes
 *            [A-Za-z0-9_.+@%~-] and '/'; '*' single, or
 *            '**' only as a whole path segment; '?'
 *            single-character wildcard; '[...]' /
 *            '[!...]' character class of single bytes
 *            or lo-hi ranges with lo <= hi.  No quoted
 *            patterns, no backslash escapes.
 *   attrspec: name | '-' name | '!' name |
 *             name '=' value.  Name 1..64 bytes, starts
 *            alphanumeric, then [A-Za-z0-9_-]; value
 *            1..64 bytes of [A-Za-z0-9_.+@%~-].  Names
 *            unique within a line.  Closed domains:
 *              text                  flag, or =auto only
 *              eol                   =lf | =crlf, or off
 *              filter                =driver, or off
 *              working-tree-encoding =encoding, or off
 *              diff, merge           flag or =driver
 *              binary, export-subst, export-ignore,
 *              ident, delta          flag only
 *              defined macro         flag only
 *            ("flag" = bare / '-' / '!'; "off" = '-' /
 *            '!'.)  Custom attributes take any form.
 *
 *   gitattributes_check(in,len,exp_rules,exp_macros,
 *                       exp_specs,out_rules,out_macros,
 *                       out_specs):
 *     1 with outputs == expected on a strict buffer;
 *     -1, outputs untouched, on NULL, empty, expected
 *     out of bounds, count mismatch, or any breach.
 *   gitattributes_lookup(in,len,pattern,attr,out_state,
 *                        out_off,out_len):
 *     1 after the whole buffer passes, with out_state
 *     1 set / 0 unset / 2 unspecified / 3 value (value
 *     span in out_off/out_len, else both 0); -1
 *     untouched otherwise or when absent.  Direct
 *     attrspecs only; macros are not expanded.
 *
 * Witness: comment, macro definition and use, every
 * built-in domain, glob/class/'?'/'**' patterns, lookup
 * states and spans; rejections for every breach class
 * with sentinels; sweep 1..12 rules.
 * Hand-written C11, no deps, no allocation.
 * .gitattributes is a published format, prior
 * technique: infrastructure only, no novelty claim
 * (Condition 8), no AGI claim.
 * Limit: canonical subset shape only; no pattern
 * matching against paths, no macro expansion, no
 * quoted patterns, no per-directory layering.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define GITATTRIBUTES_MAX_RULES 256u
#define GITATTRIBUTES_MAX_MACROS 32u
#define GITATTRIBUTES_MAX_SPECS 1024u
#define GITATTRIBUTES_MAX_PER_LINE 16u
#define GITATTRIBUTES_MAX_PATTERN 128u
#define GITATTRIBUTES_MAX_NAME 64u
#define GITATTRIBUTES_MAX_VALUE 64u
#define GITATTRIBUTES_MAX_COMMENT 128u

typedef struct { size_t off; size_t len; } ga_span;

/* Built-in kinds: 0 flag only, 1 value-or-off,
 * 2 flag-or-value, 3 text (=auto only). */
static const char *const ga_builtin_names[] = {
    "binary", "export-subst", "export-ignore", "ident",
    "delta", "eol", "filter", "working-tree-encoding",
    "diff", "merge", "text"
};
static const int ga_builtin_kinds[] = {
    0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 3
};
#define GA_NBUILTINS \
    (sizeof(ga_builtin_names) / sizeof(ga_builtin_names[0]))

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
static int spans_equal(const char *in, ga_span a, ga_span b) {
    return a.len == b.len && memcmp(in + a.off, in + b.off, a.len) == 0;
}

/* Character class body starting just after '['; on
 * success *next is just past the closing ']'. */
static int class_ok(const char *in, size_t i, size_t end,
                    size_t *next) {
    size_t items = 0;
    if (i < end && in[i] == '!') i++;
    if (i >= end || in[i] == ']' || in[i] == '-') return 0;
    while (i < end && in[i] != ']') {
        unsigned char lo = (unsigned char)in[i];
        if (!is_literal(lo) || lo == '-') return 0;
        if (i + 2u < end && in[i + 1u] == '-' && in[i + 2u] != ']') {
            unsigned char hi = (unsigned char)in[i + 2u];
            if (!is_literal(hi) || hi == '-' || lo > hi) return 0;
            i += 3u;
        } else {
            i += 1u;
        }
        items++;
    }
    if (i >= end || items == 0) return 0;
    *next = i + 1u;
    return 1;
}

static int pattern_ok(const char *in, size_t off, size_t len) {
    size_t i = 0, seg = 0, end = off + len;
    if (len == 0 || len > GITATTRIBUTES_MAX_PATTERN) return 0;
    if (in[off] == '!' || in[off] == '#' || in[off] == '-' ||
        in[off] == '/') return 0;
    if (in[end - 1u] == '/') return 0;
    while (off + i < end) {
        unsigned char c = (unsigned char)in[off + i];
        if (c == '*') {
            size_t run = 0;
            while (off + i + run < end && in[off + i + run] == '*')
                run++;
            if (run > 2u) return 0;
            if (run == 2u) {
                int left = (i == 0 || in[off + i - 1u] == '/');
                int right = (off + i + 2u == end ||
                             in[off + i + 2u] == '/');
                if (!left || !right) return 0;
            }
            i += run;
        } else if (c == '?') {
            i += 1u;
        } else if (c == '[') {
            size_t next = 0;
            if (!class_ok(in, off + i + 1u, end, &next)) return 0;
            i = next - off;
        } else if (c == '/') {
            size_t slen = i - seg;
            if (i == 0 || in[off + i - 1u] == '/') return 0;
            if (slen == 1u && in[off + seg] == '.') return 0;
            if (slen == 2u && in[off + seg] == '.' &&
                in[off + seg + 1u] == '.') return 0;
            i += 1u;
            seg = i;
        } else if (is_literal(c)) {
            i += 1u;
        } else {
            return 0;
        }
    }
    {
        size_t slen = len - seg;
        if (slen == 1u && in[off + seg] == '.') return 0;
        if (slen == 2u && in[off + seg] == '.' &&
            in[off + seg + 1u] == '.') return 0;
    }
    return 1;
}

static int name_ok(const char *in, size_t off, size_t len) {
    size_t i;
    if (len == 0 || len > GITATTRIBUTES_MAX_NAME) return 0;
    if (!is_alnum((unsigned char)in[off])) return 0;
    for (i = 1; i < len; i++) {
        unsigned char c = (unsigned char)in[off + i];
        if (!is_alnum(c) && c != '-' && c != '_') return 0;
    }
    return 1;
}

static int value_ok(const char *in, size_t off, size_t len) {
    size_t i;
    if (len == 0 || len > GITATTRIBUTES_MAX_VALUE) return 0;
    for (i = 0; i < len; i++)
        if (!is_literal((unsigned char)in[off + i])) return 0;
    return 1;
}

typedef struct {
    const char *in;
    ga_span patterns[GITATTRIBUTES_MAX_RULES];
    ga_span macros[GITATTRIBUTES_MAX_MACROS];
    ga_span used[GITATTRIBUTES_MAX_SPECS];
    size_t rules, macro_count, specs, used_count;
    /* Optional lookup target; found state/span. */
    const char *want_pattern;
    const char *want_attr;
    int found;
    int found_state;
    size_t found_off, found_len;
} ga_parse;

static int is_macro(const ga_parse *p, size_t off, size_t len) {
    size_t i;
    for (i = 0; i < p->macro_count; i++)
        if (p->macros[i].len == len &&
            memcmp(p->in + p->macros[i].off, p->in + off, len) == 0)
            return 1;
    return 0;
}

/* One attrspec token in[off,off+len).  in_macro_body
 * refuses macro references.  Records the name in the
 * used list and, when this line is the lookup target
 * pattern (want_here), the found state. */
static int spec_ok(ga_parse *p, size_t off, size_t len,
                   int in_macro_body, int want_here,
                   ga_span *line_names, size_t line_count) {
    size_t i = 0, name_off, name_len, j;
    int prefix = 0; /* 0 none, '-' unset, '!' unspecified */
    int has_value = 0;
    size_t value_off = 0, value_len = 0;
    int kind = -1; /* -1 custom, else built-in kind */
    if (len == 0) return 0;
    if (p->in[off] == '-' || p->in[off] == '!') {
        prefix = p->in[off];
        i = 1;
    }
    name_off = off + i;
    while (i < len && p->in[off + i] != '=') i++;
    name_len = i - (name_off - off);
    if (!name_ok(p->in, name_off, name_len)) return 0;
    if (i < len) {
        if (prefix != 0) return 0;
        has_value = 1;
        value_off = off + i + 1u;
        value_len = len - i - 1u;
        if (!value_ok(p->in, value_off, value_len)) return 0;
    }
    for (j = 0; j < line_count; j++)
        if (line_names[j].len == name_len &&
            memcmp(p->in + line_names[j].off,
                   p->in + name_off, name_len) == 0)
            return 0;
    for (j = 0; j < GA_NBUILTINS; j++)
        if (span_eq(p->in, name_off, name_len,
                    ga_builtin_names[j])) {
            kind = ga_builtin_kinds[j];
            break;
        }
    if (is_macro(p, name_off, name_len)) {
        if (in_macro_body) return 0;
        if (has_value) return 0;
    } else if (kind == 0) {
        if (has_value) return 0;
        if (in_macro_body && span_eq(p->in, name_off, name_len,
                                     "binary"))
            return 0;
    } else if (kind == 1) {
        if (!has_value && prefix == 0) return 0;
        if (has_value &&
            span_eq(p->in, name_off, name_len, "eol") &&
            !span_eq(p->in, value_off, value_len, "lf") &&
            !span_eq(p->in, value_off, value_len, "crlf"))
            return 0;
    } else if (kind == 3) {
        if (has_value &&
            !span_eq(p->in, value_off, value_len, "auto"))
            return 0;
    }
    /* kind 2 and custom: any form. */
    if (p->used_count >= GITATTRIBUTES_MAX_SPECS) return 0;
    p->used[p->used_count].off = name_off;
    p->used[p->used_count].len = name_len;
    p->used_count++;
    if (want_here && p->want_attr != NULL &&
        span_eq(p->in, name_off, name_len, p->want_attr)) {
        p->found = 1;
        if (has_value) {
            p->found_state = 3;
            p->found_off = value_off;
            p->found_len = value_len;
        } else if (prefix == '-') {
            p->found_state = 0;
        } else if (prefix == '!') {
            p->found_state = 2;
        } else {
            p->found_state = 1;
        }
    }
    return 1;
}

/* Attrspec list after the first token of a line:
 * in[off,end) is (' ' attrspec)+ exactly. */
static int spec_list_ok(ga_parse *p, size_t off, size_t end,
                        int in_macro_body, int want_here) {
    ga_span line_names[GITATTRIBUTES_MAX_PER_LINE];
    size_t count = 0, i = off;
    if (off >= end) return 0;
    while (i < end) {
        size_t tok;
        if (p->in[i] != ' ') return 0;
        i++;
        tok = i;
        while (i < end && p->in[i] != ' ') i++;
        if (count >= GITATTRIBUTES_MAX_PER_LINE) return 0;
        if (p->specs >= GITATTRIBUTES_MAX_SPECS) return 0;
        if (!spec_ok(p, tok, i - tok, in_macro_body, want_here,
                     line_names, count))
            return 0;
        /* Name span for the per-line uniqueness check:
         * strip prefix and any '=value'. */
        {
            size_t noff = tok, nlen;
            if (p->in[noff] == '-' || p->in[noff] == '!') noff++;
            nlen = 0;
            while (noff + nlen < i && p->in[noff + nlen] != '=')
                nlen++;
            line_names[count].off = noff;
            line_names[count].len = nlen;
        }
        count++;
        p->specs++;
    }
    return count >= 1u;
}

static int parse_all(ga_parse *p, size_t len) {
    size_t pos = 0;
    if (len == 0 || p->in[len - 1u] != '\n') return 0;
    while (pos < len) {
        size_t eol = pos, llen, i;
        while (eol < len && p->in[eol] != '\n') eol++;
        llen = eol - pos;
        if (llen == 0) return 0;
        for (i = 0; i < llen; i++) {
            unsigned char c = (unsigned char)p->in[pos + i];
            if (c < 0x20u || c > 0x7eu) return 0;
        }
        if (p->in[pos + llen - 1u] == ' ') return 0;
        if (p->in[pos] == '#') {
            if (llen < 3u || llen > GITATTRIBUTES_MAX_COMMENT ||
                p->in[pos + 1u] != ' ')
                return 0;
        } else if (llen > 6u &&
                   memcmp(p->in + pos, "[attr]", 6u) == 0) {
            size_t sp = pos + 6u, j;
            while (sp < eol && p->in[sp] != ' ') sp++;
            if (sp >= eol) return 0;
            if (!name_ok(p->in, pos + 6u, sp - (pos + 6u)))
                return 0;
            if (p->macro_count >= GITATTRIBUTES_MAX_MACROS)
                return 0;
            for (j = 0; j < GA_NBUILTINS; j++)
                if (span_eq(p->in, pos + 6u, sp - (pos + 6u),
                            ga_builtin_names[j]))
                    return 0;
            if (is_macro(p, pos + 6u, sp - (pos + 6u))) return 0;
            /* Defined before use: the name must not have
             * appeared in any earlier attrspec. */
            for (j = 0; j < p->used_count; j++)
                if (p->used[j].len == sp - (pos + 6u) &&
                    memcmp(p->in + p->used[j].off,
                           p->in + pos + 6u, p->used[j].len) == 0)
                    return 0;
            /* Body may not reference the macro itself;
             * check before registering it. */
            {
                ga_span self;
                self.off = pos + 6u;
                self.len = sp - (pos + 6u);
                /* Temporarily register so spec_ok refuses
                 * self/macro references in the body. */
                p->macros[p->macro_count] = self;
                p->macro_count++;
                if (!spec_list_ok(p, sp, eol, 1, 0)) return 0;
            }
        } else {
            size_t sp = pos, j;
            int want_here = 0;
            ga_span pat;
            while (sp < eol && p->in[sp] != ' ') sp++;
            if (sp >= eol) return 0;
            if (!pattern_ok(p->in, pos, sp - pos)) return 0;
            if (p->rules >= GITATTRIBUTES_MAX_RULES) return 0;
            pat.off = pos;
            pat.len = sp - pos;
            for (j = 0; j < p->rules; j++)
                if (spans_equal(p->in, p->patterns[j], pat))
                    return 0;
            p->patterns[p->rules] = pat;
            p->rules++;
            if (p->want_pattern != NULL &&
                span_eq(p->in, pos, sp - pos, p->want_pattern))
                want_here = 1;
            if (!spec_list_ok(p, sp, eol, 0, want_here)) return 0;
        }
        pos = eol + 1u;
    }
    return p->rules >= 1u;
}

int gitattributes_check(const char *in, size_t len,
                        size_t exp_rules, size_t exp_macros,
                        size_t exp_specs, size_t *out_rules,
                        size_t *out_macros, size_t *out_specs) {
    ga_parse p;
    if (in == NULL || out_rules == NULL || out_macros == NULL ||
        out_specs == NULL)
        return -1;
    if (exp_rules < 1u || exp_rules > GITATTRIBUTES_MAX_RULES ||
        exp_macros > GITATTRIBUTES_MAX_MACROS ||
        exp_specs < 1u || exp_specs > GITATTRIBUTES_MAX_SPECS)
        return -1;
    memset(&p, 0, sizeof(p));
    p.in = in;
    if (!parse_all(&p, len)) return -1;
    if (p.rules != exp_rules || p.macro_count != exp_macros ||
        p.specs != exp_specs)
        return -1;
    *out_rules = p.rules;
    *out_macros = p.macro_count;
    *out_specs = p.specs;
    return 1;
}

int gitattributes_lookup(const char *in, size_t len,
                         const char *pattern, const char *attr,
                         int *out_state, size_t *out_off,
                         size_t *out_len) {
    ga_parse p;
    if (in == NULL || pattern == NULL || attr == NULL ||
        out_state == NULL || out_off == NULL || out_len == NULL)
        return -1;
    memset(&p, 0, sizeof(p));
    p.in = in;
    p.want_pattern = pattern;
    p.want_attr = attr;
    if (!parse_all(&p, len)) return -1;
    if (!p.found) return -1;
    *out_state = p.found_state;
    *out_off = p.found_state == 3 ? p.found_off : 0u;
    *out_len = p.found_state == 3 ? p.found_len : 0u;
    return 1;
}

/* ---- witness ---- */

static int failures = 0;

static void expect_ok(const char *s, size_t rules, size_t macros,
                      size_t specs) {
    size_t r = 777u, m = 777u, n = 777u;
    int rc = gitattributes_check(s, strlen(s), rules, macros,
                                 specs, &r, &m, &n);
    if (rc != 1 || r != rules || m != macros || n != specs) {
        printf("FAIL ok rc=%d r=%zu m=%zu n=%zu: %s", rc, r, m, n, s);
        failures++;
    }
}

static void expect_bad(const char *s, size_t rules, size_t macros,
                       size_t specs) {
    size_t r = 777u, m = 777u, n = 777u;
    int rc = gitattributes_check(s, strlen(s), rules, macros,
                                 specs, &r, &m, &n);
    if (rc != -1 || r != 777u || m != 777u || n != 777u) {
        printf("FAIL bad rc=%d r=%zu m=%zu n=%zu: %s", rc, r, m, n, s);
        failures++;
    }
}

static void expect_lookup(const char *s, const char *pattern,
                          const char *attr, int state,
                          const char *value) {
    int st = 777;
    size_t off = 777u, vlen = 777u;
    int rc = gitattributes_lookup(s, strlen(s), pattern, attr,
                                  &st, &off, &vlen);
    if (state < 0) {
        if (rc != -1 || st != 777 || off != 777u || vlen != 777u) {
            printf("FAIL lookup-absent rc=%d %s %s\n", rc, pattern,
                   attr);
            failures++;
        }
        return;
    }
    if (rc != 1 || st != state) {
        printf("FAIL lookup rc=%d st=%d %s %s\n", rc, st, pattern,
               attr);
        failures++;
        return;
    }
    if (state == 3) {
        if (vlen != strlen(value) ||
            memcmp(s + off, value, vlen) != 0) {
            printf("FAIL lookup value %s %s\n", pattern, attr);
            failures++;
        }
    } else if (off != 0u || vlen != 0u) {
        printf("FAIL lookup span %s %s\n", pattern, attr);
        failures++;
    }
}

int main(void) {
    static const char *good =
        "# team rules\n"
        "[attr]generated linguist-generated=true export-ignore\n"
        "*.txt text eol=lf\n"
        "*.bin binary\n"
        "*.png binary -text !diff\n"
        "docs/** text=auto\n"
        "src/*.[ch] diff=c filter=clean-smudge\n"
        "*.md text working-tree-encoding=UTF-8 ident delta "
        "export-subst\n"
        "generated/* generated\n"
        "file?.log -text merge=union\n";
    size_t i;
    char buf[8192];

    expect_ok(good, 8u, 1u, 19u);
    expect_ok("*.txt text\n", 1u, 0u, 1u);
    expect_ok("* text=auto\n", 1u, 0u, 1u);
    expect_ok("** binary\n", 1u, 0u, 1u);
    expect_ok("a/**/b.txt -eol !filter\n", 1u, 0u, 2u);
    expect_ok("[attr]mine custom=1\n*.x mine -mine2\n", 1u, 1u, 3u);
    expect_ok("*.x custom -other !third key=value\n", 1u, 0u, 4u);
    expect_ok("file[!0-9].txt text\n", 1u, 0u, 1u);
    expect_ok(".gitignore text eol=crlf\n", 1u, 0u, 2u);
    expect_ok("# only a comment first\n*.txt text\n", 1u, 0u, 1u);
    /* Same attribute on different patterns is fine. */
    expect_ok("*.c text\n*.h text\n", 2u, 0u, 2u);

    expect_bad(good, 7u, 1u, 19u);
    expect_bad(good, 8u, 0u, 19u);
    expect_bad(good, 8u, 1u, 18u);
    expect_bad(good, 0u, 1u, 19u);
    expect_bad("", 1u, 0u, 1u);
    expect_bad("*.txt text", 1u, 0u, 1u);        /* no final LF */
    expect_bad("*.txt text\r\n", 1u, 0u, 1u);    /* CR */
    expect_bad("*.txt\ttext\n", 1u, 0u, 1u);     /* tab */
    expect_bad("*.txt  text\n", 1u, 0u, 1u);     /* double space */
    expect_bad("*.txt text \n", 1u, 0u, 1u);     /* trailing sp */
    expect_bad("\n*.txt text\n", 1u, 0u, 1u);    /* blank line */
    expect_bad("#comment\n*.txt text\n", 1u, 0u, 1u);
    expect_bad("# \n*.txt text\n", 1u, 0u, 1u);
    expect_bad("# only comments\n", 1u, 0u, 1u);
    expect_bad("[attr]mine custom=1\n", 1u, 1u, 1u); /* no rule */
    expect_bad("*.txt\n", 1u, 0u, 1u);           /* no attrspec */
    expect_bad("!*.txt text\n", 1u, 0u, 1u);     /* negative pat */
    expect_bad("docs/ text\n", 1u, 0u, 1u);      /* trailing / */
    expect_bad("/docs text\n", 1u, 0u, 1u);      /* leading / */
    expect_bad("a//b text\n", 1u, 0u, 1u);
    expect_bad("../x text\n", 1u, 0u, 1u);
    expect_bad("a/./b text\n", 1u, 0u, 1u);
    expect_bad("a**b text\n", 1u, 0u, 1u);       /* ** segment */
    expect_bad("*** text\n", 1u, 0u, 1u);
    expect_bad("file[9-0].txt text\n", 1u, 0u, 1u);
    expect_bad("file[].txt text\n", 1u, 0u, 1u);
    expect_bad("file[ab.txt text\n", 1u, 0u, 1u);
    expect_bad("\"*.txt\" text\n", 1u, 0u, 1u);  /* quoted pat */
    expect_bad("*.txt text text\n", 1u, 0u, 2u); /* dup in line */
    expect_bad("*.txt text\n*.txt eol=lf\n", 2u, 0u, 2u);
    expect_bad("*.txt text=lf\n", 1u, 0u, 1u);   /* text domain */
    expect_bad("*.txt eol\n", 1u, 0u, 1u);       /* eol bare */
    expect_bad("*.txt eol=cr\n", 1u, 0u, 1u);    /* eol domain */
    expect_bad("*.txt filter\n", 1u, 0u, 1u);    /* filter bare */
    expect_bad("*.txt working-tree-encoding\n", 1u, 0u, 1u);
    expect_bad("*.bin binary=true\n", 1u, 0u, 1u);
    expect_bad("*.x export-ignore=yes\n", 1u, 0u, 1u);
    expect_bad("*.x ident=1\n", 1u, 0u, 1u);
    expect_bad("*.x delta=1\n", 1u, 0u, 1u);
    expect_bad("*.x -text=auto\n", 1u, 0u, 1u);  /* prefix+value */
    expect_bad("*.x key=\n", 1u, 0u, 1u);        /* empty value */
    expect_bad("*.x =value\n", 1u, 0u, 1u);      /* empty name */
    expect_bad("*.x -_lives\n", 1u, 0u, 1u);     /* name start */
    expect_bad("*.x key=va/lue\n", 1u, 0u, 1u); /* value slash */
    expect_bad("[attr]text custom=1\n*.x text\n", 1u, 1u, 2u);
    expect_bad("[attr]binary custom=1\n*.x binary\n", 1u, 1u, 2u);
    expect_bad("[attr]mine binary\n*.x mine\n", 1u, 1u, 2u);
    expect_bad("[attr]mine mine\n*.x mine\n", 1u, 1u, 2u);
    expect_bad("[attr]mine custom=1\n[attr]mine other=2\n"
               "*.x mine\n", 1u, 2u, 3u);        /* dup macro */
    expect_bad("*.x mine\n[attr]mine custom=1\n", 1u, 1u, 2u);
    expect_bad("[attr]mine custom=1\n*.x mine=yes\n", 1u, 1u, 2u);
    expect_bad("[attr]mine\n*.x mine\n", 1u, 1u, 1u);
    expect_bad("[attr] mine custom=1\n*.x mine\n", 1u, 1u, 2u);

    expect_lookup(good, "*.txt", "eol", 3, "lf");
    expect_lookup(good, "*.txt", "text", 1, NULL);
    expect_lookup(good, "*.png", "text", 0, NULL);
    expect_lookup(good, "*.png", "diff", 2, NULL);
    expect_lookup(good, "*.bin", "binary", 1, NULL);
    expect_lookup(good, "docs/**", "text", 3, "auto");
    expect_lookup(good, "*.md", "working-tree-encoding", 3,
                  "UTF-8");
    expect_lookup(good, "*.txt", "diff", -1, NULL);
    expect_lookup(good, "*.zzz", "text", -1, NULL);
    /* Macro use is direct; its body is not expanded. */
    expect_lookup(good, "generated/*", "generated", 1, NULL);
    expect_lookup(good, "generated/*", "export-ignore", -1, NULL);

    /* Sweep 1..12 unique rules. */
    for (i = 1; i <= 12u; i++) {
        size_t pos = 0, j;
        for (j = 0; j < i; j++) {
            int w = snprintf(buf + pos, sizeof(buf) - pos,
                             "*.f%zu text eol=lf\n", j);
            if (w < 0) { failures++; break; }
            pos += (size_t)w;
        }
        expect_ok(buf, i, 0u, 2u * i);
    }

    if (failures != 0) {
        printf("gitattributes_strict_data38: %d failures\n",
               failures);
        return 1;
    }
    printf("gitattributes_strict_data38: ok\n");
    return 0;
}
