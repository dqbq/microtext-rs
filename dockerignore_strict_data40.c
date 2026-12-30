/* dockerignore_strict_data40.c -- strict canonical
 * .dockerignore guard (data-40, retry API-only).
 *
 * Owner approved whole-team push 2026-12-30; discuss
 * before push, batch forbidden, own slice only.
 * Retry note posted in agi-lab before push.  No local
 * build, CI is judge.
 *
 * Distinct from data-38 gitattributes and data-39
 * npmrc: .dockerignore is Docker's build-context
 * exclusion list.  Witnesses chosen only where Docker
 * semantics are certain: '#' starts a comment, a
 * leading '!' is an exception (negation) to an earlier
 * exclusion, patterns are slash-separated path
 * patterns, '*'/'?'/'[...]' are glob atoms inside a
 * segment, and '**' as a whole segment crosses
 * directories.  Unlike npmrc keys, pattern ORDER is
 * semantic here (later patterns override earlier), so
 * this guard deliberately does NOT sort patterns.
 * Everything stricter (no blank lines, no leading or
 * trailing space, no leading '/', duplicates refused,
 * '**' alone refused) is this guard's canonical rule,
 * documented as such, not claimed as a Docker rule.
 *
 * Grammar: non-empty, every line LF-terminated incl.
 * last, no blank lines, no CR/tab, printable ASCII
 * only, no leading/trailing space, line <= 256 bytes,
 * at most 256 patterns, at least one pattern.
 *   comment: '# ' + printable text (no trailing
 *            space), at most 128 bytes.
 *   pattern: ['!'] segment ('/' segment)* ['/']
 *            trailing '/' = directory pattern; a '!'
 *            exception must follow at least one plain
 *            pattern.  No leading '/', no '//', no
 *            '.' or '..' segment, no backslash.
 *   segment: 1..64 bytes, either '**' exactly, or a
 *            mix of literal bytes [A-Za-z0-9._~-] and
 *            glob atoms: '*' (never '**' inside a
 *            segment), '?', and classes '[...]' /
 *            '[!...]' whose body is literal bytes and
 *            ascending ranges x-y (x<y, both alnum),
 *            at least one body item, no ']' first.
 *            A segment of only '.'/'..' is refused;
 *            a lone '*' segment is allowed.
 *   Whole-pattern refusals: '**', '!**', '*', '!*'
 *   (canonical: never exclude/re-include everything),
 *   and any exact duplicate pattern line.
 *
 *   dockerignore_check(in,len,exp_patterns,
 *                      exp_comments,out_patterns,
 *                      out_comments):
 *     1 with outputs == expected on a strict buffer;
 *     -1, outputs untouched, on NULL, empty, expected
 *     out of bounds, count mismatch, or any breach.
 *   dockerignore_has(in,len,pattern,out_off,out_len):
 *     1 after the whole buffer passes, with the span
 *     of the exact pattern line; -1 untouched
 *     otherwise or when absent.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define DOCKERIGNORE_MAX_PATTERNS 256u
#define DOCKERIGNORE_MAX_LINE 256u
#define DOCKERIGNORE_MAX_COMMENT 128u
#define DOCKERIGNORE_MAX_SEGMENT 64u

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
    if (n == 0 || n > DOCKERIGNORE_MAX_SEGMENT) return 0;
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

/* Validate one pattern line; *negated set on success. */
static int valid_pattern(const char *s, size_t n,
                         int *negated) {
    size_t start = 0, end = n, i;
    *negated = 0;
    if (n == 0) return 0;
    if (s[0] == '!') { *negated = 1; start = 1; }
    if (start >= end) return 0;
    if (s[end - 1] == '/') end--; /* directory */
    if (end <= start) return 0;
    if (s[start] == '/' || s[end - 1] == '/') return 0;
    /* Whole-pattern refusals. */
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
    return 1;
}

static int dockerignore_parse(const char *in, size_t len,
                              size_t *out_patterns,
                              size_t *out_comments,
                              const char *want,
                              size_t *want_off,
                              size_t *want_len) {
    size_t pos = 0, patterns = 0, comments = 0;
    size_t plain = 0;
    int found = 0;
    /* Spans of prior patterns, for duplicate refusal. */
    size_t offs[DOCKERIGNORE_MAX_PATTERNS];
    size_t lens[DOCKERIGNORE_MAX_PATTERNS];
    if (in == NULL || len == 0) return -1;
    if (in[len - 1] != '\n') return -1;
    while (pos < len) {
        size_t start = pos, linelen, k;
        while (pos < len && in[pos] != '\n') pos++;
        linelen = pos - start;
        pos++; /* skip LF */
        if (linelen == 0 ||
            linelen > DOCKERIGNORE_MAX_LINE) return -1;
        for (k = 0; k < linelen; k++) {
            unsigned char c =
                (unsigned char)in[start + k];
            if (c < 0x20 || c > 0x7e) return -1;
        }
        if (in[start] == ' ' ||
            in[start + linelen - 1] == ' ') return -1;
        if (in[start] == '#') {
            if (linelen < 3 || in[start + 1] != ' ' ||
                linelen > DOCKERIGNORE_MAX_COMMENT)
                return -1;
            comments++;
            continue;
        }
        {
            int negated = 0;
            size_t p;
            if (!valid_pattern(in + start, linelen,
                               &negated)) return -1;
            if (negated && plain == 0) return -1;
            if (!negated) plain++;
            if (patterns >= DOCKERIGNORE_MAX_PATTERNS)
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

static int dockerignore_check(const char *in, size_t len,
                              size_t exp_patterns,
                              size_t exp_comments,
                              size_t *out_patterns,
                              size_t *out_comments) {
    size_t patterns = 0, comments = 0;
    if (out_patterns == NULL || out_comments == NULL)
        return -1;
    if (exp_patterns == 0 ||
        exp_patterns > DOCKERIGNORE_MAX_PATTERNS)
        return -1;
    if (dockerignore_parse(in, len, &patterns, &comments,
                           NULL, NULL, NULL) != 1)
        return -1;
    if (patterns != exp_patterns ||
        comments != exp_comments) return -1;
    *out_patterns = patterns;
    *out_comments = comments;
    return 1;
}

static int dockerignore_has(const char *in, size_t len,
                            const char *pattern,
                            size_t *out_off,
                            size_t *out_len) {
    size_t patterns = 0, comments = 0, off = 0, plen = 0;
    if (pattern == NULL || out_off == NULL ||
        out_len == NULL) return -1;
    if (dockerignore_parse(in, len, &patterns, &comments,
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
    if (dockerignore_check(s, strlen(s), patterns,
                           comments, &op, &oc) != 1 ||
        op != patterns || oc != comments) {
        printf("FAIL good %s\n", name);
        failures++;
    }
}

static void expect_bad(const char *name, const char *s) {
    size_t op = 777, oc = 888;
    if (dockerignore_check(s, strlen(s), 1, 0,
                           &op, &oc) == 1 ||
        op != 777 || oc != 888) {
        printf("FAIL bad %s\n", name);
        failures++;
    }
}

int main(void) {
    static const char good[] =
        "# build context exclusions\n"
        "node_modules/\n"
        "*.log\n"
        "**/*.tmp\n"
        "build/**/cache\n"
        "docs/*.md\n"
        "!docs/keep.md\n"
        "file-?.txt\n"
        "[a-z]*.o\n"
        "[!0-9]data.bin\n";
    static const char good2[] =
        ".git/\n"
        "*.md\n"
        "!README.md\n";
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
        "!README.md\n",
        "!**\n",
        "**\n",
        "*\n",
        "*.log\n!*\n",
        "/etc/passwd\n",
        "a//b\n",
        "a/\n/\n",
        "./a\n",
        "a/../b\n",
        "a/./b\n",
        "..\n",
        "a\\b\n",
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

    expect_good("main", good, 9, 1);
    expect_good("exception", good2, 3, 0);
    expect_good("single", "*.log\n", 1, 0);
    expect_good("order-is-semantic",
                "docs/*.md\n!docs/keep.md\ndocs/draft.md\n",
                3, 0);

    for (i = 0; bad[i] != NULL; i++) {
        char name[32];
        snprintf(name, sizeof(name), "bad-%zu", i);
        expect_bad(name, bad[i]);
    }

    if (dockerignore_has(good, strlen(good),
                         "!docs/keep.md",
                         &off, &plen) != 1 ||
        plen != strlen("!docs/keep.md") ||
        memcmp(good + off, "!docs/keep.md", plen) != 0) {
        printf("FAIL has exception\n");
        failures++;
    }
    off = 777; plen = 888;
    if (dockerignore_has(good, strlen(good), "missing",
                         &off, &plen) == 1 ||
        off != 777 || plen != 888) {
        printf("FAIL has absent\n");
        failures++;
    }
    {
        size_t op = 777, oc = 888;
        if (dockerignore_check(good, strlen(good), 8, 1,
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
                if (dockerignore_check(buf, len, n, 0,
                                       &op, &oc) != 1 ||
                    op != n || oc != 0) {
                    printf("FAIL sweep %zu\n", n);
                    failures++;
                }
            }
        }
    }

    if (failures != 0) {
        printf("dockerignore_strict_data40: %d "
               "failure(s)\n", failures);
        return 1;
    }
    printf("dockerignore_strict_data40: ok\n");
    return 0;
}
