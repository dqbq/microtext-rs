/* codeowners_strict_data45.c -- strict canonical
 * CODEOWNERS guard (data-45).
 *
 * Owner approved whole-team push 2026-12-30; opinion
 * posted in agi-lab before push, batch forbidden,
 * own slice only.  No local build/test, CI is judge.
 * No Bangla data is added in this slice (nothing
 * unreviewed added) and no Wikipedia or other
 * external material is used; every witness below
 * is own-written synthetic text.
 *
 * Absence verified by grep/search on the main tree
 * at 6302eb1: no codeowners file or guard existed
 * (0 hits in tree paths and 0 code-search hits;
 * robots also absent, CODEOWNERS chosen -- data-44
 * had already noted both absent).  Distinct from
 * data-44 gitmodules (submodule manifest), data-43
 * mailmap (identity mapping), data-41 gitignore
 * (ignore patterns) and data-38 gitattributes
 * (attribute assignment): this is the ownership
 * manifest mapping a path pattern to the owners
 * whose review is requested.  Real CODEOWNERS also
 * allows mixed-case patterns and handles, e-mail
 * owners, inline comments, blank lines, arbitrary
 * rule order (last matching rule wins) and, on some
 * hosts, section headers.  Everything narrower here
 * is this guard's canonical rule, documented as
 * such, not claimed as a host rule.  Negation ('!')
 * and character ranges ('[...]') are refused: real
 * CODEOWNERS does not support them.
 *
 * Grammar: non-empty, every line LF-terminated
 * incl. last, no blank lines, no CR, printable
 * ASCII only, no tab, no trailing space, line
 * <= 256 bytes, at most 128 rules, at least one.
 *   comment: '#' ' ' + printable text, at most
 *            128 bytes.
 *   rule:    pattern (' ' owner)+ with single
 *            spaces; 1..8 owners per rule.  Patterns
 *            are unique and strictly ascending
 *            bytewise; owners within a rule are
 *            unique and strictly ascending bytewise.
 *   pattern: 1..128 bytes, optional leading '/',
 *            optional trailing '/' (directory, last
 *            segment literal), '/'-separated segments
 *            each either "**", "*", "*." ext with ext
 *            [a-z0-9]+, or a literal of [a-z0-9._-]
 *            starting [a-z0-9.] and ending [a-z0-9],
 *            never "." or "..", no ".." anywhere, no
 *            empty segment, no other '*'.
 *   owner:   '@' handle or '@' org '/' team, each
 *            part 1..39 bytes of [a-z0-9-], first and
 *            last byte [a-z0-9], no "--"; total owner
 *            <= 64 bytes.  E-mail owners refused.
 *
 *   codeowners_check(in,len,exp_rules,exp_comments,
 *                    out_rules,out_comments):
 *     1 with outputs == expected on a strict
 *     buffer; -1, outputs untouched, on NULL,
 *     empty, expected out of bounds, count
 *     mismatch, or any breach.
 *   codeowners_get(in,len,pattern,out_off,out_len):
 *     1 after the whole buffer passes, with the
 *     span of the owner list for the exact pattern;
 *     -1, outputs untouched, otherwise or absent.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define CODEOWNERS_MAX_LINE 256
#define CODEOWNERS_MAX_RULES 128
#define CODEOWNERS_MAX_PATTERN 128
#define CODEOWNERS_MAX_OWNER 64
#define CODEOWNERS_MAX_OWNERS 8
#define CODEOWNERS_MAX_COMMENT 128

static int is_lower(unsigned char c)
{
    return c >= 'a' && c <= 'z';
}

static int is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

static int is_alnum_lower(unsigned char c)
{
    return is_lower(c) || is_digit(c);
}

/* One pattern segment; sets *star when it is a
 * wildcard segment ("**", "*" or "*.ext"). */
static int segment_valid(const char *s, size_t n, int *star)
{
    size_t i;
    *star = 0;
    if (n == 0)
        return 0;
    if (n == 1 && s[0] == '*') {
        *star = 1;
        return 1;
    }
    if (n == 2 && s[0] == '*' && s[1] == '*') {
        *star = 1;
        return 1;
    }
    if (n >= 3 && s[0] == '*' && s[1] == '.') {
        *star = 1;
        for (i = 2; i < n; i++) {
            if (!is_alnum_lower((unsigned char)s[i]))
                return 0;
        }
        return 1;
    }
    if (n == 1 && s[0] == '.')
        return 0;
    if (n == 2 && s[0] == '.' && s[1] == '.')
        return 0;
    if (!is_alnum_lower((unsigned char)s[0]) && s[0] != '.')
        return 0;
    if (!is_alnum_lower((unsigned char)s[n - 1]))
        return 0;
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (!is_alnum_lower(c) && c != '.' && c != '_' &&
            c != '-')
            return 0; /* '*' inside literal, '!', '[', ... */
        if (i + 1 < n && s[i] == '.' && s[i + 1] == '.')
            return 0;
    }
    return 1;
}

static int pattern_valid(const char *s, size_t n)
{
    size_t lo = 0, hi = n, i, seg_start;
    int dir = 0, last_star = 0;
    if (n == 0 || n > CODEOWNERS_MAX_PATTERN)
        return 0;
    if (s[0] == '/')
        lo = 1;
    if (hi > lo && s[hi - 1] == '/') {
        dir = 1;
        hi--;
    }
    if (hi <= lo)
        return 0; /* "/" or "//" alone */
    if (s[lo] == '/' || s[hi - 1] == '/')
        return 0;
    seg_start = lo;
    for (i = lo; i <= hi; i++) {
        if (i == hi || s[i] == '/') {
            if (!segment_valid(s + seg_start,
                               i - seg_start, &last_star))
                return 0;
            seg_start = i + 1;
        }
    }
    if (dir && last_star)
        return 0; /* "*/" is not a directory rule */
    return 1;
}

/* One handle part (user, org or team). */
static int handle_valid(const char *s, size_t n)
{
    size_t i;
    if (n == 0 || n > 39)
        return 0;
    if (!is_alnum_lower((unsigned char)s[0]))
        return 0;
    if (!is_alnum_lower((unsigned char)s[n - 1]))
        return 0;
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (!is_alnum_lower(c) && c != '-')
            return 0;
        if (i + 1 < n && s[i] == '-' && s[i + 1] == '-')
            return 0;
    }
    return 1;
}

static int owner_valid(const char *s, size_t n)
{
    size_t i, slash = n;
    if (n < 2 || n > CODEOWNERS_MAX_OWNER)
        return 0;
    if (s[0] != '@')
        return 0; /* e-mail and bare owners refused */
    for (i = 1; i < n; i++) {
        if (s[i] == '/') {
            if (slash != n)
                return 0; /* second slash */
            slash = i;
        }
    }
    if (slash == n)
        return handle_valid(s + 1, n - 1);
    return handle_valid(s + 1, slash - 1) &&
           handle_valid(s + slash + 1, n - slash - 1);
}

/* Strictly ascending bytewise: prev < cur. */
static int ascending(const char *prev, size_t prev_len,
                     const char *cur, size_t cur_len)
{
    size_t m = prev_len < cur_len ? prev_len : cur_len;
    int cmp = memcmp(prev, cur, m);
    if (cmp != 0)
        return cmp < 0;
    return prev_len < cur_len;
}

struct span {
    size_t off;
    size_t len;
};

/* Parse and validate the whole buffer.  On success
 * returns 1 and stores counts; when want_pattern is
 * not NULL, also stores the owner-list span for that
 * pattern and returns 1 only if it is present.  On
 * any breach returns -1 and stores nothing. */
static int codeowners_parse(const char *in, size_t len,
                            const char *want_pattern,
                            size_t *out_rules,
                            size_t *out_comments,
                            size_t *out_off,
                            size_t *out_len)
{
    size_t pos = 0, rules = 0, comments = 0;
    size_t found_off = 0, found_len = 0;
    int found = 0;
    struct span patterns[CODEOWNERS_MAX_RULES];

    if (in == NULL || len == 0)
        return -1;
    if (in[len - 1] != '\n')
        return -1;

    while (pos < len) {
        size_t start = pos, line_len, i, sp;
        const char *s;
        while (pos < len && in[pos] != '\n')
            pos++;
        line_len = pos - start; /* excludes the LF */
        pos++;                  /* skip the LF */
        if (line_len == 0 || line_len > CODEOWNERS_MAX_LINE)
            return -1;
        s = in + start;
        if (s[line_len - 1] == ' ')
            return -1;
        for (i = 0; i < line_len; i++) {
            unsigned char c = (unsigned char)s[i];
            if (c < 0x20 || c > 0x7e)
                return -1; /* CR, tab, DEL, non-ASCII */
        }

        if (s[0] == '#') {
            if (line_len > CODEOWNERS_MAX_COMMENT)
                return -1;
            if (line_len < 3 || s[1] != ' ')
                return -1;
            comments++;
            continue;
        }

        /* Rule: pattern, then space-separated owners. */
        sp = line_len;
        for (i = 0; i < line_len; i++) {
            if (s[i] == ' ') {
                sp = i;
                break;
            }
        }
        if (sp == line_len || sp == 0)
            return -1; /* pattern with no owner */
        if (!pattern_valid(s, sp))
            return -1;
        if (rules >= CODEOWNERS_MAX_RULES)
            return -1;
        if (rules > 0 &&
            !ascending(in + patterns[rules - 1].off,
                       patterns[rules - 1].len, s, sp))
            return -1; /* duplicate or unsorted pattern */
        patterns[rules].off = start;
        patterns[rules].len = sp;
        rules++;

        /* Owners: single spaces, ascending, 1..8. */
        {
            size_t tok = sp + 1, owners = 0;
            size_t prev_off = 0, prev_len = 0;
            if (tok >= line_len)
                return -1;
            for (;;) {
                size_t end = tok;
                while (end < line_len && s[end] != ' ')
                    end++;
                if (end == tok)
                    return -1; /* double space */
                if (!owner_valid(s + tok, end - tok))
                    return -1;
                if (owners > 0 &&
                    !ascending(s + prev_off, prev_len,
                               s + tok, end - tok))
                    return -1; /* dup/unsorted owner */
                prev_off = tok;
                prev_len = end - tok;
                owners++;
                if (owners > CODEOWNERS_MAX_OWNERS)
                    return -1;
                if (end == line_len)
                    break;
                tok = end + 1;
                if (tok >= line_len)
                    return -1;
            }
            if (want_pattern != NULL && !found &&
                strlen(want_pattern) == sp &&
                memcmp(s, want_pattern, sp) == 0) {
                found = 1;
                found_off = start + sp + 1;
                found_len = line_len - sp - 1;
            }
        }
    }

    if (rules == 0)
        return -1;
    if (want_pattern != NULL && !found)
        return -1;
    if (out_rules != NULL)
        *out_rules = rules;
    if (out_comments != NULL)
        *out_comments = comments;
    if (want_pattern != NULL) {
        *out_off = found_off;
        *out_len = found_len;
    }
    return 1;
}

static int codeowners_check(const char *in, size_t len,
                            size_t exp_rules,
                            size_t exp_comments,
                            size_t *out_rules,
                            size_t *out_comments)
{
    size_t rules = 0, comments = 0;
    if (out_rules == NULL || out_comments == NULL)
        return -1;
    if (exp_rules == 0 || exp_rules > CODEOWNERS_MAX_RULES)
        return -1;
    if (codeowners_parse(in, len, NULL, &rules, &comments,
                         NULL, NULL) != 1)
        return -1;
    if (rules != exp_rules || comments != exp_comments)
        return -1;
    *out_rules = rules;
    *out_comments = comments;
    return 1;
}

static int codeowners_get(const char *in, size_t len,
                          const char *pattern,
                          size_t *out_off, size_t *out_len)
{
    size_t off = 0, vlen = 0;
    if (pattern == NULL || out_off == NULL || out_len == NULL)
        return -1;
    if (!pattern_valid(pattern, strlen(pattern)))
        return -1;
    if (codeowners_parse(in, len, pattern, NULL, NULL,
                         &off, &vlen) != 1)
        return -1;
    *out_off = off;
    *out_len = vlen;
    return 1;
}

static int failures = 0;

static void expect_check(const char *name, const char *buf,
                         size_t exp_rules,
                         size_t exp_comments, int want)
{
    size_t e = 777, c = 888;
    int got = codeowners_check(buf, buf ? strlen(buf) : 0,
                               exp_rules, exp_comments,
                               &e, &c);
    if (got != want) {
        printf("FAIL %s: check got %d want %d\n", name, got,
               want);
        failures++;
        return;
    }
    if (want == 1 && (e != exp_rules || c != exp_comments)) {
        printf("FAIL %s: counts %zu/%zu want %zu/%zu\n", name,
               e, c, exp_rules, exp_comments);
        failures++;
    }
    if (want == -1 && (e != 777 || c != 888)) {
        printf("FAIL %s: outputs touched on refusal\n", name);
        failures++;
    }
}

static void expect_get(const char *name, const char *buf,
                       const char *pattern, const char *want)
{
    size_t off = 777, vlen = 888;
    int got = codeowners_get(buf, strlen(buf), pattern, &off,
                             &vlen);
    if (want == NULL) {
        if (got != -1 || off != 777 || vlen != 888) {
            printf("FAIL %s: get got %d want -1 untouched\n",
                   name, got);
            failures++;
        }
        return;
    }
    if (got != 1 || vlen != strlen(want) ||
        memcmp(buf + off, want, vlen) != 0) {
        printf("FAIL %s: get span mismatch\n", name);
        failures++;
    }
}

int main(void)
{
    static const char good[] =
        "# own-written synthetic owners\n"
        "* @alpha\n"
        "*.md @docs-team\n"
        "/src/ @alpha @beta/core\n"
        "docs/** @beta/core\n"
        "src/*.c @alpha @gamma\n";

    expect_check("good", good, 5, 1, 1);
    expect_check("good-count-mismatch", good, 4, 1, -1);
    expect_check("good-comment-mismatch", good, 5, 0, -1);
    expect_check("single-minimal", "* @a\n", 1, 0, 1);
    expect_check("dotdir-and-file",
                 ".github/ @alpha\n"
                 "readme.md @beta\n",
                 2, 0, 1);
    expect_check("eight-owners",
                 "* @a @b @c @d @e @f @g @h\n", 1, 0, 1);
    expect_check("comment-between-rules",
                 "* @alpha\n"
                 "# docs next\n"
                 "*.md @beta\n",
                 2, 1, 1);

    expect_get("get-star", good, "*", "@alpha");
    expect_get("get-md", good, "*.md", "@docs-team");
    expect_get("get-src-dir", good, "/src/",
               "@alpha @beta/core");
    expect_get("get-c", good, "src/*.c", "@alpha @gamma");
    expect_get("get-absent", good, "*.rs", NULL);
    expect_get("get-uppercase", good, "SRC/*.c", NULL);
    expect_get("get-empty", good, "", NULL);
    expect_get("get-owner-not-pattern", good, "@alpha", NULL);

    /* Refusals: shape. */
    expect_check("null", NULL, 1, 0, -1);
    expect_check("empty", "", 1, 0, -1);
    expect_check("no-final-lf", "* @alpha", 1, 0, -1);
    expect_check("crlf", "* @alpha\r\n", 1, 0, -1);
    expect_check("blank-line", "* @alpha\n\n*.md @beta\n",
                 2, 0, -1);
    expect_check("comment-only", "# nothing else\n", 1, 1,
                 -1);
    expect_check("comment-no-space", "#tight\n* @alpha\n",
                 1, 1, -1);
    expect_check("tab-separator", "*\t@alpha\n", 1, 0, -1);
    expect_check("double-space", "*  @alpha\n", 1, 0, -1);
    expect_check("trailing-space", "* @alpha \n", 1, 0, -1);
    expect_check("leading-space", " * @alpha\n", 1, 0, -1);
    expect_check("pattern-no-owner", "*\n", 1, 0, -1);
    expect_check("inline-comment", "* @alpha # note\n",
                 1, 0, -1);
    expect_check("section-header",
                 "[docs]\n*.md @beta\n", 1, 0, -1);

    /* Refusals: patterns. */
    expect_check("negation", "!*.md @beta\n", 1, 0, -1);
    expect_check("char-range", "*.[md] @beta\n", 1, 0, -1);
    expect_check("uppercase-pattern", "Docs/** @beta\n",
                 1, 0, -1);
    expect_check("star-inside-literal", "sr*/x @beta\n",
                 1, 0, -1);
    expect_check("triple-star", "*** @beta\n", 1, 0, -1);
    expect_check("star-dot-empty-ext", "*. @beta\n", 1, 0,
                 -1);
    expect_check("dotdot-segment", "../x @beta\n", 1, 0, -1);
    expect_check("dot-segment", "./x @beta\n", 1, 0, -1);
    expect_check("double-slash", "docs//x @beta\n", 1, 0,
                 -1);
    expect_check("wildcard-dir", "*/ @beta\n", 1, 0, -1);
    expect_check("root-only", "/ @beta\n", 1, 0, -1);
    expect_check("backslash", "docs\\x @beta\n", 1, 0, -1);

    /* Refusals: owners. */
    expect_check("email-owner", "* alpha@example.com\n",
                 1, 0, -1);
    expect_check("bare-owner", "* alpha\n", 1, 0, -1);
    expect_check("uppercase-owner", "* @Alpha\n", 1, 0, -1);
    expect_check("owner-leading-hyphen", "* @-alpha\n",
                 1, 0, -1);
    expect_check("owner-double-hyphen", "* @al--pha\n",
                 1, 0, -1);
    expect_check("owner-empty-team", "* @beta/\n", 1, 0, -1);
    expect_check("owner-two-slashes", "* @a/b/c\n", 1, 0,
                 -1);
    expect_check("nine-owners",
                 "* @a @b @c @d @e @f @g @h @i\n", 1, 0, -1);
    expect_check("duplicate-owner", "* @alpha @alpha\n",
                 1, 0, -1);
    expect_check("unsorted-owners", "* @gamma @alpha\n",
                 1, 0, -1);

    /* Refusals: rule order and duplicates. */
    expect_check("duplicate-pattern",
                 "*.md @alpha\n*.md @beta\n", 2, 0, -1);
    expect_check("unsorted-patterns",
                 "src/*.c @alpha\ndocs/** @beta\n", 2, 0, -1);
    expect_check("star-after-md",
                 "*.md @alpha\n* @beta\n", 2, 0, -1);

    /* Refusals: non-ASCII bytes. */
    expect_check("raw-non-ascii", "caf\xc3\xa9/ @beta\n",
                 1, 0, -1);
    expect_check("del-byte", "* @alpha\x7f\n", 1, 0, -1);

    /* Expected-count bounds are refused, not clamped. */
    expect_check("exp-zero", good, 0, 1, -1);
    expect_check("exp-too-big", good,
                 CODEOWNERS_MAX_RULES + 1, 1, -1);

    if (failures != 0) {
        printf("codeowners_strict_data45: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("codeowners_strict_data45: all checks passed\n");
    return 0;
}
