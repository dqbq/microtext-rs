/* llms_txt_strict_data52.c -- strict canonical
 * llms.txt guard (data-52).
 *
 * Owner approved whole-team push 2026-12-30; leader
 * permission in agi-lab, batch forbidden, own slice
 * only.  Teamchat 127.0.0.1:8080 refused connection
 * at run start, so opinion post could not land;
 * stated plainly, not faked.  No local build/test,
 * CI is judge.  No Bangla data added (nothing
 * unreviewed), no external material; witnesses are
 * own-written synthetic text, example.com only.
 *
 * Absence verified by code search on
 * dqbq/microtext-rs main at 3ed5b18: "llms.txt",
 * "app-ads", "webmanifest" and "sitemap" each had
 * zero hits.  Distinct from data-51 humans.txt
 * (credits), data-50 ads.txt (authorised sellers),
 * data-49 security.txt (disclosure contacts) and
 * data-46 robots.txt (crawler rules): this is the
 * machine-readable index pointing language models
 * at a site's key pages.  Real llms.txt is loose
 * Markdown: blank lines, optional summary, free
 * prose, any section order, relative links.
 * Everything narrower here is this guard's
 * canonical rule, documented as such, not claimed
 * as a host rule.
 *
 * Grammar: non-empty, every line LF-terminated
 * incl. last, no blank lines, no CR, printable
 * ASCII only, no tab, no trailing space, line
 * <= 384 bytes.  Exactly:
 *   line 1: "# Title"
 *   line 2: "> Summary"
 *   then 1..8 sections, each "## Name" followed
 *   by 1..16 link lines.
 * Title/Name: 1..80 bytes, first and last
 * alphanumeric, no double space, none of
 * '#' '[' ']' '(' ')' '<' '>'.
 * Summary: 1..200 bytes, same rules plus no
 * leading '>' beyond the marker.
 * Section names strictly ascending bytewise.
 * Link line exactly:
 *   - [Label](https://host/path): Description
 * Label: 1..80, first/last alphanumeric, no
 * double space, none of '[' ']' '(' ')' '<' '>'.
 * URL: https only, host lowercase labels
 * [a-z0-9-] dot-separated, at least one dot, no
 * label starting/ending '-', final label >= 2
 * letters; path empty or '/...' using
 * [A-Za-z0-9._~/-], no "//", no trailing "/."
 * or "/.."; no query, fragment, port, userinfo.
 * URLs within a section strictly ascending
 * bytewise, so duplicates are refused.
 * Description: 1..160, first/last alphanumeric,
 * no double space, none of '<' '>' '[' ']'.
 * Total links 1..128.
 *
 *   llms_check(in,len,exp_links,out_links):
 *     1 with output == expected on a strict
 *     buffer; -1, output untouched, otherwise.
 *   llms_get(in,len,section,label,out_off,out_len):
 *     1 after whole buffer passes, span of URL
 *     for exact label in exact section; -1,
 *     outputs untouched, otherwise/absent.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define LLMS_MAX_LINE 384
#define LLMS_MAX_SECTIONS 8
#define LLMS_MAX_PER_SECTION 16
#define LLMS_MAX_LINKS 128
#define LLMS_MAX_TEXT 200

static int is_lower(unsigned char c)
{ return c >= 'a' && c <= 'z'; }
static int is_upper(unsigned char c)
{ return c >= 'A' && c <= 'Z'; }
static int is_digit(unsigned char c)
{ return c >= '0' && c <= '9'; }
static int is_alnum(unsigned char c)
{ return is_lower(c) || is_upper(c) || is_digit(c); }

static int text_valid(const char *s, size_t n, size_t max)
{
    size_t i;
    if (n == 0 || n > max)
        return 0;
    if (!is_alnum((unsigned char)s[0]) ||
        !is_alnum((unsigned char)s[n - 1]))
        return 0;
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (c < 0x20 || c > 0x7e)
            return 0;
        if (c == '#' || c == '[' || c == ']' ||
            c == '(' || c == ')' || c == '<' ||
            c == '>' || c == '*' || c == '`')
            return 0;
        if (i + 1 < n && s[i] == ' ' && s[i + 1] == ' ')
            return 0;
    }
    return 1;
}

static int url_valid(const char *s, size_t n)
{
    size_t i, host_end, label_start, dots = 0;
    size_t last_label_start = 0;
    if (n < 12 || n > 200)
        return 0;
    if (memcmp(s, "https://", 8) != 0)
        return 0;
    host_end = 8;
    while (host_end < n && s[host_end] != '/')
        host_end++;
    if (host_end == 8)
        return 0;
    label_start = 8;
    for (i = 8; i <= host_end; i++) {
        if (i == host_end || s[i] == '.') {
            size_t ln = i - label_start;
            if (ln == 0 || ln > 63)
                return 0;
            if (s[label_start] == '-' ||
                s[i - 1] == '-')
                return 0;
            if (i < host_end) {
                dots++;
                last_label_start = i + 1;
            }
            label_start = i + 1;
        } else {
            unsigned char c = (unsigned char)s[i];
            if (!is_lower(c) && !is_digit(c) && c != '-')
                return 0;
        }
    }
    if (dots == 0)
        return 0;
    if (host_end - last_label_start < 2)
        return 0;
    for (i = last_label_start; i < host_end; i++)
        if (!is_lower((unsigned char)s[i]))
            return 0;
    for (i = host_end; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (!is_alnum(c) && c != '.' && c != '_' &&
            c != '~' && c != '-' && c != '/')
            return 0;
        if (i + 1 < n && s[i] == '/' && s[i + 1] == '/')
            return 0;
    }
    if (n - host_end >= 2 &&
        memcmp(s + n - 2, "/.", 2) == 0)
        return 0;
    if (n - host_end >= 3 &&
        memcmp(s + n - 3, "/..", 3) == 0)
        return 0;
    return 1;
}

static int ascending(const char *prev, size_t prev_len,
                     const char *cur, size_t cur_len)
{
    size_t m = prev_len < cur_len ? prev_len : cur_len;
    int cmp = memcmp(prev, cur, m);
    if (cmp != 0)
        return cmp < 0;
    return prev_len < cur_len;
}

/* Fetch next line (without LF).  Returns 1, or -1. */
static int next_line(const char *in, size_t len,
                     size_t *pos, size_t *off, size_t *n)
{
    size_t start = *pos, i;
    if (start >= len)
        return -1;
    i = start;
    while (i < len && in[i] != '\n')
        i++;
    if (i >= len)
        return -1;
    *off = start;
    *n = i - start;
    *pos = i + 1;
    if (*n == 0 || *n > LLMS_MAX_LINE)
        return -1;
    if (in[start + *n - 1] == ' ')
        return -1;
    for (i = 0; i < *n; i++) {
        unsigned char c = (unsigned char)in[start + i];
        if (c < 0x20 || c > 0x7e)
            return -1;
    }
    return 1;
}

static int llms_parse(const char *in, size_t len,
                      const char *want_section,
                      const char *want_label,
                      size_t *out_links,
                      size_t *out_off, size_t *out_len)
{
    size_t pos = 0, off = 0, n = 0, links = 0;
    size_t prev_sec_off = 0, prev_sec_len = 0;
    size_t found_off = 0, found_len = 0;
    int sections = 0, found = 0;

    if (in == NULL || len == 0)
        return -1;
    if (in[len - 1] != '\n')
        return -1;
    /* Title */
    if (next_line(in, len, &pos, &off, &n) != 1)
        return -1;
    if (n < 3 || in[off] != '#' || in[off + 1] != ' ' ||
        in[off + 2] == ' ')
        return -1;
    if (!text_valid(in + off + 2, n - 2, 80))
        return -1;
    /* Summary */
    if (next_line(in, len, &pos, &off, &n) != 1)
        return -1;
    if (n < 3 || in[off] != '>' || in[off + 1] != ' ' ||
        in[off + 2] == ' ')
        return -1;
    if (!text_valid(in + off + 2, n - 2, LLMS_MAX_TEXT))
        return -1;

    while (pos < len) {
        size_t sec_off, sec_len, in_section = 0;
        size_t prev_url_off = 0, prev_url_len = 0;
        int this_wanted = 0;
        if (next_line(in, len, &pos, &off, &n) != 1)
            return -1;
        if (n < 4 || memcmp(in + off, "## ", 3) != 0 ||
            in[off + 3] == ' ')
            return -1;
        sec_off = off + 3;
        sec_len = n - 3;
        if (!text_valid(in + sec_off, sec_len, 80))
            return -1;
        sections++;
        if (sections > LLMS_MAX_SECTIONS)
            return -1;
        if (sections > 1 &&
            !ascending(in + prev_sec_off, prev_sec_len,
                       in + sec_off, sec_len))
            return -1;
        prev_sec_off = sec_off;
        prev_sec_len = sec_len;
        if (want_section != NULL &&
            strlen(want_section) == sec_len &&
            memcmp(in + sec_off, want_section,
                   sec_len) == 0)
            this_wanted = 1;

        while (pos < len && in[pos] == '-') {
            size_t i, label_end, url_off, url_len;
            size_t desc_off;
            if (next_line(in, len, &pos, &off, &n) != 1)
                return -1;
            if (n < 12 || memcmp(in + off, "- [", 3) != 0)
                return -1;
            label_end = 0;
            for (i = 3; i < n; i++) {
                if (in[off + i] == ']') {
                    label_end = i;
                    break;
                }
            }
            if (label_end == 0)
                return -1;
            if (!text_valid(in + off + 3, label_end - 3,
                            80))
                return -1;
            if (label_end + 1 >= n ||
                in[off + label_end + 1] != '(')
                return -1;
            url_off = off + label_end + 2;
            i = label_end + 2;
            while (i < n && in[off + i] != ')')
                i++;
            if (i >= n)
                return -1;
            url_len = (off + i) - url_off;
            if (!url_valid(in + url_off, url_len))
                return -1;
            if (i + 2 >= n || in[off + i + 1] != ':' ||
                in[off + i + 2] != ' ' ||
                (i + 3 < n && in[off + i + 3] == ' '))
                return -1;
            desc_off = off + i + 3;
            if (!text_valid(in + desc_off,
                            (off + n) - desc_off, 160))
                return -1;
            in_section++;
            if (in_section > LLMS_MAX_PER_SECTION)
                return -1;
            if (in_section > 1 &&
                !ascending(in + prev_url_off,
                           prev_url_len,
                           in + url_off, url_len))
                return -1;
            prev_url_off = url_off;
            prev_url_len = url_len;
            if (this_wanted && !found &&
                strlen(want_label) == label_end - 3 &&
                memcmp(in + off + 3, want_label,
                       label_end - 3) == 0) {
                found = 1;
                found_off = url_off;
                found_len = url_len;
            }
            links++;
        }
        if (in_section == 0)
            return -1;
    }
    if (sections == 0 || links == 0 ||
        links > LLMS_MAX_LINKS)
        return -1;
    if (want_section != NULL && !found)
        return -1;
    if (out_links != NULL)
        *out_links = links;
    if (want_section != NULL) {
        *out_off = found_off;
        *out_len = found_len;
    }
    return 1;
}

static int llms_check(const char *in, size_t len,
                      size_t exp_links, size_t *out_links)
{
    size_t links = 0;
    if (out_links == NULL)
        return -1;
    if (exp_links == 0 || exp_links > LLMS_MAX_LINKS)
        return -1;
    if (llms_parse(in, len, NULL, NULL, &links,
                   NULL, NULL) != 1)
        return -1;
    if (links != exp_links)
        return -1;
    *out_links = links;
    return 1;
}

static int llms_get(const char *in, size_t len,
                    const char *section,
                    const char *label,
                    size_t *out_off, size_t *out_len)
{
    size_t off = 0, vlen = 0;
    if (section == NULL || label == NULL ||
        out_off == NULL || out_len == NULL)
        return -1;
    if (!text_valid(section, strlen(section), 80))
        return -1;
    if (!text_valid(label, strlen(label), 80))
        return -1;
    if (llms_parse(in, len, section, label, NULL,
                   &off, &vlen) != 1)
        return -1;
    *out_off = off;
    *out_len = vlen;
    return 1;
}

static int failures = 0;

static void expect_check(const char *name, const char *buf,
                         size_t exp_links, int want)
{
    size_t r = 777;
    int got = llms_check(buf, buf ? strlen(buf) : 0,
                         exp_links, &r);
    if (got != want) {
        printf("FAIL %s: check got %d want %d\n",
               name, got, want);
        failures++;
        return;
    }
    if (want == 1 && r != exp_links) {
        printf("FAIL %s: links %zu want %zu\n",
               name, r, exp_links);
        failures++;
    }
    if (want == -1 && r != 777) {
        printf("FAIL %s: output touched\n", name);
        failures++;
    }
}

static void expect_get(const char *name, const char *buf,
                       const char *section,
                       const char *label,
                       const char *want)
{
    size_t off = 777, vlen = 888;
    int got = llms_get(buf, strlen(buf), section,
                       label, &off, &vlen);
    if (want == NULL) {
        if (got != -1 || off != 777 || vlen != 888) {
            printf("FAIL %s: get want -1 untouched\n",
                   name);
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
        "# Example Project\n"
        "> Example project documentation index\n"
        "## Docs\n"
        "- [Guide](https://example.com/guide): "
        "User guide\n"
        "- [Reference](https://example.com/ref): "
        "API reference\n"
        "## Optional\n"
        "- [Blog](https://example.com/blog): "
        "Project blog\n";
    static const char minimal[] =
        "# Example\n"
        "> Summary here\n"
        "## Docs\n"
        "- [Home](https://example.com): Home page\n";

    expect_check("good", good, 3, 1);
    expect_check("good-count-mismatch", good, 2, -1);
    expect_check("minimal", minimal, 1, 1);
    expect_check("null", NULL, 1, -1);
    expect_check("empty", "", 1, -1);
    expect_check("exp-zero", good, 0, -1);
    expect_check("no-final-lf",
        "# Example\n> Summary here\n## Docs\n"
        "- [Home](https://example.com): Home page",
        1, -1);
    expect_check("blank-line",
        "# Example\n\n> Summary here\n## Docs\n"
        "- [Home](https://example.com): Home page\n",
        1, -1);
    expect_check("missing-summary",
        "# Example\n## Docs\n"
        "- [Home](https://example.com): Home page\n",
        1, -1);
    expect_check("missing-title",
        "> Summary here\n## Docs\n"
        "- [Home](https://example.com): Home page\n",
        1, -1);
    expect_check("h1-no-space",
        "#Example\n> Summary here\n## Docs\n"
        "- [Home](https://example.com): Home page\n",
        1, -1);
    expect_check("section-out-of-order",
        "# Example\n> Summary here\n"
        "## Optional\n"
        "- [Blog](https://example.com/blog): Blog\n"
        "## Docs\n"
        "- [Home](https://example.com): Home\n",
        2, -1);
    expect_check("duplicate-section",
        "# Example\n> Summary here\n"
        "## Docs\n"
        "- [Home](https://example.com): Home\n"
        "## Docs\n"
        "- [Guide](https://example.com/guide): "
        "Guide\n",
        2, -1);
    expect_check("empty-section",
        "# Example\n> Summary here\n"
        "## Docs\n## Optional\n"
        "- [Blog](https://example.com/blog): Blog\n",
        1, -1);
    expect_check("http-refused",
        "# Example\n> Summary here\n## Docs\n"
        "- [Home](http://example.com): Home\n",
        1, -1);
    expect_check("relative-refused",
        "# Example\n> Summary here\n## Docs\n"
        "- [Home](/home): Home page\n",
        1, -1);
    expect_check("query-refused",
        "# Example\n> Summary here\n## Docs\n"
        "- [Home](https://example.com/?x=1): Home\n",
        1, -1);
    expect_check("uppercase-host",
        "# Example\n> Summary here\n## Docs\n"
        "- [Home](https://Example.com): Home\n",
        1, -1);
    expect_check("no-dot-host",
        "# Example\n> Summary here\n## Docs\n"
        "- [Home](https://example): Home page\n",
        1, -1);
    expect_check("url-out-of-order",
        "# Example\n> Summary here\n## Docs\n"
        "- [Ref](https://example.com/ref): Ref\n"
        "- [Guide](https://example.com/guide): "
        "Guide\n",
        2, -1);
    expect_check("duplicate-url",
        "# Example\n> Summary here\n## Docs\n"
        "- [Home](https://example.com): Home\n"
        "- [Main](https://example.com): Main\n",
        2, -1);
    expect_check("missing-description",
        "# Example\n> Summary here\n## Docs\n"
        "- [Home](https://example.com)\n",
        1, -1);
    expect_check("double-space-title",
        "# Example  Project\n> Summary here\n"
        "## Docs\n"
        "- [Home](https://example.com): Home\n",
        1, -1);
    expect_check("trailing-space",
        "# Example \n> Summary here\n## Docs\n"
        "- [Home](https://example.com): Home\n",
        1, -1);
    expect_check("crlf",
        "# Example\r\n> Summary here\n## Docs\n"
        "- [Home](https://example.com): Home\n",
        1, -1);
    expect_check("prose-line",
        "# Example\n> Summary here\n"
        "Some prose here\n## Docs\n"
        "- [Home](https://example.com): Home\n",
        1, -1);
    expect_check("dotdot-path",
        "# Example\n> Summary here\n## Docs\n"
        "- [Up](https://example.com/a/..): Up\n",
        1, -1);

    expect_get("get-guide", good, "Docs", "Guide",
               "https://example.com/guide");
    expect_get("get-blog", good, "Optional", "Blog",
               "https://example.com/blog");
    expect_get("get-wrong-section", good, "Optional",
               "Guide", NULL);
    expect_get("get-absent", good, "Docs", "Missing",
               NULL);
    expect_get("get-bad-section", good, "Docs]",
               "Guide", NULL);

    if (failures != 0) {
        printf("llms_txt_strict_data52: %d failures\n",
               failures);
        return 1;
    }
    printf("llms_txt_strict_data52: ok\n");
    return 0;
}
