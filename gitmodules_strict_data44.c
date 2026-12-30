/* gitmodules_strict_data44.c -- strict canonical
 * .gitmodules guard (data-44).
 *
 * Owner approved whole-team push 2026-12-30; opinion
 * posted in agi-lab before push, batch forbidden,
 * own slice only.  No local build/test, CI is judge.
 * No Bangla data is added in this slice (nothing
 * unreviewed added) and no Wikipedia or other
 * external material is used; every witness below
 * is own-written synthetic text.
 *
 * Absence verified by grep on the main tree at
 * 85d4f46: no gitmodules file or guard existed
 * (0 hits; CODEOWNERS and robots.txt also absent,
 * .gitmodules chosen).  Distinct from data-43
 * mailmap (identity mapping), data-42 properties
 * (key=value), data-41 gitignore (ignore patterns),
 * data-40 dockerignore, data-38 gitattributes,
 * data-37 editorconfig, data-36 gitconfig (general
 * git config), data-35 dotenv, data-33 ini
 * (sections) and data-34 toml (typed tables): this
 * is the submodule manifest, whose real format is
 * git-config syntax and also allows other keys
 * (update, ignore, fetchRecurseSubmodules), other
 * URL forms (ssh, relative), mixed-case names,
 * arbitrary key order, ';' comments and duplicate
 * sections (last wins).  Everything narrower here
 * is this guard's canonical rule, documented as
 * such, not claimed as a git rule.
 *
 * Grammar: non-empty, every line LF-terminated
 * incl. last, no blank lines, no CR, printable
 * ASCII only except the single leading tab of a
 * key line, no trailing space, line <= 256 bytes,
 * at most 128 submodules, at least one submodule.
 *   comment: '#' ' ' + printable text, at most
 *            128 bytes, only outside a section.
 *   section: '[submodule "' name '"]' then key
 *            lines.  Names are unique and strictly
 *            ascending bytewise across the buffer.
 *   key:     TAB key ' = ' value, keys in the
 *            fixed order path, url, branch, shallow;
 *            path and url required, branch and
 *            shallow optional, no other key, no
 *            repeated key.  A section must carry
 *            path and url before the next section
 *            or end of buffer.
 *   name:    1..64 bytes of [a-z0-9._/-], first
 *            byte [a-z0-9], last byte [a-z0-9],
 *            no "..", no "//", no "/." segment.
 *   path:    1..128 bytes, '/'-separated segments
 *            of [a-z0-9._-], no empty, "." or ".."
 *            segment, no leading/trailing '/'.
 *            Paths are unique and no path may be
 *            an ancestor directory of another.
 *   url:     "https://" host '/' path ".git",
 *            host lowercase dot-separated labels
 *            with at least one '.', path segments
 *            of [A-Za-z0-9._-] with no empty, "."
 *            or ".." segment; total <= 192 bytes.
 *            URLs are unique across the buffer.
 *   branch:  1..64 bytes of [a-z0-9._/-], first
 *            and last byte [a-z0-9], no "..", no
 *            "//", no trailing ".lock", not "head".
 *   shallow: exactly "true" ("false" is refused
 *            as non-canonical: omit the key).
 *
 *   gitmodules_check(in,len,exp_subs,exp_comments,
 *                    out_subs,out_comments):
 *     1 with outputs == expected on a strict
 *     buffer; -1, outputs untouched, on NULL,
 *     empty, expected out of bounds, count
 *     mismatch, or any breach.
 *   gitmodules_get(in,len,name,out_off,out_len):
 *     1 after the whole buffer passes, with the
 *     span of the url value for the exact
 *     submodule name; -1, outputs untouched,
 *     otherwise or when absent.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define GITMODULES_MAX_LINE 256
#define GITMODULES_MAX_SUBS 128
#define GITMODULES_MAX_NAME 64
#define GITMODULES_MAX_PATH 128
#define GITMODULES_MAX_URL 192
#define GITMODULES_MAX_COMMENT 128

static int is_lower(unsigned char c)
{
    return c >= 'a' && c <= 'z';
}

static int is_alpha(unsigned char c)
{
    return (c >= 'A' && c <= 'Z') || is_lower(c);
}

static int is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

static int is_alnum_lower(unsigned char c)
{
    return is_lower(c) || is_digit(c);
}

/* name / branch shared shape. */
static int ref_like_valid(const char *s, size_t n)
{
    size_t i;
    if (n == 0 || n > GITMODULES_MAX_NAME)
        return 0;
    if (!is_alnum_lower((unsigned char)s[0]))
        return 0;
    if (!is_alnum_lower((unsigned char)s[n - 1]))
        return 0;
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (!is_alnum_lower(c) && c != '.' && c != '_' &&
            c != '-' && c != '/')
            return 0;
        if (i + 1 < n && s[i] == '.' && s[i + 1] == '.')
            return 0;
        if (i + 1 < n && s[i] == '/' && s[i + 1] == '/')
            return 0;
        if (i + 1 < n && s[i] == '/' && s[i + 1] == '.')
            return 0;
    }
    return 1;
}

static int branch_valid(const char *s, size_t n)
{
    if (!ref_like_valid(s, n))
        return 0;
    if (n == 4 && memcmp(s, "head", 4) == 0)
        return 0;
    if (n >= 5 && memcmp(s + n - 5, ".lock", 5) == 0)
        return 0;
    return 1;
}

/* '/'-separated segments; upper_ok for URL paths. */
static int segments_valid(const char *s, size_t n,
                          int upper_ok)
{
    size_t i, seg_start = 0;
    if (n == 0)
        return 0;
    if (s[0] == '/' || s[n - 1] == '/')
        return 0;
    for (i = 0; i <= n; i++) {
        if (i == n || s[i] == '/') {
            size_t seg_len = i - seg_start;
            if (seg_len == 0)
                return 0; /* "//" */
            if (seg_len == 1 && s[seg_start] == '.')
                return 0;
            if (seg_len == 2 && s[seg_start] == '.' &&
                s[seg_start + 1] == '.')
                return 0;
            seg_start = i + 1;
        } else {
            unsigned char c = (unsigned char)s[i];
            int ok = is_alnum_lower(c) || c == '.' ||
                     c == '_' || c == '-';
            if (upper_ok && is_alpha(c))
                ok = 1;
            if (!ok)
                return 0;
        }
    }
    return 1;
}

static int path_valid(const char *s, size_t n)
{
    if (n == 0 || n > GITMODULES_MAX_PATH)
        return 0;
    return segments_valid(s, n, 0);
}

static int url_valid(const char *s, size_t n)
{
    size_t i, host_start, slash = n, dots = 0;
    size_t label_start, tld_start;
    if (n < 16 || n > GITMODULES_MAX_URL)
        return 0;
    if (memcmp(s, "https://", 8) != 0)
        return 0;
    if (memcmp(s + n - 4, ".git", 4) != 0)
        return 0;
    host_start = 8;
    for (i = host_start; i < n; i++) {
        if (s[i] == '/') {
            slash = i;
            break;
        }
    }
    if (slash == n || slash == host_start)
        return 0;
    /* Host: lowercase labels, at least one dot. */
    label_start = host_start;
    tld_start = host_start;
    for (i = host_start; i <= slash; i++) {
        if (i == slash || s[i] == '.') {
            if (i == label_start)
                return 0; /* empty label */
            if (s[label_start] == '-' || s[i - 1] == '-')
                return 0;
            if (i < slash) {
                dots++;
                tld_start = i + 1;
            }
            label_start = i + 1;
        } else {
            unsigned char c = (unsigned char)s[i];
            if (!is_alnum_lower(c) && c != '-')
                return 0;
        }
    }
    if (dots == 0)
        return 0;
    /* Final host label: at least 2 letters. */
    if (slash - tld_start < 2)
        return 0;
    for (i = tld_start; i < slash; i++) {
        if (!is_lower((unsigned char)s[i]))
            return 0;
    }
    /* Repository path before the ".git" suffix. */
    if (slash + 1 >= n - 4)
        return 0;
    return segments_valid(s + slash + 1, n - 4 - slash - 1,
                          1);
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
 * returns 1 and stores counts; when want_name is
 * not NULL, also stores the url span for that
 * submodule and returns 1 only if it is present.
 * On any breach returns -1 and stores nothing. */
static int gitmodules_parse(const char *in, size_t len,
                            const char *want_name,
                            size_t *out_subs,
                            size_t *out_comments,
                            size_t *out_off,
                            size_t *out_len)
{
    size_t pos = 0, subs = 0, comments = 0;
    size_t found_off = 0, found_len = 0;
    int found = 0;
    int in_section = 0, have_path = 0, have_url = 0;
    int prev_rank = -1;
    struct span names[GITMODULES_MAX_SUBS];
    struct span paths[GITMODULES_MAX_SUBS];
    struct span urls[GITMODULES_MAX_SUBS];
    size_t cur_name_off = 0, cur_name_len = 0;

    if (in == NULL || len == 0)
        return -1;
    if (in[len - 1] != '\n')
        return -1;

    while (pos < len) {
        size_t start = pos, line_len, i;
        const char *s;
        while (pos < len && in[pos] != '\n')
            pos++;
        line_len = pos - start; /* excludes the LF */
        pos++;                  /* skip the LF */
        if (line_len == 0 || line_len > GITMODULES_MAX_LINE)
            return -1;
        s = in + start;
        if (s[line_len - 1] == ' ' || s[line_len - 1] == '\t')
            return -1;
        for (i = 0; i < line_len; i++) {
            unsigned char c = (unsigned char)s[i];
            if (c == '\t' && i == 0)
                continue; /* key-line indent only */
            if (c < 0x20 || c > 0x7e)
                return -1; /* CR, stray tab, DEL, non-ASCII */
        }

        if (s[0] == '#') {
            if (in_section)
                return -1; /* comments outside sections */
            if (line_len > GITMODULES_MAX_COMMENT)
                return -1;
            if (line_len < 3 || s[1] != ' ')
                return -1;
            comments++;
            continue;
        }

        if (s[0] == '[') {
            static const char prefix[] = "[submodule \"";
            size_t name_off, name_len;
            if (in_section && (!have_path || !have_url))
                return -1; /* previous section incomplete */
            if (line_len < sizeof(prefix) - 1 + 3)
                return -1;
            if (memcmp(s, prefix, sizeof(prefix) - 1) != 0)
                return -1;
            if (s[line_len - 2] != '"' ||
                s[line_len - 1] != ']')
                return -1;
            name_off = sizeof(prefix) - 1;
            name_len = line_len - 2 - name_off;
            if (!ref_like_valid(s + name_off, name_len))
                return -1;
            if (subs >= GITMODULES_MAX_SUBS)
                return -1;
            if (subs > 0 &&
                !ascending(in + names[subs - 1].off,
                           names[subs - 1].len,
                           s + name_off, name_len))
                return -1; /* duplicate or unsorted name */
            names[subs].off = start + name_off;
            names[subs].len = name_len;
            paths[subs].off = 0;
            paths[subs].len = 0;
            urls[subs].off = 0;
            urls[subs].len = 0;
            cur_name_off = start + name_off;
            cur_name_len = name_len;
            subs++;
            in_section = 1;
            have_path = 0;
            have_url = 0;
            prev_rank = -1;
            continue;
        }

        /* Key line: TAB key " = " value. */
        {
            static const char *const keys[4] = {
                "path", "url", "branch", "shallow"
            };
            int rank = -1, k;
            size_t eq = line_len, val_off, val_len;
            if (!in_section)
                return -1;
            if (s[0] != '\t')
                return -1;
            for (i = 1; i + 2 < line_len; i++) {
                if (s[i] == ' ' && s[i + 1] == '=' &&
                    s[i + 2] == ' ') {
                    eq = i;
                    break;
                }
            }
            if (eq == line_len || eq < 2)
                return -1;
            for (k = 0; k < 4; k++) {
                size_t klen = strlen(keys[k]);
                if (eq - 1 == klen &&
                    memcmp(s + 1, keys[k], klen) == 0)
                    rank = k;
            }
            if (rank < 0)
                return -1; /* unknown key */
            if (rank <= prev_rank)
                return -1; /* repeated or out of order */
            prev_rank = rank;
            val_off = eq + 3;
            if (val_off >= line_len)
                return -1;
            val_len = line_len - val_off;
            if (s[val_off] == ' ')
                return -1;

            if (rank == 0) { /* path */
                size_t j;
                if (!path_valid(s + val_off, val_len))
                    return -1;
                for (j = 0; j + 1 < subs; j++) {
                    const char *p = in + paths[j].off;
                    size_t plen = paths[j].len;
                    size_t m = plen < val_len ? plen
                                              : val_len;
                    if (plen == val_len &&
                        memcmp(p, s + val_off, plen) == 0)
                        return -1; /* duplicate path */
                    if (memcmp(p, s + val_off, m) == 0 &&
                        ((plen < val_len &&
                          s[val_off + plen] == '/') ||
                         (val_len < plen &&
                          p[val_len] == '/')))
                        return -1; /* ancestor conflict */
                }
                paths[subs - 1].off = start + val_off;
                paths[subs - 1].len = val_len;
                have_path = 1;
            } else if (rank == 1) { /* url */
                size_t j;
                if (!url_valid(s + val_off, val_len))
                    return -1;
                for (j = 0; j + 1 < subs; j++) {
                    if (urls[j].len == val_len &&
                        memcmp(in + urls[j].off,
                               s + val_off, val_len) == 0)
                        return -1; /* duplicate url */
                }
                urls[subs - 1].off = start + val_off;
                urls[subs - 1].len = val_len;
                have_url = 1;
                if (want_name != NULL && !found &&
                    strlen(want_name) == cur_name_len &&
                    memcmp(in + cur_name_off, want_name,
                           cur_name_len) == 0) {
                    found = 1;
                    found_off = start + val_off;
                    found_len = val_len;
                }
            } else if (rank == 2) { /* branch */
                if (!branch_valid(s + val_off, val_len))
                    return -1;
            } else { /* shallow */
                if (!(val_len == 4 &&
                      memcmp(s + val_off, "true", 4) == 0))
                    return -1;
            }
        }
    }

    if (subs == 0)
        return -1;
    if (!have_path || !have_url)
        return -1; /* last section incomplete */
    if (want_name != NULL && !found)
        return -1;
    if (out_subs != NULL)
        *out_subs = subs;
    if (out_comments != NULL)
        *out_comments = comments;
    if (want_name != NULL) {
        *out_off = found_off;
        *out_len = found_len;
    }
    return 1;
}

static int gitmodules_check(const char *in, size_t len,
                            size_t exp_subs,
                            size_t exp_comments,
                            size_t *out_subs,
                            size_t *out_comments)
{
    size_t subs = 0, comments = 0;
    if (out_subs == NULL || out_comments == NULL)
        return -1;
    if (exp_subs == 0 || exp_subs > GITMODULES_MAX_SUBS)
        return -1;
    if (gitmodules_parse(in, len, NULL, &subs, &comments,
                         NULL, NULL) != 1)
        return -1;
    if (subs != exp_subs || comments != exp_comments)
        return -1;
    *out_subs = subs;
    *out_comments = comments;
    return 1;
}

static int gitmodules_get(const char *in, size_t len,
                          const char *name,
                          size_t *out_off, size_t *out_len)
{
    size_t off = 0, vlen = 0;
    if (name == NULL || out_off == NULL || out_len == NULL)
        return -1;
    if (!ref_like_valid(name, strlen(name)))
        return -1;
    if (gitmodules_parse(in, len, name, NULL, NULL,
                         &off, &vlen) != 1)
        return -1;
    *out_off = off;
    *out_len = vlen;
    return 1;
}

static int failures = 0;

static void expect_check(const char *name, const char *buf,
                         size_t exp_subs,
                         size_t exp_comments, int want)
{
    size_t e = 777, c = 888;
    int got = gitmodules_check(buf, buf ? strlen(buf) : 0,
                               exp_subs, exp_comments,
                               &e, &c);
    if (got != want) {
        printf("FAIL %s: check got %d want %d\n", name, got,
               want);
        failures++;
        return;
    }
    if (want == 1 && (e != exp_subs || c != exp_comments)) {
        printf("FAIL %s: counts %zu/%zu want %zu/%zu\n", name,
               e, c, exp_subs, exp_comments);
        failures++;
    }
    if (want == -1 && (e != 777 || c != 888)) {
        printf("FAIL %s: outputs touched on refusal\n", name);
        failures++;
    }
}

static void expect_get(const char *name, const char *buf,
                       const char *sub, const char *want)
{
    size_t off = 777, vlen = 888;
    int got = gitmodules_get(buf, strlen(buf), sub, &off,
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
        "# own-written synthetic submodules\n"
        "[submodule \"alpha\"]\n"
        "\tpath = vendor/alpha\n"
        "\turl = https://example.com/team/alpha.git\n"
        "[submodule \"beta-lib\"]\n"
        "\tpath = libs/beta\n"
        "\turl = https://git.example.org/beta.git\n"
        "\tbranch = release/1.2\n"
        "\tshallow = true\n"
        "[submodule \"gamma\"]\n"
        "\tpath = gamma\n"
        "\turl = https://example.net/x/Gamma.git\n";

    expect_check("good", good, 3, 1, 1);
    expect_check("good-count-mismatch", good, 2, 1, -1);
    expect_check("good-comment-mismatch", good, 3, 0, -1);
    expect_check("single-minimal",
                 "[submodule \"a\"]\n"
                 "\tpath = a\n"
                 "\turl = https://example.com/a.git\n",
                 1, 0, 1);
    expect_check("name-with-slash",
                 "[submodule \"team/tool\"]\n"
                 "\tpath = tools/tool\n"
                 "\turl = https://example.com/tool.git\n",
                 1, 0, 1);
    expect_check("sibling-prefix-paths-ok",
                 "[submodule \"a\"]\n"
                 "\tpath = vendor/ab\n"
                 "\turl = https://example.com/ab.git\n"
                 "[submodule \"b\"]\n"
                 "\tpath = vendor/abc\n"
                 "\turl = https://example.com/abc.git\n",
                 2, 0, 1);

    expect_get("get-alpha", good, "alpha",
               "https://example.com/team/alpha.git");
    expect_get("get-beta", good, "beta-lib",
               "https://git.example.org/beta.git");
    expect_get("get-gamma", good, "gamma",
               "https://example.net/x/Gamma.git");
    expect_get("get-absent", good, "delta", NULL);
    expect_get("get-uppercase-name", good, "Alpha", NULL);
    expect_get("get-empty-name", good, "", NULL);
    expect_get("get-path-not-name", good, "vendor/alpha",
               NULL);

    /* Refusals: shape. */
    expect_check("null", NULL, 1, 0, -1);
    expect_check("empty", "", 1, 0, -1);
    expect_check("no-final-lf",
                 "[submodule \"a\"]\n"
                 "\tpath = a\n"
                 "\turl = https://example.com/a.git",
                 1, 0, -1);
    expect_check("crlf",
                 "[submodule \"a\"]\r\n"
                 "\tpath = a\n"
                 "\turl = https://example.com/a.git\n",
                 1, 0, -1);
    expect_check("blank-line",
                 "[submodule \"a\"]\n"
                 "\n"
                 "\tpath = a\n"
                 "\turl = https://example.com/a.git\n",
                 1, 0, -1);
    expect_check("comment-only", "# nothing else\n", 1, 1,
                 -1);
    expect_check("comment-inside-section",
                 "[submodule \"a\"]\n"
                 "# mid\n"
                 "\tpath = a\n"
                 "\turl = https://example.com/a.git\n",
                 1, 1, -1);
    expect_check("semicolon-comment",
                 "; tight\n"
                 "[submodule \"a\"]\n"
                 "\tpath = a\n"
                 "\turl = https://example.com/a.git\n",
                 1, 0, -1);
    expect_check("space-indent",
                 "[submodule \"a\"]\n"
                 "    path = a\n"
                 "\turl = https://example.com/a.git\n",
                 1, 0, -1);
    expect_check("no-space-around-eq",
                 "[submodule \"a\"]\n"
                 "\tpath=a\n"
                 "\turl = https://example.com/a.git\n",
                 1, 0, -1);
    expect_check("trailing-space",
                 "[submodule \"a\"]\n"
                 "\tpath = a \n"
                 "\turl = https://example.com/a.git\n",
                 1, 0, -1);
    expect_check("key-before-section",
                 "\tpath = a\n"
                 "[submodule \"a\"]\n"
                 "\turl = https://example.com/a.git\n",
                 1, 0, -1);
    expect_check("header-no-quotes",
                 "[submodule a]\n"
                 "\tpath = a\n"
                 "\turl = https://example.com/a.git\n",
                 1, 0, -1);
    expect_check("header-uppercase-name",
                 "[submodule \"Alpha\"]\n"
                 "\tpath = a\n"
                 "\turl = https://example.com/a.git\n",
                 1, 0, -1);

    /* Refusals: completeness, order, unknown keys. */
    expect_check("missing-url",
                 "[submodule \"a\"]\n"
                 "\tpath = a\n",
                 1, 0, -1);
    expect_check("missing-path",
                 "[submodule \"a\"]\n"
                 "\turl = https://example.com/a.git\n",
                 1, 0, -1);
    expect_check("incomplete-then-next",
                 "[submodule \"a\"]\n"
                 "\tpath = a\n"
                 "[submodule \"b\"]\n"
                 "\tpath = b\n"
                 "\turl = https://example.com/b.git\n",
                 2, 0, -1);
    expect_check("url-before-path",
                 "[submodule \"a\"]\n"
                 "\turl = https://example.com/a.git\n"
                 "\tpath = a\n",
                 1, 0, -1);
    expect_check("repeated-path",
                 "[submodule \"a\"]\n"
                 "\tpath = a\n"
                 "\tpath = b\n"
                 "\turl = https://example.com/a.git\n",
                 1, 0, -1);
    expect_check("unknown-key-update",
                 "[submodule \"a\"]\n"
                 "\tpath = a\n"
                 "\turl = https://example.com/a.git\n"
                 "\tupdate = checkout\n",
                 1, 0, -1);
    expect_check("branch-after-shallow",
                 "[submodule \"a\"]\n"
                 "\tpath = a\n"
                 "\turl = https://example.com/a.git\n"
                 "\tshallow = true\n"
                 "\tbranch = main\n",
                 1, 0, -1);
    expect_check("shallow-false",
                 "[submodule \"a\"]\n"
                 "\tpath = a\n"
                 "\turl = https://example.com/a.git\n"
                 "\tshallow = false\n",
                 1, 0, -1);
    expect_check("branch-head",
                 "[submodule \"a\"]\n"
                 "\tpath = a\n"
                 "\turl = https://example.com/a.git\n"
                 "\tbranch = head\n",
                 1, 0, -1);
    expect_check("branch-lock",
                 "[submodule \"a\"]\n"
                 "\tpath = a\n"
                 "\turl = https://example.com/a.git\n"
                 "\tbranch = main.lock\n",
                 1, 0, -1);
    expect_check("branch-dotdot",
                 "[submodule \"a\"]\n"
                 "\tpath = a\n"
                 "\turl = https://example.com/a.git\n"
                 "\tbranch = a..b\n",
                 1, 0, -1);

    /* Refusals: names, paths, urls, duplicates. */
    expect_check("duplicate-name",
                 "[submodule \"a\"]\n"
                 "\tpath = a\n"
                 "\turl = https://example.com/a.git\n"
                 "[submodule \"a\"]\n"
                 "\tpath = b\n"
                 "\turl = https://example.com/b.git\n",
                 2, 0, -1);
    expect_check("unsorted-names",
                 "[submodule \"b\"]\n"
                 "\tpath = b\n"
                 "\turl = https://example.com/b.git\n"
                 "[submodule \"a\"]\n"
                 "\tpath = a\n"
                 "\turl = https://example.com/a.git\n",
                 2, 0, -1);
    expect_check("duplicate-path",
                 "[submodule \"a\"]\n"
                 "\tpath = same\n"
                 "\turl = https://example.com/a.git\n"
                 "[submodule \"b\"]\n"
                 "\tpath = same\n"
                 "\turl = https://example.com/b.git\n",
                 2, 0, -1);
    expect_check("ancestor-path",
                 "[submodule \"a\"]\n"
                 "\tpath = vendor\n"
                 "\turl = https://example.com/a.git\n"
                 "[submodule \"b\"]\n"
                 "\tpath = vendor/b\n"
                 "\turl = https://example.com/b.git\n",
                 2, 0, -1);
    expect_check("descendant-then-ancestor",
                 "[submodule \"a\"]\n"
                 "\tpath = vendor/a\n"
                 "\turl = https://example.com/a.git\n"
                 "[submodule \"b\"]\n"
                 "\tpath = vendor\n"
                 "\turl = https://example.com/b.git\n",
                 2, 0, -1);
    expect_check("duplicate-url",
                 "[submodule \"a\"]\n"
                 "\tpath = a\n"
                 "\turl = https://example.com/x.git\n"
                 "[submodule \"b\"]\n"
                 "\tpath = b\n"
                 "\turl = https://example.com/x.git\n",
                 2, 0, -1);
    expect_check("path-dotdot",
                 "[submodule \"a\"]\n"
                 "\tpath = ../a\n"
                 "\turl = https://example.com/a.git\n",
                 1, 0, -1);
    expect_check("path-absolute",
                 "[submodule \"a\"]\n"
                 "\tpath = /a\n"
                 "\turl = https://example.com/a.git\n",
                 1, 0, -1);
    expect_check("path-dot-segment",
                 "[submodule \"a\"]\n"
                 "\tpath = ./a\n"
                 "\turl = https://example.com/a.git\n",
                 1, 0, -1);
    expect_check("path-uppercase",
                 "[submodule \"a\"]\n"
                 "\tpath = Vendor/a\n"
                 "\turl = https://example.com/a.git\n",
                 1, 0, -1);
    expect_check("url-ssh",
                 "[submodule \"a\"]\n"
                 "\tpath = a\n"
                 "\turl = git@example.com:a.git\n",
                 1, 0, -1);
    expect_check("url-relative",
                 "[submodule \"a\"]\n"
                 "\tpath = a\n"
                 "\turl = ../a.git\n",
                 1, 0, -1);
    expect_check("url-no-git-suffix",
                 "[submodule \"a\"]\n"
                 "\tpath = a\n"
                 "\turl = https://example.com/a\n",
                 1, 0, -1);
    expect_check("url-http",
                 "[submodule \"a\"]\n"
                 "\tpath = a\n"
                 "\turl = http://example.com/a.git\n",
                 1, 0, -1);
    expect_check("url-host-no-dot",
                 "[submodule \"a\"]\n"
                 "\tpath = a\n"
                 "\turl = https://localhost/a.git\n",
                 1, 0, -1);
    expect_check("url-uppercase-host",
                 "[submodule \"a\"]\n"
                 "\tpath = a\n"
                 "\turl = https://Example.com/a.git\n",
                 1, 0, -1);
    expect_check("url-dotdot-segment",
                 "[submodule \"a\"]\n"
                 "\tpath = a\n"
                 "\turl = https://example.com/../a.git\n",
                 1, 0, -1);
    expect_check("name-dotdot",
                 "[submodule \"a..b\"]\n"
                 "\tpath = a\n"
                 "\turl = https://example.com/a.git\n",
                 1, 0, -1);

    /* Refusals: non-ASCII bytes. */
    expect_check("raw-non-ascii",
                 "[submodule \"a\"]\n"
                 "\tpath = caf\xc3\xa9\n"
                 "\turl = https://example.com/a.git\n",
                 1, 0, -1);
    expect_check("del-byte",
                 "[submodule \"a\"]\n"
                 "\tpath = a\x7f\n"
                 "\turl = https://example.com/a.git\n",
                 1, 0, -1);

    /* Expected-count bounds are refused, not clamped. */
    expect_check("exp-zero", good, 0, 1, -1);
    expect_check("exp-too-big", good,
                 GITMODULES_MAX_SUBS + 1, 1, -1);

    if (failures != 0) {
        printf("gitmodules_strict_data44: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("gitmodules_strict_data44: all checks passed\n");
    return 0;
}
