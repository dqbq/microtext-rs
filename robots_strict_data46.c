/* robots_strict_data46.c -- strict canonical
 * robots.txt guard (data-46).
 *
 * Owner approved whole-team push 2026-12-30; opinion
 * posted in agi-lab before push, batch forbidden,
 * own slice only.  No local build/test, CI is judge.
 * No Bangla data is added in this slice (nothing
 * unreviewed added) and no Wikipedia or other
 * external material is used; every witness below
 * is own-written synthetic text.
 *
 * Absence verified by code search on the main tree
 * at 8e127f0: no robots file or guard existed
 * (0 hits; FUNDING and dependabot also 0, robots
 * chosen -- data-44 and data-45 had both already
 * noted robots absent).  Distinct from data-45
 * codeowners (review ownership), data-44 gitmodules
 * (submodule manifest), data-43 mailmap, data-41
 * gitignore and data-38 gitattributes: this is the
 * crawler-access manifest telling automated agents
 * which paths they may fetch.  Real robots.txt also
 * allows mixed-case agents and paths, '*' wildcards
 * and '?' queries inside paths, blank lines between
 * groups, comments anywhere, repeated User-agent
 * lines sharing one group, arbitrary directive order
 * and other directives (Host, Request-rate, ...).
 * Everything narrower here is this guard's canonical
 * rule, documented as such, not claimed as a crawler
 * rule.  Only the '$' end anchor is kept.
 *
 * Grammar: non-empty, every line LF-terminated
 * incl. last, no blank lines, no CR, printable
 * ASCII only, no tab, no trailing space, line
 * <= 256 bytes, at least one group, at most 32.
 *   comment: '#' ' ' + printable text, <= 128
 *            bytes, only before the first group.
 *   group:   'User-agent: ' agent, then 1..64
 *            rule lines, then optional crawl-delay.
 *            Agents are unique and strictly
 *            ascending bytewise ('*' sorts first).
 *   agent:   '*' or [a-z][a-z0-9-]{0,31}, last
 *            byte not '-', no '--'.
 *   rule:    'Allow: ' path lines first (paths
 *            unique, strictly ascending), then
 *            'Disallow: ' path lines (same).  No
 *            path may be both allowed and
 *            disallowed in one group.
 *   path:    1..128 bytes, starts '/', '/' alone
 *            allowed, else '/'-separated segments
 *            of [a-z0-9._~-], no empty, '.' or '..'
 *            segment, optional trailing '/', and
 *            optional final '$' anchor (not after
 *            '/' and not on '/' alone).  No '*',
 *            no '?', no uppercase.
 *   delay:   'Crawl-delay: ' + canonical decimal
 *            1..3600, no leading zero, at most one
 *            per group, after all rule lines.
 *   sitemap: after all groups, 0..8 lines
 *            'Sitemap: ' url, urls unique and
 *            strictly ascending.  Url is
 *            'https://' host '/' path '.xml', host
 *            lowercase dot-separated labels with at
 *            least one '.', final label >= 2
 *            letters, path segments [a-z0-9._~-]
 *            with no empty, '.' or '..' segment;
 *            total <= 192 bytes.
 *
 *   robots_check(in,len,exp_groups,exp_comments,
 *                out_groups,out_comments):
 *     1 with outputs == expected on a strict
 *     buffer; -1, outputs untouched, on NULL,
 *     empty, expected out of bounds, count
 *     mismatch, or any breach.
 *   robots_get(in,len,agent,out_off,out_len):
 *     1 after the whole buffer passes, with the
 *     span of the group body (rule lines and any
 *     crawl-delay, LF-joined, no trailing LF) for
 *     the exact agent; -1, outputs untouched,
 *     otherwise or when absent.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define ROBOTS_MAX_LINE 256
#define ROBOTS_MAX_GROUPS 32
#define ROBOTS_MAX_RULES 64
#define ROBOTS_MAX_PATH 128
#define ROBOTS_MAX_URL 192
#define ROBOTS_MAX_COMMENT 128
#define ROBOTS_MAX_SITEMAPS 8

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

static int agent_valid(const char *s, size_t n)
{
    size_t i;
    if (n == 1 && s[0] == '*')
        return 1;
    if (n == 0 || n > 32)
        return 0;
    if (!is_lower((unsigned char)s[0]))
        return 0;
    if (s[n - 1] == '-')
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

static int path_valid(const char *s, size_t n)
{
    size_t i, hi = n, seg_start;
    if (n == 0 || n > ROBOTS_MAX_PATH)
        return 0;
    if (s[0] != '/')
        return 0;
    if (n == 1)
        return 1; /* "/" alone */
    if (s[hi - 1] == '$') {
        hi--;
        if (hi <= 1 || s[hi - 1] == '/')
            return 0; /* "/$" or "/dir/$" */
    }
    if (hi > 1 && s[hi - 1] == '/')
        hi--; /* directory trailing slash */
    if (hi <= 1)
        return 0;
    seg_start = 1;
    for (i = 1; i <= hi; i++) {
        if (i == hi || s[i] == '/') {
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
            if (!is_alnum_lower(c) && c != '.' &&
                c != '_' && c != '-' && c != '~')
                return 0; /* '*', '?', uppercase, ... */
        }
    }
    return 1;
}

static int sitemap_valid(const char *s, size_t n)
{
    size_t i, slash = n, dots = 0;
    size_t label_start, tld_start, seg_start;
    if (n < 18 || n > ROBOTS_MAX_URL)
        return 0;
    if (memcmp(s, "https://", 8) != 0)
        return 0;
    if (memcmp(s + n - 4, ".xml", 4) != 0)
        return 0;
    for (i = 8; i < n; i++) {
        if (s[i] == '/') {
            slash = i;
            break;
        }
    }
    if (slash == n || slash == 8)
        return 0;
    label_start = 8;
    tld_start = 8;
    for (i = 8; i <= slash; i++) {
        if (i == slash || s[i] == '.') {
            if (i == label_start)
                return 0;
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
    if (slash - tld_start < 2)
        return 0;
    for (i = tld_start; i < slash; i++) {
        if (!is_lower((unsigned char)s[i]))
            return 0;
    }
    if (slash + 1 >= n - 4)
        return 0; /* empty file stem */
    seg_start = slash + 1;
    for (i = slash + 1; i <= n - 4; i++) {
        if (i == n - 4 || s[i] == '/') {
            size_t seg_len = i - seg_start;
            if (seg_len == 0)
                return 0;
            if (seg_len == 1 && s[seg_start] == '.')
                return 0;
            if (seg_len == 2 && s[seg_start] == '.' &&
                s[seg_start + 1] == '.')
                return 0;
            seg_start = i + 1;
        } else {
            unsigned char c = (unsigned char)s[i];
            if (!is_alnum_lower(c) && c != '.' &&
                c != '_' && c != '-' && c != '~')
                return 0;
        }
    }
    return 1;
}

static int delay_valid(const char *s, size_t n)
{
    size_t i;
    long v = 0;
    if (n == 0 || n > 4)
        return 0;
    if (n > 1 && s[0] == '0')
        return 0; /* leading zero */
    for (i = 0; i < n; i++) {
        if (!is_digit((unsigned char)s[i]))
            return 0;
        v = v * 10 + (s[i] - '0');
    }
    return v >= 1 && v <= 3600;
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
 * returns 1 and stores counts; when want_agent is
 * not NULL, also stores the group-body span for
 * that agent and returns 1 only if it is present.
 * On any breach returns -1 and stores nothing. */
static int robots_parse(const char *in, size_t len,
                        const char *want_agent,
                        size_t *out_groups,
                        size_t *out_comments,
                        size_t *out_off,
                        size_t *out_len)
{
    size_t pos = 0, groups = 0, comments = 0;
    size_t sitemaps = 0;
    size_t found_off = 0, found_len = 0;
    int found = 0;
    int in_group = 0, in_sitemap = 0;
    int seen_disallow = 0, seen_delay = 0;
    size_t rules_in_group = 0;
    struct span agents[ROBOTS_MAX_GROUPS];
    struct span paths[ROBOTS_MAX_RULES];
    size_t path_is_allow[ROBOTS_MAX_RULES];
    struct span maps[ROBOTS_MAX_SITEMAPS];
    size_t cur_body_start = 0;
    int cur_wanted = 0;

    if (in == NULL || len == 0)
        return -1;
    if (in[len - 1] != '\n')
        return -1;

    while (pos < len) {
        size_t start = pos, line_len, i;
        const char *s;
        while (pos < len && in[pos] != '\n')
            pos++;
        line_len = pos - start;
        pos++; /* skip the LF */
        if (line_len == 0 || line_len > ROBOTS_MAX_LINE)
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
            if (groups > 0 || in_sitemap)
                return -1; /* comments before groups only */
            if (line_len > ROBOTS_MAX_COMMENT)
                return -1;
            if (line_len < 3 || s[1] != ' ')
                return -1;
            comments++;
            continue;
        }

        if (line_len > 12 &&
            memcmp(s, "User-agent: ", 12) == 0) {
            const char *a = s + 12;
            size_t alen = line_len - 12;
            if (in_sitemap)
                return -1;
            if (in_group && rules_in_group == 0)
                return -1; /* previous group has no rule */
            if (cur_wanted && !found) {
                found = 1;
                found_off = cur_body_start;
                found_len = (start - 1) - cur_body_start;
            }
            if (!agent_valid(a, alen))
                return -1;
            if (groups >= ROBOTS_MAX_GROUPS)
                return -1;
            if (groups > 0 &&
                !ascending(in + agents[groups - 1].off,
                           agents[groups - 1].len, a, alen))
                return -1; /* duplicate/unsorted agent */
            agents[groups].off = start + 12;
            agents[groups].len = alen;
            groups++;
            in_group = 1;
            seen_disallow = 0;
            seen_delay = 0;
            rules_in_group = 0;
            cur_body_start = pos; /* first body line */
            cur_wanted = want_agent != NULL &&
                         strlen(want_agent) == alen &&
                         memcmp(a, want_agent, alen) == 0;
            continue;
        }

        if (line_len > 9 &&
            memcmp(s, "Sitemap: ", 9) == 0) {
            const char *u = s + 9;
            size_t ulen = line_len - 9;
            if (!in_group || rules_in_group == 0)
                return -1; /* sitemap before any group */
            if (cur_wanted && !found) {
                found = 1;
                found_off = cur_body_start;
                found_len = (start - 1) - cur_body_start;
            }
            cur_wanted = 0;
            if (!sitemap_valid(u, ulen))
                return -1;
            if (sitemaps >= ROBOTS_MAX_SITEMAPS)
                return -1;
            if (sitemaps > 0 &&
                !ascending(in + maps[sitemaps - 1].off,
                           maps[sitemaps - 1].len, u, ulen))
                return -1; /* duplicate/unsorted sitemap */
            maps[sitemaps].off = start + 9;
            maps[sitemaps].len = ulen;
            sitemaps++;
            in_sitemap = 1;
            continue;
        }

        if (!in_group || in_sitemap)
            return -1;

        if (line_len > 7 &&
            memcmp(s, "Allow: ", 7) == 0) {
            const char *p = s + 7;
            size_t plen = line_len - 7, j;
            if (seen_disallow || seen_delay)
                return -1; /* Allow before Disallow/delay */
            if (!path_valid(p, plen))
                return -1;
            if (rules_in_group >= ROBOTS_MAX_RULES)
                return -1;
            for (j = 0; j < rules_in_group; j++) {
                if (paths[j].len == plen &&
                    memcmp(in + paths[j].off, p, plen) == 0)
                    return -1; /* duplicate path */
            }
            if (rules_in_group > 0 &&
                !ascending(in + paths[rules_in_group - 1].off,
                           paths[rules_in_group - 1].len,
                           p, plen))
                return -1; /* unsorted Allow paths */
            paths[rules_in_group].off = start + 7;
            paths[rules_in_group].len = plen;
            path_is_allow[rules_in_group] = 1;
            rules_in_group++;
            continue;
        }

        if (line_len > 10 &&
            memcmp(s, "Disallow: ", 10) == 0) {
            const char *p = s + 10;
            size_t plen = line_len - 10, j;
            size_t prev_dis = ROBOTS_MAX_RULES;
            if (seen_delay)
                return -1;
            if (!path_valid(p, plen))
                return -1;
            if (rules_in_group >= ROBOTS_MAX_RULES)
                return -1;
            for (j = 0; j < rules_in_group; j++) {
                if (paths[j].len == plen &&
                    memcmp(in + paths[j].off, p, plen) == 0)
                    return -1; /* dup or allow conflict */
                if (!path_is_allow[j])
                    prev_dis = j;
            }
            if (prev_dis != ROBOTS_MAX_RULES &&
                !ascending(in + paths[prev_dis].off,
                           paths[prev_dis].len, p, plen))
                return -1; /* unsorted Disallow paths */
            paths[rules_in_group].off = start + 10;
            paths[rules_in_group].len = plen;
            path_is_allow[rules_in_group] = 0;
            rules_in_group++;
            seen_disallow = 1;
            continue;
        }

        if (line_len > 13 &&
            memcmp(s, "Crawl-delay: ", 13) == 0) {
            if (seen_delay || rules_in_group == 0)
                return -1;
            if (!delay_valid(s + 13, line_len - 13))
                return -1;
            seen_delay = 1;
            continue;
        }

        return -1; /* unknown directive */
    }

    if (groups == 0 || rules_in_group == 0)
        return -1;
    if (cur_wanted && !found) {
        found = 1;
        found_off = cur_body_start;
        found_len = (len - 1) - cur_body_start;
    }
    if (want_agent != NULL && !found)
        return -1;
    if (out_groups != NULL)
        *out_groups = groups;
    if (out_comments != NULL)
        *out_comments = comments;
    if (want_agent != NULL) {
        *out_off = found_off;
        *out_len = found_len;
    }
    return 1;
}

static int robots_check(const char *in, size_t len,
                        size_t exp_groups,
                        size_t exp_comments,
                        size_t *out_groups,
                        size_t *out_comments)
{
    size_t groups = 0, comments = 0;
    if (out_groups == NULL || out_comments == NULL)
        return -1;
    if (exp_groups == 0 || exp_groups > ROBOTS_MAX_GROUPS)
        return -1;
    if (robots_parse(in, len, NULL, &groups, &comments,
                     NULL, NULL) != 1)
        return -1;
    if (groups != exp_groups || comments != exp_comments)
        return -1;
    *out_groups = groups;
    *out_comments = comments;
    return 1;
}

static int robots_get(const char *in, size_t len,
                      const char *agent,
                      size_t *out_off, size_t *out_len)
{
    size_t off = 0, vlen = 0;
    if (agent == NULL || out_off == NULL || out_len == NULL)
        return -1;
    if (!agent_valid(agent, strlen(agent)))
        return -1;
    if (robots_parse(in, len, agent, NULL, NULL,
                     &off, &vlen) != 1)
        return -1;
    *out_off = off;
    *out_len = vlen;
    return 1;
}

static int failures = 0;

static void expect_check(const char *name, const char *buf,
                         size_t exp_groups,
                         size_t exp_comments, int want)
{
    size_t e = 777, c = 888;
    int got = robots_check(buf, buf ? strlen(buf) : 0,
                           exp_groups, exp_comments,
                           &e, &c);
    if (got != want) {
        printf("FAIL %s: check got %d want %d\n", name, got,
               want);
        failures++;
        return;
    }
    if (want == 1 && (e != exp_groups || c != exp_comments)) {
        printf("FAIL %s: counts %zu/%zu want %zu/%zu\n", name,
               e, c, exp_groups, exp_comments);
        failures++;
    }
    if (want == -1 && (e != 777 || c != 888)) {
        printf("FAIL %s: outputs touched on refusal\n", name);
        failures++;
    }
}

static void expect_get(const char *name, const char *buf,
                       const char *agent, const char *want)
{
    size_t off = 777, vlen = 888;
    int got = robots_get(buf, strlen(buf), agent, &off,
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
        "# own-written synthetic crawler rules\n"
        "User-agent: *\n"
        "Allow: /public/\n"
        "Disallow: /admin/\n"
        "Disallow: /tmp\n"
        "User-agent: alpha-bot\n"
        "Disallow: /\n"
        "User-agent: beta\n"
        "Allow: /docs/page.html$\n"
        "Disallow: /docs/draft/\n"
        "Crawl-delay: 10\n"
        "Sitemap: https://example.com/sitemap.xml\n";

    expect_check("good", good, 3, 1, 1);
    expect_check("good-count-mismatch", good, 2, 1, -1);
    expect_check("good-comment-mismatch", good, 3, 0, -1);
    expect_check("single-minimal",
                 "User-agent: *\nDisallow: /\n", 1, 0, 1);
    expect_check("allow-only",
                 "User-agent: *\nAllow: /\n", 1, 0, 1);
    expect_check("two-sitemaps-sorted",
                 "User-agent: *\nDisallow: /x\n"
                 "Sitemap: https://example.com/a.xml\n"
                 "Sitemap: https://example.com/b.xml\n",
                 1, 0, 1);
    expect_check("delay-bounds",
                 "User-agent: *\nDisallow: /x\n"
                 "Crawl-delay: 3600\n",
                 1, 0, 1);

    expect_get("get-star", good, "*",
               "Allow: /public/\n"
               "Disallow: /admin/\n"
               "Disallow: /tmp");
    expect_get("get-alpha", good, "alpha-bot",
               "Disallow: /");
    expect_get("get-beta", good, "beta",
               "Allow: /docs/page.html$\n"
               "Disallow: /docs/draft/\n"
               "Crawl-delay: 10");
    expect_get("get-absent", good, "gamma", NULL);
    expect_get("get-uppercase", good, "Beta", NULL);
    expect_get("get-empty", good, "", NULL);
    expect_get("get-path-not-agent", good, "/admin/", NULL);

    /* Refusals: shape. */
    expect_check("null", NULL, 1, 0, -1);
    expect_check("empty", "", 1, 0, -1);
    expect_check("no-final-lf",
                 "User-agent: *\nDisallow: /", 1, 0, -1);
    expect_check("crlf",
                 "User-agent: *\r\nDisallow: /\n", 1, 0, -1);
    expect_check("blank-line",
                 "User-agent: *\n\nDisallow: /\n", 1, 0, -1);
    expect_check("comment-only", "# nothing else\n", 1, 1,
                 -1);
    expect_check("comment-no-space",
                 "#tight\nUser-agent: *\nDisallow: /\n",
                 1, 1, -1);
    expect_check("comment-after-group",
                 "User-agent: *\nDisallow: /\n# late\n",
                 1, 1, -1);
    expect_check("tab-separator",
                 "User-agent:\t*\nDisallow: /\n", 1, 0, -1);
    expect_check("trailing-space",
                 "User-agent: * \nDisallow: /\n", 1, 0, -1);
    expect_check("lowercase-directive",
                 "user-agent: *\nDisallow: /\n", 1, 0, -1);
    expect_check("unknown-directive",
                 "User-agent: *\nHost: example.com\n",
                 1, 0, -1);
    expect_check("rule-before-agent",
                 "Disallow: /\n", 1, 0, -1);
    expect_check("group-no-rule",
                 "User-agent: *\nUser-agent: beta\n"
                 "Disallow: /\n",
                 2, 0, -1);
    expect_check("last-group-no-rule",
                 "User-agent: *\nDisallow: /\n"
                 "User-agent: beta\n",
                 2, 0, -1);
    expect_check("shared-group-agents",
                 "User-agent: alpha\nUser-agent: beta\n"
                 "Disallow: /\n",
                 2, 0, -1);

    /* Refusals: agents and order. */
    expect_check("uppercase-agent",
                 "User-agent: Alpha\nDisallow: /\n", 1, 0, -1);
    expect_check("agent-double-hyphen",
                 "User-agent: al--pha\nDisallow: /\n",
                 1, 0, -1);
    expect_check("agent-trailing-hyphen",
                 "User-agent: alpha-\nDisallow: /\n",
                 1, 0, -1);
    expect_check("duplicate-agent",
                 "User-agent: beta\nDisallow: /\n"
                 "User-agent: beta\nDisallow: /x\n",
                 2, 0, -1);
    expect_check("unsorted-agents",
                 "User-agent: beta\nDisallow: /\n"
                 "User-agent: alpha\nDisallow: /x\n",
                 2, 0, -1);
    expect_check("star-not-first",
                 "User-agent: alpha\nDisallow: /\n"
                 "User-agent: *\nDisallow: /x\n",
                 2, 0, -1);

    /* Refusals: rules and paths. */
    expect_check("allow-after-disallow",
                 "User-agent: *\nDisallow: /a\nAllow: /b\n",
                 1, 0, -1);
    expect_check("duplicate-allow",
                 "User-agent: *\nAllow: /a\nAllow: /a\n",
                 1, 0, -1);
    expect_check("unsorted-allow",
                 "User-agent: *\nAllow: /b\nAllow: /a\n",
                 1, 0, -1);
    expect_check("unsorted-disallow",
                 "User-agent: *\nDisallow: /b\n"
                 "Disallow: /a\n",
                 1, 0, -1);
    expect_check("allow-disallow-conflict",
                 "User-agent: *\nAllow: /a\nDisallow: /a\n",
                 1, 0, -1);
    expect_check("empty-disallow-value",
                 "User-agent: *\nDisallow:\n", 1, 0, -1);
    expect_check("path-no-slash",
                 "User-agent: *\nDisallow: admin\n", 1, 0, -1);
    expect_check("path-wildcard",
                 "User-agent: *\nDisallow: /*.pdf\n", 1, 0, -1);
    expect_check("path-query",
                 "User-agent: *\nDisallow: /search?q=x\n",
                 1, 0, -1);
    expect_check("path-uppercase",
                 "User-agent: *\nDisallow: /Admin/\n",
                 1, 0, -1);
    expect_check("path-dotdot",
                 "User-agent: *\nDisallow: /a/../b\n",
                 1, 0, -1);
    expect_check("path-double-slash",
                 "User-agent: *\nDisallow: /a//b\n", 1, 0, -1);
    expect_check("path-anchor-after-slash",
                 "User-agent: *\nDisallow: /a/$\n", 1, 0, -1);
    expect_check("path-root-anchor",
                 "User-agent: *\nDisallow: /$\n", 1, 0, -1);

    /* Refusals: crawl-delay. */
    expect_check("delay-zero",
                 "User-agent: *\nDisallow: /x\n"
                 "Crawl-delay: 0\n",
                 1, 0, -1);
    expect_check("delay-leading-zero",
                 "User-agent: *\nDisallow: /x\n"
                 "Crawl-delay: 05\n",
                 1, 0, -1);
    expect_check("delay-too-big",
                 "User-agent: *\nDisallow: /x\n"
                 "Crawl-delay: 3601\n",
                 1, 0, -1);
    expect_check("delay-fraction",
                 "User-agent: *\nDisallow: /x\n"
                 "Crawl-delay: 1.5\n",
                 1, 0, -1);
    expect_check("delay-before-rules",
                 "User-agent: *\nCrawl-delay: 5\n"
                 "Disallow: /x\n",
                 1, 0, -1);
    expect_check("delay-twice",
                 "User-agent: *\nDisallow: /x\n"
                 "Crawl-delay: 5\nCrawl-delay: 6\n",
                 1, 0, -1);
    expect_check("rule-after-delay",
                 "User-agent: *\nDisallow: /x\n"
                 "Crawl-delay: 5\nDisallow: /y\n",
                 1, 0, -1);

    /* Refusals: sitemap. */
    expect_check("sitemap-before-group",
                 "Sitemap: https://example.com/s.xml\n"
                 "User-agent: *\nDisallow: /\n",
                 1, 0, -1);
    expect_check("group-after-sitemap",
                 "User-agent: *\nDisallow: /x\n"
                 "Sitemap: https://example.com/s.xml\n"
                 "User-agent: beta\nDisallow: /\n",
                 2, 0, -1);
    expect_check("sitemap-http",
                 "User-agent: *\nDisallow: /x\n"
                 "Sitemap: http://example.com/s.xml\n",
                 1, 0, -1);
    expect_check("sitemap-not-xml",
                 "User-agent: *\nDisallow: /x\n"
                 "Sitemap: https://example.com/s.txt\n",
                 1, 0, -1);
    expect_check("sitemap-host-no-dot",
                 "User-agent: *\nDisallow: /x\n"
                 "Sitemap: https://localhost/s.xml\n",
                 1, 0, -1);
    expect_check("sitemap-uppercase-host",
                 "User-agent: *\nDisallow: /x\n"
                 "Sitemap: https://Example.com/s.xml\n",
                 1, 0, -1);
    expect_check("sitemap-unsorted",
                 "User-agent: *\nDisallow: /x\n"
                 "Sitemap: https://example.com/b.xml\n"
                 "Sitemap: https://example.com/a.xml\n",
                 1, 0, -1);
    expect_check("sitemap-duplicate",
                 "User-agent: *\nDisallow: /x\n"
                 "Sitemap: https://example.com/a.xml\n"
                 "Sitemap: https://example.com/a.xml\n",
                 1, 0, -1);

    /* Refusals: non-ASCII bytes. */
    expect_check("raw-non-ascii",
                 "User-agent: *\nDisallow: /caf\xc3\xa9\n",
                 1, 0, -1);
    expect_check("del-byte",
                 "User-agent: *\nDisallow: /x\x7f\n",
                 1, 0, -1);

    /* Expected-count bounds are refused, not clamped. */
    expect_check("exp-zero", good, 0, 1, -1);
    expect_check("exp-too-big", good,
                 ROBOTS_MAX_GROUPS + 1, 1, -1);

    if (failures != 0) {
        printf("robots_strict_data46: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("robots_strict_data46: all checks passed\n");
    return 0;
}
