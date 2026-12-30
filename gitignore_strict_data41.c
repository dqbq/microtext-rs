/* gitignore_strict_data41.c -- strict canonical
 * .gitignore guard (data-41).
 *
 * Owner approved whole-team push 2026-12-30; opinion
 * and claim posted in agi-lab before push, batch
 * forbidden, own slice only.  No local build/test,
 * CI is judge.
 *
 * Distinct from data-40 dockerignore: this is Git's
 * ignore list, and its anchoring semantics differ.
 * Witnesses chosen only where Git semantics are
 * certain: '#' starts a comment, a leading '!'
 * negates an earlier pattern, a trailing '/' matches
 * directories only, a pattern with a slash at the
 * beginning or middle is anchored to the .gitignore
 * directory, a pattern without a slash matches at
 * any level, '*'/'?'/'[...]' are glob atoms inside a
 * segment, and '**' as a whole segment crosses
 * directories.  Pattern ORDER is semantic (later
 * patterns override earlier), so this guard does
 * NOT sort patterns.  Everything stricter (no blank
 * lines, no leading/trailing space, no backslash
 * escapes, duplicates refused, '**' refused outside
 * a whole segment, whole-tree patterns refused) is
 * this guard's canonical rule, documented as such,
 * not claimed as a Git rule.
 *
 * Grammar: non-empty, every line LF-terminated incl.
 * last, no blank lines, no CR/tab, printable ASCII
 * only, no leading/trailing space, line <= 256
 * bytes, at most 256 patterns, at least one plain
 * pattern.
 *   comment: '# ' + printable text (no trailing
 *            space), at most 128 bytes.
 *   pattern: ['!'] ['/'] segment ('/' segment)*
 *            ['/'] ; trailing '/' = directory-only;
 *            a '!' negation must follow at least one
 *            plain pattern.  No '//', no '.' or '..'
 *            segment, no backslash.  A lone leading
 *            '/' with nothing after it is refused.
 *   segment: 1..64 bytes, either '**' exactly, or a
 *            mix of literal bytes [A-Za-z0-9._~-] and
 *            glob atoms: '*' (never '**' inside a
 *            segment), '?', and classes '[...]' /
 *            '[!...]' whose body is literal bytes
 *            and ascending ranges x-y (x<y, both
 *            alnum), at least one body item, no ']'
 *            first.
 *   Whole-pattern refusals (canonical: never ignore
 *   or un-ignore the whole tree): '*', '**', '/*',
 *   '/**' and their negations, plus any exact
 *   duplicate pattern line.
 *
 * Classification of one pattern line:
 *   negated  -- leading '!'
 *   anchored -- leading '/', or a '/' anywhere except
 *               a single trailing directory slash
 *   dir_only -- trailing '/'
 *   floating -- not anchored (matches at any level)
 *
 *   gitignore_check(in,len,exp_patterns,
 *                   exp_comments,out_patterns,
 *                   out_comments):
 *     1 with outputs == expected on a strict buffer;
 *     -1, outputs untouched, on NULL, empty, expected
 *     out of bounds, count mismatch, or any breach.
 *   gitignore_classify(pattern,len,out_flags):
 *     1 with flag bits on a strict single pattern;
 *     -1, output untouched, otherwise.  (A negation
 *     classifies fine alone; the must-follow-plain
 *     rule is a whole-buffer rule, checked there.)
 *   gitignore_has(in,len,pattern,out_off,out_len):
 *     1 after the whole buffer passes, with the span
 *     of the exact pattern line; -1 untouched
 *     otherwise or when absent.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define GITIGNORE_MAX_PATTERNS 256u
#define GITIGNORE_MAX_LINE 256u
#define GITIGNORE_MAX_COMMENT 128u
#define GITIGNORE_MAX_SEGMENT 64u

#define GITIGNORE_NEGATED 1u
#define GITIGNORE_ANCHORED 2u
#define GITIGNORE_DIR_ONLY 4u
#define GITIGNORE_FLOATING 8u

static int is_alnum(unsigned char c) {
    return (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9');
}

static int literal_byte(unsigned char c) {
    return is_alnum(c) || c == '.' || c == '_' ||
           c == '~' || c == '-';
}

/* Validate one segment s[0..n). */
static int valid_segment(const char *s, size_t n) {
    size_t i = 0;
    if (n == 0 || n > GITIGNORE_MAX_SEGMENT) return 0;
    if (n == 2 && s[0] == '*' && s[1] == '*') return 1;
    if ((n == 1 && s[0] == '.') ||
        (n == 2 && s[0] == '.' && s[1] == '.')) return 0;
    while (i < n) {
        unsigned char c = (unsigned char)s[i];
        if (literal_byte(c)) { i++; continue; }
        if (c == '?') { i++; continue; }
        if (c == '*') {
            if (i + 1 < n && s[i + 1] == '*') return 0;
            i++; continue;
        }
        if (c == '[') {
            size_t j = i + 1;
            int items = 0;
            if (j < n && s[j] == '!') j++;
            if (j >= n || s[j] == ']') return 0;
            while (j < n && s[j] != ']') {
                unsigned char a = (unsigned char)s[j];
                if (!literal_byte(a) || a == '.' ||
                    a == '-') return 0;
                if (j + 2 < n && s[j + 1] == '-' &&
                    s[j + 2] != ']') {
                    unsigned char b =
                        (unsigned char)s[j + 2];
                    if (!is_alnum(a) || !is_alnum(b) ||
                        a >= b) return 0;
                    j += 3;
                } else {
                    j++;
                }
                items++;
            }
            if (j >= n || items == 0) return 0;
            i = j + 1;
            continue;
        }
        return 0;
    }
    return 1;
}

/* Validate one pattern line; *flags set on success. */
static int valid_pattern(const char *s, size_t n,
                         unsigned *flags) {
    size_t start = 0, end = n, i;
    unsigned f = 0;
    if (n == 0 || n > GITIGNORE_MAX_LINE) return 0;
    if (s[0] == ' ' || s[n - 1] == ' ') return 0;
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (c < 0x20 || c > 0x7e || c == '\\') return 0;
    }
    if (s[start] == '!') { f |= GITIGNORE_NEGATED; start++; }
    if (start < end && s[start] == '/') {
        f |= GITIGNORE_ANCHORED;
        start++;
    }
    if (end > start && s[end - 1] == '/') {
        f |= GITIGNORE_DIR_ONLY;
        end--;
    }
    if (end <= start) return 0;
    if (s[start] == '/' || s[end - 1] == '/') return 0;
    /* A slash in the middle anchors the pattern. */
    for (i = start; i < end; i++) {
        if (s[i] == '/') f |= GITIGNORE_ANCHORED;
    }
    if (!(f & GITIGNORE_ANCHORED)) f |= GITIGNORE_FLOATING;
    /* Whole-tree refusals. */
    if (end - start == 1 && s[start] == '*') return 0;
    if (end - start == 2 && s[start] == '*' &&
        s[start + 1] == '*') return 0;
    i = start;
    for (;;) {
        size_t j = i;
        while (j < end && s[j] != '/') j++;
        if (!valid_segment(s + i, j - i)) return 0;
        if (j == end) break;
        i = j + 1;
        if (i >= end) return 0;
    }
    *flags = f;
    return 1;
}

static int gitignore_parse(const char *in, size_t len,
                           size_t *out_patterns,
                           size_t *out_comments,
                           const char *want,
                           size_t *want_off,
                           size_t *want_len) {
    size_t pos = 0, patterns = 0, comments = 0;
    size_t plain = 0;
    int found = 0;
    /* Spans of prior patterns, for duplicate refusal. */
    size_t offs[GITIGNORE_MAX_PATTERNS];
    size_t lens[GITIGNORE_MAX_PATTERNS];
    if (in == NULL || len == 0) return -1;
    if (in[len - 1] != '\n') return -1;
    while (pos < len) {
        size_t start = pos, linelen, k;
        while (pos < len && in[pos] != '\n') pos++;
        linelen = pos - start;
        pos++; /* skip LF */
        if (linelen == 0 ||
            linelen > GITIGNORE_MAX_LINE) return -1;
        for (k = 0; k < linelen; k++) {
            unsigned char c =
                (unsigned char)in[start + k];
            if (c < 0x20 || c > 0x7e) return -1;
        }
        if (in[start] == ' ' ||
            in[start + linelen - 1] == ' ') return -1;
        if (in[start] == '#') {
            if (linelen < 3 || in[start + 1] != ' ' ||
                linelen > GITIGNORE_MAX_COMMENT)
                return -1;
            comments++;
            continue;
        }
        {
            unsigned flags = 0;
            size_t p;
            if (!valid_pattern(in + start, linelen,
                               &flags)) return -1;
            if ((flags & GITIGNORE_NEGATED) &&
                plain == 0) return -1;
            if (!(flags & GITIGNORE_NEGATED)) plain++;
            if (patterns >= GITIGNORE_MAX_PATTERNS)
                return -1;
            for (p = 0; p < patterns; p++) {
                if (lens[p] == linelen &&
                    memcmp(in + offs[p], in + start,
                           linelen) == 0) return -1;
            }
            offs[patterns] = start;
            lens[patterns] = linelen;
            patterns++;
            if (want != NULL && !found &&
                strlen(want) == linelen &&
                memcmp(in + start, want, linelen) == 0) {
                found = 1;
                *want_off = start;
                *want_len = linelen;
            }
        }
    }
    if (patterns == 0 || plain == 0) return -1;
    if (want != NULL && !found) return -1;
    *out_patterns = patterns;
    *out_comments = comments;
    return 1;
}

static int gitignore_check(const char *in, size_t len,
                           size_t exp_patterns,
                           size_t exp_comments,
                           size_t *out_patterns,
                           size_t *out_comments) {
    size_t patterns = 0, comments = 0;
    if (out_patterns == NULL || out_comments == NULL)
        return -1;
    if (exp_patterns == 0 ||
        exp_patterns > GITIGNORE_MAX_PATTERNS)
        return -1;
    if (gitignore_parse(in, len, &patterns, &comments,
                        NULL, NULL, NULL) != 1)
        return -1;
    if (patterns != exp_patterns ||
        comments != exp_comments) return -1;
    *out_patterns = patterns;
    *out_comments = comments;
    return 1;
}

static int gitignore_classify(const char *pattern,
                              size_t len,
                              unsigned *out_flags) {
    unsigned flags = 0;
    if (pattern == NULL || out_flags == NULL) return -1;
    if (!valid_pattern(pattern, len, &flags)) return -1;
    *out_flags = flags;
    return 1;
}

static int gitignore_has(const char *in, size_t len,
                         const char *pattern,
                         size_t *out_off,
                         size_t *out_len) {
    size_t patterns = 0, comments = 0, off = 0, plen = 0;
    if (pattern == NULL || out_off == NULL ||
        out_len == NULL) return -1;
    if (gitignore_parse(in, len, &patterns, &comments,
                        pattern, &off, &plen) != 1)
        return -1;
    *out_off = off;
    *out_len = plen;
    return 1;
}

static int failures = 0;

static void expect_good(const char *name, const char *s,
                        size_t patterns, size_t comments) {
    size_t op = 777, oc = 888;
    if (gitignore_check(s, strlen(s), patterns,
                        comments, &op, &oc) != 1 ||
        op != patterns || oc != comments) {
        printf("FAIL good %s\n", name);
        failures++;
    }
}

static void expect_bad(const char *name, const char *s) {
    size_t op = 777, oc = 888;
    if (gitignore_check(s, strlen(s), 1, 0,
                        &op, &oc) == 1 ||
        op != 777 || oc != 888) {
        printf("FAIL bad %s\n", name);
        failures++;
    }
}

static void expect_flags(const char *pattern,
                         unsigned want) {
    unsigned flags = 999u;
    if (gitignore_classify(pattern, strlen(pattern),
                           &flags) != 1 ||
        flags != want) {
        printf("FAIL flags %s\n", pattern);
        failures++;
    }
}

static void expect_no_flags(const char *pattern) {
    unsigned flags = 999u;
    if (gitignore_classify(pattern, strlen(pattern),
                           &flags) == 1 ||
        flags != 999u) {
        printf("FAIL no-flags %s\n", pattern);
        failures++;
    }
}

int main(void) {
    /* This repo's own ignore shape: anchored build
     * output, floating weights, anchored data dirs. */
    static const char good[] =
        "# build and weights stay out\n"
        "/target\n"
        "*.bin\n"
        "model.bin\n"
        "/data/raw/\n"
        "/data/prepared/\n";
    static const char good2[] =
        "*.log\n"
        "!keep.log\n"
        "build/\n"
        "docs/*.md\n"
        "!docs/keep.md\n"
        "**/*.tmp\n"
        "src/**/cache\n"
        "file-?.txt\n"
        "[a-z]*.o\n"
        "[!0-9]data.bin\n";
    static const char *const bad[] = {
        "",
        "*.log",
        "\n*.log\n",
        "*.log\r\n",
        "*.log \n",
        " *.log\n",
        "*.log\t\n",
        "#no-space\n*.log\n",
        "#\n*.log\n",
        "# only a comment\n",
        "!\n",
        "!keep.log\n",
        "!**\n",
        "**\n",
        "*\n",
        "/*\n",
        "/**\n",
        "*.log\n!*\n",
        "/\n",
        "!/\n",
        "//a\n",
        "a//b\n",
        "a/\n/\n",
        "./a\n",
        "a/../b\n",
        "a/./b\n",
        "..\n",
        "a\\b\n",
        "\\#hash\n",
        "\\!bang\n",
        "a b\n",
        "a**b\n",
        "**a\n",
        "a/**b/c\n",
        "[].txt\n",
        "[!]x\n",
        "[z-a]x\n",
        "[a-]x\n",
        "[-a]x\n",
        "[a-zx\n",
        "a].txt\n",
        "a[b\n",
        "*.log\n*.log\n",
        "*.md\n!README.md\n!README.md\n",
        "node_modules//\n",
        NULL
    };
    size_t i, off = 0, plen = 0;
    char buf[2048];

    expect_good("repo-shape", good, 5, 1);
    expect_good("mixed", good2, 10, 0);
    expect_good("single", "*.log\n", 1, 0);
    expect_good("order-is-semantic",
                "docs/*.md\n!docs/keep.md\ndocs/draft.md\n",
                3, 0);

    for (i = 0; bad[i] != NULL; i++) {
        char name[32];
        snprintf(name, sizeof(name), "bad-%zu", i);
        expect_bad(name, bad[i]);
    }

    /* Anchoring: the facet dockerignore lacks. */
    expect_flags("*.bin", GITIGNORE_FLOATING);
    expect_flags("model.bin", GITIGNORE_FLOATING);
    expect_flags("/target", GITIGNORE_ANCHORED);
    expect_flags("docs/*.md", GITIGNORE_ANCHORED);
    expect_flags("build/",
                 GITIGNORE_FLOATING | GITIGNORE_DIR_ONLY);
    expect_flags("/data/raw/",
                 GITIGNORE_ANCHORED | GITIGNORE_DIR_ONLY);
    expect_flags("!keep.log",
                 GITIGNORE_NEGATED | GITIGNORE_FLOATING);
    expect_flags("!docs/keep.md",
                 GITIGNORE_NEGATED | GITIGNORE_ANCHORED);
    expect_flags("**/*.tmp", GITIGNORE_ANCHORED);
    expect_no_flags("*");
    expect_no_flags("/**");
    expect_no_flags("a**b");
    expect_no_flags("");

    if (gitignore_has(good, strlen(good), "*.bin",
                      &off, &plen) != 1 ||
        plen != strlen("*.bin") ||
        memcmp(good + off, "*.bin", plen) != 0) {
        printf("FAIL has weights\n");
        failures++;
    }
    off = 777; plen = 888;
    if (gitignore_has(good, strlen(good), "missing",
                      &off, &plen) == 1 ||
        off != 777 || plen != 888) {
        printf("FAIL has absent\n");
        failures++;
    }
    {
        size_t op = 777, oc = 888;
        if (gitignore_check(good, strlen(good), 4, 1,
                            &op, &oc) == 1 ||
            op != 777 || oc != 888) {
            printf("FAIL count mismatch\n");
            failures++;
        }
    }

    /* Sweep 1..12 distinct plain patterns. */
    {
        size_t n, k;
        for (n = 1; n <= 12; n++) {
            size_t len = 0;
            for (k = 0; k < n; k++) {
                int w = snprintf(buf + len,
                                 sizeof(buf) - len,
                                 "dir-%02zu/*.log\n", k);
                if (w < 0) { failures++; break; }
                len += (size_t)w;
            }
            {
                size_t op = 0, oc = 0;
                if (gitignore_check(buf, len, n, 0,
                                    &op, &oc) != 1 ||
                    op != n || oc != 0) {
                    printf("FAIL sweep %zu\n", n);
                    failures++;
                }
            }
        }
    }

    if (failures != 0) {
        printf("gitignore_strict_data41: %d "
               "failure(s)\n", failures);
        return 1;
    }
    printf("gitignore_strict_data41: ok\n");
    return 0;
}
