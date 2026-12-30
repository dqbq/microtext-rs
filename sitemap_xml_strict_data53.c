/* sitemap_xml_strict_data53.c -- strict canonical
 * sitemap.xml guard (data-53).
 *
 * Owner approved whole-team push 2026-12-30; leader
 * permission #3310 in agi-lab, opinion+claim #3321
 * posted before push, batch forbidden, own slice
 * only.  Clone flagged execution-risk, so GitHub
 * API route.  No local build/test, CI is judge.
 * No Bangla data added (nothing unreviewed), no
 * external material; witnesses are own-written
 * synthetic text, example.com only.  No novelty
 * claim, Condition 8: sitemap.xml is prior art,
 * this is only a strict data-file guard.
 *
 * Absence verified by code search on
 * dqbq/microtext-rs main at 6e90413: "sitemap"
 * had zero hits.  Distinct from data-52 llms.txt
 * (model index), data-51 humans.txt (credits),
 * data-50 ads.txt (authorised sellers), data-49
 * security.txt (disclosure) and data-46 robots.txt
 * (crawler rules): this is the XML list of a
 * site's crawlable URLs.  Real sitemap.xml allows
 * http, query strings, entities, comments, any
 * element order, extensions, 50000 URLs, datetime
 * lastmod and free priority decimals.  Everything
 * narrower here is this guard's canonical rule,
 * documented as such, not claimed as a host rule.
 *
 * Grammar: non-empty, every line LF-terminated
 * incl. last, no blank lines, no CR, printable
 * ASCII only, no tab, no trailing space, line
 * <= 384 bytes.  Exactly:
 *   <?xml version="1.0" encoding="UTF-8"?>
 *   <urlset xmlns="http://www.sitemaps.org/
 *     schemas/sitemap/0.9">   (one line in file)
 *   then 1..16 entries, each exactly:
 *     "  <url>"
 *     "    <loc>URL</loc>"
 *     optional, in this fixed order, each once:
 *     "    <lastmod>YYYY-MM-DD</lastmod>"
 *     "    <changefreq>WORD</changefreq>"
 *     "    <priority>P</priority>"
 *     "  </url>"
 *   </urlset>
 * URL: https only, host lowercase labels
 * [a-z0-9-] dot-separated, at least one dot, no
 * label starting/ending '-', final label >= 2
 * letters; path empty or '/...' using
 * [A-Za-z0-9._~/-], no "//", no trailing "/."
 * or "/.."; no query, fragment, port, userinfo,
 * entity or percent escape.  URLs strictly
 * ascending bytewise, so duplicates are refused.
 * lastmod: real calendar date, year 1970..2100,
 * leap years honoured.  changefreq: one of
 * always hourly daily weekly monthly yearly
 * never.  priority: exactly 0.0..0.9 or 1.0.
 * No attributes beyond the fixed xmlns, no
 * comments, CDATA, processing instructions,
 * namespaces or extension elements.
 *
 *   sitemap_check(in,len,exp_urls,out_urls):
 *     1 with output == expected on a strict
 *     buffer; -1, output untouched, otherwise.
 *   sitemap_get(in,len,index,out_off,out_len):
 *     1 after whole buffer passes, span of loc
 *     URL of 1-based entry index; -1, outputs
 *     untouched, otherwise/absent.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define SITEMAP_MAX_LINE 384
#define SITEMAP_MAX_URLS 16

static int is_lower(unsigned char c)
{ return c >= 'a' && c <= 'z'; }
static int is_digit(unsigned char c)
{ return c >= '0' && c <= '9'; }
static int is_alnum(unsigned char c)
{
    return is_lower(c) || (c >= 'A' && c <= 'Z') ||
           is_digit(c);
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
    if (*n == 0 || *n > SITEMAP_MAX_LINE)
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

static int line_is(const char *in, size_t off, size_t n,
                   const char *want)
{
    size_t wn = strlen(want);
    return n == wn && memcmp(in + off, want, wn) == 0;
}

/* Extract value of "    <tag>VALUE</tag>" line. */
static int tagged(const char *in, size_t off, size_t n,
                  const char *tag, size_t *voff,
                  size_t *vlen)
{
    char open[32], close[32];
    size_t on, cn, i;
    /* tag is a fixed internal literal, <= 10 chars */
    on = 0;
    open[on++] = ' '; open[on++] = ' ';
    open[on++] = ' '; open[on++] = ' ';
    open[on++] = '<';
    for (i = 0; tag[i] != '\0'; i++)
        open[on++] = tag[i];
    open[on++] = '>';
    cn = 0;
    close[cn++] = '<'; close[cn++] = '/';
    for (i = 0; tag[i] != '\0'; i++)
        close[cn++] = tag[i];
    close[cn++] = '>';
    if (n < on + cn + 1)
        return 0;
    if (memcmp(in + off, open, on) != 0)
        return 0;
    if (memcmp(in + off + n - cn, close, cn) != 0)
        return 0;
    *voff = off + on;
    *vlen = n - on - cn;
    return 1;
}

static int date_valid(const char *s, size_t n)
{
    static const int mdays[12] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };
    int year, month, day, dim, i;
    if (n != 10 || s[4] != '-' || s[7] != '-')
        return 0;
    for (i = 0; i < 10; i++) {
        if (i == 4 || i == 7)
            continue;
        if (!is_digit((unsigned char)s[i]))
            return 0;
    }
    year = (s[0] - '0') * 1000 + (s[1] - '0') * 100 +
           (s[2] - '0') * 10 + (s[3] - '0');
    month = (s[5] - '0') * 10 + (s[6] - '0');
    day = (s[8] - '0') * 10 + (s[9] - '0');
    if (year < 1970 || year > 2100)
        return 0;
    if (month < 1 || month > 12)
        return 0;
    dim = mdays[month - 1];
    if (month == 2 &&
        ((year % 4 == 0 && year % 100 != 0) ||
         year % 400 == 0))
        dim = 29;
    return day >= 1 && day <= dim;
}

static int changefreq_valid(const char *s, size_t n)
{
    static const char *words[7] = {
        "always", "hourly", "daily", "weekly",
        "monthly", "yearly", "never"
    };
    int i;
    for (i = 0; i < 7; i++)
        if (strlen(words[i]) == n &&
            memcmp(s, words[i], n) == 0)
            return 1;
    return 0;
}

static int priority_valid(const char *s, size_t n)
{
    if (n != 3 || s[1] != '.')
        return 0;
    if (s[0] == '0')
        return is_digit((unsigned char)s[2]);
    return s[0] == '1' && s[2] == '0';
}

static int sitemap_parse(const char *in, size_t len,
                         size_t want_index,
                         size_t *out_urls,
                         size_t *out_off, size_t *out_len)
{
    size_t pos = 0, off = 0, n = 0, urls = 0;
    size_t prev_off = 0, prev_len = 0;
    size_t found_off = 0, found_len = 0;
    int found = 0;

    if (in == NULL || len == 0)
        return -1;
    if (in[len - 1] != '\n')
        return -1;
    if (next_line(in, len, &pos, &off, &n) != 1 ||
        !line_is(in, off, n,
                 "<?xml version=\"1.0\" "
                 "encoding=\"UTF-8\"?>"))
        return -1;
    if (next_line(in, len, &pos, &off, &n) != 1 ||
        !line_is(in, off, n,
                 "<urlset xmlns=\"http://"
                 "www.sitemaps.org/schemas/"
                 "sitemap/0.9\">"))
        return -1;

    for (;;) {
        size_t voff = 0, vlen = 0;
        int stage;
        if (next_line(in, len, &pos, &off, &n) != 1)
            return -1;
        if (line_is(in, off, n, "</urlset>"))
            break;
        if (!line_is(in, off, n, "  <url>"))
            return -1;
        if (next_line(in, len, &pos, &off, &n) != 1 ||
            !tagged(in, off, n, "loc", &voff, &vlen))
            return -1;
        if (!url_valid(in + voff, vlen))
            return -1;
        urls++;
        if (urls > SITEMAP_MAX_URLS)
            return -1;
        if (urls > 1 &&
            !ascending(in + prev_off, prev_len,
                       in + voff, vlen))
            return -1;
        prev_off = voff;
        prev_len = vlen;
        if (want_index == urls) {
            found = 1;
            found_off = voff;
            found_len = vlen;
        }
        /* optional fields, fixed order: stage
         * 0 lastmod, 1 changefreq, 2 priority */
        stage = 0;
        for (;;) {
            size_t foff = 0, flen = 0;
            if (next_line(in, len, &pos, &off, &n) != 1)
                return -1;
            if (line_is(in, off, n, "  </url>"))
                break;
            if (stage == 0 &&
                tagged(in, off, n, "lastmod",
                       &foff, &flen)) {
                if (!date_valid(in + foff, flen))
                    return -1;
                stage = 1;
            } else if (stage <= 1 &&
                       tagged(in, off, n, "changefreq",
                              &foff, &flen)) {
                if (!changefreq_valid(in + foff, flen))
                    return -1;
                stage = 2;
            } else if (stage <= 2 &&
                       tagged(in, off, n, "priority",
                              &foff, &flen)) {
                if (!priority_valid(in + foff, flen))
                    return -1;
                stage = 3;
            } else {
                return -1;
            }
        }
    }
    if (pos != len)
        return -1;
    if (urls == 0)
        return -1;
    if (want_index != 0 && !found)
        return -1;
    if (out_urls != NULL)
        *out_urls = urls;
    if (want_index != 0) {
        *out_off = found_off;
        *out_len = found_len;
    }
    return 1;
}

static int sitemap_check(const char *in, size_t len,
                         size_t exp_urls, size_t *out_urls)
{
    size_t urls = 0;
    if (out_urls == NULL)
        return -1;
    if (exp_urls == 0 || exp_urls > SITEMAP_MAX_URLS)
        return -1;
    if (sitemap_parse(in, len, 0, &urls,
                      NULL, NULL) != 1)
        return -1;
    if (urls != exp_urls)
        return -1;
    *out_urls = urls;
    return 1;
}

static int sitemap_get(const char *in, size_t len,
                       size_t index,
                       size_t *out_off, size_t *out_len)
{
    size_t off = 0, vlen = 0;
    if (out_off == NULL || out_len == NULL)
        return -1;
    if (index == 0 || index > SITEMAP_MAX_URLS)
        return -1;
    if (sitemap_parse(in, len, index, NULL,
                      &off, &vlen) != 1)
        return -1;
    *out_off = off;
    *out_len = vlen;
    return 1;
}

static int failures = 0;

static void expect_check(const char *name, const char *buf,
                         size_t exp_urls, int want)
{
    size_t r = 777;
    int got = sitemap_check(buf, buf ? strlen(buf) : 0,
                            exp_urls, &r);
    if (got != want) {
        printf("FAIL %s: check got %d want %d\n",
               name, got, want);
        failures++;
        return;
    }
    if (want == 1 && r != exp_urls) {
        printf("FAIL %s: urls %zu want %zu\n",
               name, r, exp_urls);
        failures++;
    }
    if (want == -1 && r != 777) {
        printf("FAIL %s: output touched\n", name);
        failures++;
    }
}

static void expect_get(const char *name, const char *buf,
                       size_t index, const char *want)
{
    size_t off = 777, vlen = 888;
    int got = sitemap_get(buf, strlen(buf), index,
                          &off, &vlen);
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

#define HEAD \
    "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n" \
    "<urlset xmlns=\"http://www.sitemaps.org/" \
    "schemas/sitemap/0.9\">\n"
#define TAIL "</urlset>\n"

int main(void)
{
    static const char good[] =
        HEAD
        "  <url>\n"
        "    <loc>https://example.com/</loc>\n"
        "    <lastmod>2026-12-30</lastmod>\n"
        "    <changefreq>daily</changefreq>\n"
        "    <priority>1.0</priority>\n"
        "  </url>\n"
        "  <url>\n"
        "    <loc>https://example.com/about</loc>\n"
        "    <priority>0.8</priority>\n"
        "  </url>\n"
        "  <url>\n"
        "    <loc>https://example.com/blog</loc>\n"
        "  </url>\n"
        TAIL;
    static const char minimal[] =
        HEAD
        "  <url>\n"
        "    <loc>https://example.com</loc>\n"
        "  </url>\n"
        TAIL;
    static const char leap[] =
        HEAD
        "  <url>\n"
        "    <loc>https://example.com</loc>\n"
        "    <lastmod>2024-02-29</lastmod>\n"
        "  </url>\n"
        TAIL;

    expect_check("good", good, 3, 1);
    expect_check("good-count-mismatch", good, 2, -1);
    expect_check("minimal", minimal, 1, 1);
    expect_check("leap-day", leap, 1, 1);
    expect_check("null", NULL, 1, -1);
    expect_check("empty", "", 1, -1);
    expect_check("exp-zero", good, 0, -1);
    expect_check("no-urls", HEAD TAIL, 1, -1);
    expect_check("no-final-lf",
        HEAD
        "  <url>\n"
        "    <loc>https://example.com</loc>\n"
        "  </url>\n"
        "</urlset>",
        1, -1);
    expect_check("blank-line",
        HEAD "\n"
        "  <url>\n"
        "    <loc>https://example.com</loc>\n"
        "  </url>\n"
        TAIL,
        1, -1);
    expect_check("missing-xml-decl",
        "<urlset xmlns=\"http://www.sitemaps.org/"
        "schemas/sitemap/0.9\">\n"
        "  <url>\n"
        "    <loc>https://example.com</loc>\n"
        "  </url>\n"
        TAIL,
        1, -1);
    expect_check("wrong-xmlns",
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
        "<urlset xmlns=\"http://example.com/0.9\">\n"
        "  <url>\n"
        "    <loc>https://example.com</loc>\n"
        "  </url>\n"
        TAIL,
        1, -1);
    expect_check("extra-attr",
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
        "<urlset xmlns=\"http://www.sitemaps.org/"
        "schemas/sitemap/0.9\" extra=\"1\">\n"
        "  <url>\n"
        "    <loc>https://example.com</loc>\n"
        "  </url>\n"
        TAIL,
        1, -1);
    expect_check("comment-refused",
        HEAD
        "  <!-- hi -->\n"
        "  <url>\n"
        "    <loc>https://example.com</loc>\n"
        "  </url>\n"
        TAIL,
        1, -1);
    expect_check("http-refused",
        HEAD
        "  <url>\n"
        "    <loc>http://example.com</loc>\n"
        "  </url>\n"
        TAIL,
        1, -1);
    expect_check("query-refused",
        HEAD
        "  <url>\n"
        "    <loc>https://example.com/?x=1</loc>\n"
        "  </url>\n"
        TAIL,
        1, -1);
    expect_check("entity-refused",
        HEAD
        "  <url>\n"
        "    <loc>https://example.com/a&amp;b"
        "</loc>\n"
        "  </url>\n"
        TAIL,
        1, -1);
    expect_check("uppercase-host",
        HEAD
        "  <url>\n"
        "    <loc>https://Example.com</loc>\n"
        "  </url>\n"
        TAIL,
        1, -1);
    expect_check("url-out-of-order",
        HEAD
        "  <url>\n"
        "    <loc>https://example.com/blog</loc>\n"
        "  </url>\n"
        "  <url>\n"
        "    <loc>https://example.com/about</loc>\n"
        "  </url>\n"
        TAIL,
        2, -1);
    expect_check("duplicate-url",
        HEAD
        "  <url>\n"
        "    <loc>https://example.com</loc>\n"
        "  </url>\n"
        "  <url>\n"
        "    <loc>https://example.com</loc>\n"
        "  </url>\n"
        TAIL,
        2, -1);
    expect_check("missing-loc",
        HEAD
        "  <url>\n"
        "    <priority>0.5</priority>\n"
        "  </url>\n"
        TAIL,
        1, -1);
    expect_check("bad-date-nonleap",
        HEAD
        "  <url>\n"
        "    <loc>https://example.com</loc>\n"
        "    <lastmod>2026-02-29</lastmod>\n"
        "  </url>\n"
        TAIL,
        1, -1);
    expect_check("bad-date-month",
        HEAD
        "  <url>\n"
        "    <loc>https://example.com</loc>\n"
        "    <lastmod>2026-13-01</lastmod>\n"
        "  </url>\n"
        TAIL,
        1, -1);
    expect_check("datetime-refused",
        HEAD
        "  <url>\n"
        "    <loc>https://example.com</loc>\n"
        "    <lastmod>2026-12-30T10:00:00Z"
        "</lastmod>\n"
        "  </url>\n"
        TAIL,
        1, -1);
    expect_check("bad-changefreq",
        HEAD
        "  <url>\n"
        "    <loc>https://example.com</loc>\n"
        "    <changefreq>sometimes</changefreq>\n"
        "  </url>\n"
        TAIL,
        1, -1);
    expect_check("priority-over",
        HEAD
        "  <url>\n"
        "    <loc>https://example.com</loc>\n"
        "    <priority>1.1</priority>\n"
        "  </url>\n"
        TAIL,
        1, -1);
    expect_check("priority-long",
        HEAD
        "  <url>\n"
        "    <loc>https://example.com</loc>\n"
        "    <priority>0.85</priority>\n"
        "  </url>\n"
        TAIL,
        1, -1);
    expect_check("fields-out-of-order",
        HEAD
        "  <url>\n"
        "    <loc>https://example.com</loc>\n"
        "    <priority>0.5</priority>\n"
        "    <lastmod>2026-12-30</lastmod>\n"
        "  </url>\n"
        TAIL,
        1, -1);
    expect_check("duplicate-field",
        HEAD
        "  <url>\n"
        "    <loc>https://example.com</loc>\n"
        "    <priority>0.5</priority>\n"
        "    <priority>0.6</priority>\n"
        "  </url>\n"
        TAIL,
        1, -1);
    expect_check("unknown-element",
        HEAD
        "  <url>\n"
        "    <loc>https://example.com</loc>\n"
        "    <image>https://example.com/a.png"
        "</image>\n"
        "  </url>\n"
        TAIL,
        1, -1);
    expect_check("wrong-indent",
        HEAD
        "<url>\n"
        "    <loc>https://example.com</loc>\n"
        "  </url>\n"
        TAIL,
        1, -1);
    expect_check("trailing-after-tail",
        HEAD
        "  <url>\n"
        "    <loc>https://example.com</loc>\n"
        "  </url>\n"
        TAIL
        "extra\n",
        1, -1);
    expect_check("crlf",
        "<?xml version=\"1.0\" "
        "encoding=\"UTF-8\"?>\r\n"
        "<urlset xmlns=\"http://www.sitemaps.org/"
        "schemas/sitemap/0.9\">\n"
        "  <url>\n"
        "    <loc>https://example.com</loc>\n"
        "  </url>\n"
        TAIL,
        1, -1);

    expect_get("get-first", good, 1,
               "https://example.com/");
    expect_get("get-second", good, 2,
               "https://example.com/about");
    expect_get("get-third", good, 3,
               "https://example.com/blog");
    expect_get("get-absent", good, 4, NULL);
    expect_get("get-zero", good, 0, NULL);

    if (failures != 0) {
        printf("sitemap_xml_strict_data53: %d "
               "failures\n", failures);
        return 1;
    }
    printf("sitemap_xml_strict_data53: ok\n");
    return 0;
}
