/* opensearch_xml_strict_data57.c -- strict canonical
 * opensearch.xml guard (data-57).
 *
 * Owner approved whole-team push 2026-12-30; leader
 * permission in agi-lab 2026-12-31 00:35, opinion and
 * claim posted before push, batch forbidden, own slice
 * only.  No local build/test, CI is judge.  No Bangla
 * data added, no external material; witnesses are
 * own-written synthetic text (example.com templates,
 * no real search service).
 * No novelty claim, Condition 8: OpenSearch and the
 * opensearch.xml description document are prior art,
 * this is only a strict data-file guard.
 *
 * Absence verified before claiming at 9c142c8: repo
 * grep (case-insensitive) returned 0 files for
 * "opensearch".  robots.txt (data-46), security.txt
 * (data-49), ads.txt (data-50), humans.txt (data-51),
 * llms.txt (data-52), sitemap.xml (data-53),
 * browserconfig.xml (data-54), manifest.webmanifest
 * (data-55) and assetlinks.json (data-56) are already
 * covered; apple-app-site-association was rejected as
 * a candidate because data-56 already mentions it.
 * This is the browser search-engine description
 * document conventionally served at /opensearch.xml,
 * distinct from the sitemap (URL inventory) and the
 * web-app manifest (install metadata).
 * Real OpenSearch documents allow any element order,
 * optional LongName/Image/Tags/Contact/Query and
 * more, extra attributes, several query parameters,
 * other placeholders such as {count}, relative
 * templates and free XML whitespace.  Everything
 * narrower here is this guard's canonical rule,
 * documented as such, not claimed as a host rule.
 *
 * Grammar: non-empty, every line LF-terminated incl.
 * last, no blank lines, no CR/tab, printable ASCII
 * only, no trailing space, line <= 256 bytes, in
 * this fixed shape (2-space indent):
 *   <?xml version="1.0" encoding="UTF-8"?>
 *   <OpenSearchDescription
 *       xmlns="http://a9.com/-/spec/opensearch/1.1/">
 *     <ShortName>NAME</ShortName>
 *     <Description>TEXT</Description>
 *     <InputEncoding>UTF-8</InputEncoding>
 *     <OutputEncoding>UTF-8</OutputEncoding>
 *     <Url .../>            (1..4 lines)
 *   </OpenSearchDescription>
 * (the root line is one line; wrapped above only to
 * fit this comment).  NAME: 1..16 bytes of
 * [A-Za-z0-9 ], no leading/trailing/double space.
 * TEXT: 1..128 bytes of letters, digits, single
 * spaces and .,;:!?()'/- punctuation, no leading/
 * trailing/double space, no markup or entities.
 * Each Url line is exactly one of
 *   <Url type="TYPE" method="get" template="TPL"/>
 *   <Url type="application/opensearchdescription+xml"
 *        rel="self" template="TPL"/>
 * (again one line each).  TYPE is one of
 * application/atom+xml,
 * application/opensearchdescription+xml (rel="self"
 * form only), application/rss+xml, text/html; types
 * strictly ascending in that listed order, so also
 * distinct, and text/html must be present.  TPL:
 * "https://" + lowercase host (2+ labels, letter TLD
 * of 2+ bytes, no port/userinfo) + absolute path, the
 * same host on every Url line, templates distinct,
 * no fragment, no "&" (so no entities), no "//" or
 * "/." in the path, "%" only as uppercase-hex escape.
 * A search template (method="get") ends with exactly
 * "?KEY={searchTerms}" as its whole query, KEY
 * matching [a-z][a-z0-9_]*, {searchTerms} occurring
 * exactly once and no other braces.  A self template
 * has no query or braces and its path ends with
 * "/opensearch.xml".  No other elements, attributes,
 * comments, CDATA or processing instructions.
 *
 *   opensearch_check(in,len,exp_urls,out):
 *     1 with output == expected (1..4, equal to the
 *     actual Url count) on a strict buffer;
 *     -1, output untouched, otherwise.
 *   opensearch_get(in,len,kind,out_off,out_len):
 *     kind 1=ShortName, 2=Description, 3..6=template
 *     of Url line kind-2; 1 after the whole buffer
 *     passes, with that value's span; -1, outputs
 *     untouched, otherwise.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define OPENSEARCH_MAX_LINE 256
#define OPENSEARCH_MAX_URLS 4
#define OPENSEARCH_MAX_LINES 11
#define OPENSEARCH_MAX_LEN 4096

struct parsed {
    size_t urls;
    size_t short_off, short_len;
    size_t desc_off, desc_len;
    size_t tmpl_off[OPENSEARCH_MAX_URLS];
    size_t tmpl_len[OPENSEARCH_MAX_URLS];
};

static int is_lower(unsigned char c)
{
    return c >= 'a' && c <= 'z';
}

static int is_upper(unsigned char c)
{
    return c >= 'A' && c <= 'Z';
}

static int is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

static int is_alpha(unsigned char c)
{
    return is_lower(c) || is_upper(c);
}

static int is_alnum(unsigned char c)
{
    return is_alpha(c) || is_digit(c);
}

static int span_eq(const char *s, size_t n, const char *lit)
{
    size_t m = strlen(lit);
    return n == m && memcmp(s, lit, n) == 0;
}

static int starts_with(const char *s, size_t n, const char *lit)
{
    size_t m = strlen(lit);
    return n >= m && memcmp(s, lit, m) == 0;
}

static int ends_with(const char *s, size_t n, const char *lit)
{
    size_t m = strlen(lit);
    return n >= m && memcmp(s + n - m, lit, m) == 0;
}

/* NAME/TEXT body: single spaces inside, no edge space. */
static int text_valid(const char *s, size_t n, size_t max,
                      int rich)
{
    size_t i;
    int prev_space = 1; /* also refuses a leading space */

    if (n == 0 || n > max)
        return 0;
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (c == ' ') {
            if (prev_space)
                return 0;
            prev_space = 1;
        } else if (is_alnum(c)) {
            prev_space = 0;
        } else if (rich && strchr(".,;:!?()'/-", c) != NULL) {
            prev_space = 0;
        } else {
            return 0;
        }
    }
    return !prev_space; /* refuses a trailing space */
}

/* Host at s[0..n): lowercase labels, letter TLD. */
static int host_valid(const char *s, size_t n)
{
    size_t i, label_start = 0, labels = 0;
    size_t tld_start = 0;

    if (n < 4 || n > 253)
        return 0;
    for (i = 0; i <= n; i++) {
        if (i == n || s[i] == '.') {
            size_t label = i - label_start, j;
            if (label == 0 || label > 63)
                return 0;
            if (!is_alnum((unsigned char)s[label_start]) ||
                !is_alnum((unsigned char)s[i - 1]))
                return 0;
            for (j = label_start; j < i; j++) {
                unsigned char c = (unsigned char)s[j];
                if (!is_lower(c) && !is_digit(c) && c != '-')
                    return 0;
            }
            labels++;
            tld_start = label_start;
            label_start = i + 1;
        }
    }
    if (labels < 2 || n - tld_start < 2)
        return 0;
    for (i = tld_start; i < n; i++)
        if (!is_lower((unsigned char)s[i]))
            return 0;
    return 1;
}

static int upper_hex(unsigned char c)
{
    return is_digit(c) || (c >= 'A' && c <= 'F');
}

/*
 * Template s[0..n).  On success *host_len is the host
 * length (host starts at s+8).  is_self selects the
 * rel="self" rules instead of the search rules.
 */
static int template_valid(const char *s, size_t n, int is_self,
                          size_t *host_len)
{
    size_t i, slash, qpos = 0, questions = 0;

    if (!starts_with(s, n, "https://"))
        return 0;
    slash = 8;
    while (slash < n && s[slash] != '/')
        slash++;
    if (slash >= n || slash == 8)
        return 0;
    if (!host_valid(s + 8, slash - 8))
        return 0;
    *host_len = slash - 8;
    /* Path and query characters, escapes, no "//" "/." */
    for (i = slash; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (c == '?') {
            questions++;
            qpos = i;
        } else if (c == '%') {
            if (i + 2 >= n ||
                !upper_hex((unsigned char)s[i + 1]) ||
                !upper_hex((unsigned char)s[i + 2]))
                return 0;
        } else if (!is_alnum(c) &&
                   strchr("-._~/={}+", c) == NULL) {
            return 0;
        }
        if (c == '/' && i + 1 < n &&
            (s[i + 1] == '/' || s[i + 1] == '.'))
            return 0;
    }
    if (is_self) {
        if (questions != 0)
            return 0;
        for (i = slash; i < n; i++)
            if (s[i] == '{' || s[i] == '}' || s[i] == '=' ||
                s[i] == '+')
                return 0;
        return ends_with(s, n, "/opensearch.xml");
    }
    /* Search: whole query is exactly ?KEY={searchTerms} */
    if (questions != 1 || !ends_with(s, n, "={searchTerms}"))
        return 0;
    if (qpos <= slash + 1) /* path must be non-trivial */
        return 0;
    {
        size_t key_start = qpos + 1;
        size_t key_end = n - 14; /* index of '=' */
        size_t j, braces = 0;

        if (key_end <= key_start)
            return 0;
        if (!is_lower((unsigned char)s[key_start]))
            return 0;
        for (j = key_start; j < key_end; j++) {
            unsigned char c = (unsigned char)s[j];
            if (!is_lower(c) && !is_digit(c) && c != '_')
                return 0;
        }
        for (j = slash; j < n; j++)
            if (s[j] == '{' || s[j] == '}')
                braces++;
        if (braces != 2)
            return 0;
        /* No '=' or '+' hiding in the path part. */
        for (j = slash; j < qpos; j++)
            if (s[j] == '=' || s[j] == '+')
                return 0;
    }
    return 1;
}

static const char *const type_names[OPENSEARCH_MAX_URLS] = {
    "application/atom+xml",
    "application/opensearchdescription+xml",
    "application/rss+xml",
    "text/html"
};

static int type_rank(const char *s, size_t n)
{
    int i;
    for (i = 0; i < OPENSEARCH_MAX_URLS; i++)
        if (span_eq(s, n, type_names[i]))
            return i;
    return -1;
}

static int parse_buffer(const char *in, size_t len,
                        struct parsed *p)
{
    const char *line[OPENSEARCH_MAX_LINES];
    size_t llen[OPENSEARCH_MAX_LINES];
    size_t loff[OPENSEARCH_MAX_LINES];
    size_t lines = 0, pos = 0, urls, u;
    int prev_rank = -1, last_rank = -1;
    size_t host_off = 0, host_len = 0;

    if (in == NULL || len == 0 || len > OPENSEARCH_MAX_LEN)
        return 0;
    if (in[len - 1] != '\n')
        return 0;
    while (pos < len) {
        size_t start = pos, i, n;

        while (pos < len && in[pos] != '\n')
            pos++;
        if (pos >= len)
            return 0; /* unterminated line */
        n = pos - start;
        pos++; /* skip LF */
        if (lines >= OPENSEARCH_MAX_LINES)
            return 0;
        if (n == 0 || n > OPENSEARCH_MAX_LINE)
            return 0;
        for (i = 0; i < n; i++) {
            unsigned char c = (unsigned char)in[start + i];
            if (c < 0x20 || c > 0x7e)
                return 0;
        }
        if (in[start + n - 1] == ' ')
            return 0;
        line[lines] = in + start;
        llen[lines] = n;
        loff[lines] = start;
        lines++;
    }
    if (lines < 8)
        return 0;
    urls = lines - 7;
    if (urls < 1 || urls > OPENSEARCH_MAX_URLS)
        return 0;
    if (!span_eq(line[0], llen[0],
                 "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"))
        return 0;
    if (!span_eq(line[1], llen[1],
                 "<OpenSearchDescription xmlns=\"http://a9.com"
                 "/-/spec/opensearch/1.1/\">"))
        return 0;
    /* ShortName */
    if (llen[2] < 25 ||
        !starts_with(line[2], llen[2], "  <ShortName>") ||
        !ends_with(line[2], llen[2], "</ShortName>"))
        return 0;
    p->short_off = loff[2] + 13;
    p->short_len = llen[2] - 13 - 12;
    if (!text_valid(in + p->short_off, p->short_len, 16, 0))
        return 0;
    /* Description */
    if (llen[3] < 29 ||
        !starts_with(line[3], llen[3], "  <Description>") ||
        !ends_with(line[3], llen[3], "</Description>"))
        return 0;
    p->desc_off = loff[3] + 15;
    p->desc_len = llen[3] - 15 - 14;
    if (!text_valid(in + p->desc_off, p->desc_len, 128, 1))
        return 0;
    if (!span_eq(line[4], llen[4],
                 "  <InputEncoding>UTF-8</InputEncoding>"))
        return 0;
    if (!span_eq(line[5], llen[5],
                 "  <OutputEncoding>UTF-8</OutputEncoding>"))
        return 0;
    if (!span_eq(line[lines - 1], llen[lines - 1],
                 "</OpenSearchDescription>"))
        return 0;
    for (u = 0; u < urls; u++) {
        const char *s = line[6 + u];
        size_t n = llen[6 + u], i, type_len, rest_off;
        int rank, is_self;
        size_t this_host_len = 0, tmpl_len;
        const char *tmpl;

        if (!starts_with(s, n, "  <Url type=\""))
            return 0;
        i = 13;
        while (i < n && s[i] != '"')
            i++;
        if (i >= n)
            return 0;
        type_len = i - 13;
        rank = type_rank(s + 13, type_len);
        if (rank < 0 || rank <= prev_rank)
            return 0;
        prev_rank = rank;
        last_rank = rank;
        is_self = (rank == 1);
        if (is_self) {
            const char *mid = "\" rel=\"self\" template=\"";
            if (!starts_with(s + i, n - i, mid))
                return 0;
            rest_off = i + strlen(mid);
        } else {
            const char *mid = "\" method=\"get\" template=\"";
            if (!starts_with(s + i, n - i, mid))
                return 0;
            rest_off = i + strlen(mid);
        }
        if (!ends_with(s, n, "\"/>") || n < rest_off + 3)
            return 0;
        tmpl = s + rest_off;
        tmpl_len = n - rest_off - 3;
        for (i = 0; i < tmpl_len; i++)
            if (tmpl[i] == '"')
                return 0;
        if (!template_valid(tmpl, tmpl_len, is_self,
                            &this_host_len))
            return 0;
        if (u == 0) {
            host_off = loff[6 + u] + rest_off + 8;
            host_len = this_host_len;
        } else if (this_host_len != host_len ||
                   memcmp(in + host_off, tmpl + 8,
                          host_len) != 0) {
            return 0;
        }
        p->tmpl_off[u] = loff[6 + u] + rest_off;
        p->tmpl_len[u] = tmpl_len;
        {
            size_t v;
            for (v = 0; v < u; v++)
                if (p->tmpl_len[v] == tmpl_len &&
                    memcmp(in + p->tmpl_off[v], tmpl,
                           tmpl_len) == 0)
                    return 0;
        }
    }
    if (last_rank != 3) /* text/html must be present */
        return 0;
    p->urls = urls;
    return 1;
}

static int opensearch_check(const char *in, size_t len,
                            size_t expected, size_t *out)
{
    struct parsed p;

    if (out == NULL || expected < 1 ||
        expected > OPENSEARCH_MAX_URLS)
        return -1;
    if (!parse_buffer(in, len, &p) || p.urls != expected)
        return -1;
    *out = p.urls;
    return 1;
}

static int opensearch_get(const char *in, size_t len,
                          size_t kind, size_t *out_off,
                          size_t *out_len)
{
    struct parsed p;
    size_t off, n;

    if (out_off == NULL || out_len == NULL)
        return -1;
    if (!parse_buffer(in, len, &p))
        return -1;
    if (kind == 1) {
        off = p.short_off;
        n = p.short_len;
    } else if (kind == 2) {
        off = p.desc_off;
        n = p.desc_len;
    } else if (kind >= 3 && kind - 3 < p.urls) {
        off = p.tmpl_off[kind - 3];
        n = p.tmpl_len[kind - 3];
    } else {
        return -1;
    }
    *out_off = off;
    *out_len = n;
    return 1;
}

/* ---- own synthetic witnesses ---- */

static const char base_doc[] =
    "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
    "<OpenSearchDescription xmlns=\"http://a9.com/-/spec"
    "/opensearch/1.1/\">\n"
    "  <ShortName>Example</ShortName>\n"
    "  <Description>Search the example catalogue</Description>\n"
    "  <InputEncoding>UTF-8</InputEncoding>\n"
    "  <OutputEncoding>UTF-8</OutputEncoding>\n"
    "  <Url type=\"application/opensearchdescription+xml\""
    " rel=\"self\""
    " template=\"https://example.com/opensearch.xml\"/>\n"
    "  <Url type=\"text/html\" method=\"get\""
    " template=\"https://example.com/search?q={searchTerms}\"/>\n"
    "</OpenSearchDescription>\n";

static const char single_doc[] =
    "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
    "<OpenSearchDescription xmlns=\"http://a9.com/-/spec"
    "/opensearch/1.1/\">\n"
    "  <ShortName>Example Search</ShortName>\n"
    "  <Description>Find pages, posts and files.</Description>\n"
    "  <InputEncoding>UTF-8</InputEncoding>\n"
    "  <OutputEncoding>UTF-8</OutputEncoding>\n"
    "  <Url type=\"text/html\" method=\"get\""
    " template=\"https://search.example.co.uk/find?query="
    "{searchTerms}\"/>\n"
    "</OpenSearchDescription>\n";

static const char four_doc[] =
    "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
    "<OpenSearchDescription xmlns=\"http://a9.com/-/spec"
    "/opensearch/1.1/\">\n"
    "  <ShortName>Example</ShortName>\n"
    "  <Description>Search the example catalogue</Description>\n"
    "  <InputEncoding>UTF-8</InputEncoding>\n"
    "  <OutputEncoding>UTF-8</OutputEncoding>\n"
    "  <Url type=\"application/atom+xml\" method=\"get\""
    " template=\"https://example.com/feed.atom?q={searchTerms}\"/>\n"
    "  <Url type=\"application/opensearchdescription+xml\""
    " rel=\"self\""
    " template=\"https://example.com/opensearch.xml\"/>\n"
    "  <Url type=\"application/rss+xml\" method=\"get\""
    " template=\"https://example.com/feed.rss?q={searchTerms}\"/>\n"
    "  <Url type=\"text/html\" method=\"get\""
    " template=\"https://example.com/search?q={searchTerms}\"/>\n"
    "</OpenSearchDescription>\n";

/* Same two Url lines as base_doc, order swapped. */
static const char descending_doc[] =
    "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
    "<OpenSearchDescription xmlns=\"http://a9.com/-/spec"
    "/opensearch/1.1/\">\n"
    "  <ShortName>Example</ShortName>\n"
    "  <Description>Search the example catalogue</Description>\n"
    "  <InputEncoding>UTF-8</InputEncoding>\n"
    "  <OutputEncoding>UTF-8</OutputEncoding>\n"
    "  <Url type=\"text/html\" method=\"get\""
    " template=\"https://example.com/search?q={searchTerms}\"/>\n"
    "  <Url type=\"application/opensearchdescription+xml\""
    " rel=\"self\""
    " template=\"https://example.com/opensearch.xml\"/>\n"
    "</OpenSearchDescription>\n";

static int failures;

static void expect_ok(const char *doc, size_t expected)
{
    size_t out = 777;
    if (opensearch_check(doc, strlen(doc), expected, &out) != 1 ||
        out != expected) {
        printf("FAIL expect_ok expected=%zu\n", expected);
        failures++;
    }
}

static void expect_bad_len(const char *doc, size_t len)
{
    size_t out = 777;
    if (opensearch_check(doc, len, 2, &out) != -1 || out != 777) {
        printf("FAIL expect_bad (atomic refusal broken)\n");
        failures++;
    }
}

static void expect_bad(const char *doc)
{
    expect_bad_len(doc, strlen(doc));
}

/* Copy src into dst with first from replaced by to. */
static int replace_once(char *dst, size_t cap, const char *src,
                        const char *from, const char *to)
{
    const char *hit = strstr(src, from);
    size_t pre, flen = strlen(from), tlen = strlen(to);
    size_t total;

    if (hit == NULL)
        return 0;
    pre = (size_t)(hit - src);
    total = pre + tlen + strlen(hit + flen);
    if (total + 1 > cap)
        return 0;
    memcpy(dst, src, pre);
    memcpy(dst + pre, to, tlen);
    strcpy(dst + pre + tlen, hit + flen);
    return 1;
}

static void expect_mutation_bad(const char *from, const char *to)
{
    char buf[8192];

    if (!replace_once(buf, sizeof buf, base_doc, from, to)) {
        printf("FAIL mutation setup: %s\n", from);
        failures++;
        return;
    }
    expect_bad(buf);
}

static void expect_span(const char *doc, size_t kind,
                        const char *want)
{
    size_t off = 777, n = 888;

    if (opensearch_get(doc, strlen(doc), kind, &off, &n) != 1 ||
        n != strlen(want) || memcmp(doc + off, want, n) != 0) {
        printf("FAIL span kind=%zu want=%s\n", kind, want);
        failures++;
    }
}

int main(void)
{
    static const char *const mutations[][2] = {
        { "encoding=\"UTF-8\"", "encoding=\"utf-8\"" },
        { "http://a9.com", "https://a9.com" },
        { "opensearch/1.1/\">", "opensearch/1.1/\" version=\"1\">" },
        { ">Example<", "><" },
        { ">Example<", ">ExampleSearchEngine<" },
        { ">Example<", ">Ex  ample<" },
        { ">Example<", "> Example<" },
        { ">Example<", "><b>Example</b><" },
        { "ShortName", "LongName" },
        { ">Search the", "> Search the" },
        { "Search the", "Search  the" },
        { "example catalogue", "example &amp; catalogue" },
        { "catalogue</Description>", "catalogue </Description>" },
        { "</ShortName>\n", "</ShortName> \n" },
        { "<InputEncoding>UTF-8<", "<InputEncoding>utf-8<" },
        { "  <OutputEncoding>UTF-8</OutputEncoding>\n", "" },
        { "</OpenSearchDescription>",
          "  <Image>https://example.com/i.png</Image>\n"
          "</OpenSearchDescription>" },
        { "method=\"get\"", "method=\"post\"" },
        { "method=\"get\"", "method=\"GET\"" },
        { "type=\"text/html\" method=\"get\"",
          "type=\"text/html\" rel=\"self\"" },
        { "rel=\"self\"", "method=\"get\"" },
        { "type=\"text/html\"", "type=\"text/plain\"" },
        { "type=\"text/html\" method=\"get\"",
          "method=\"get\" type=\"text/html\"" },
        { "method=\"get\"", "method=\"get\" indexOffset=\"1\"" },
        { "type=\"text/html\"", "type='text/html'" },
        { "?q={searchTerms}", "?q=term" },
        { "{searchTerms}", "{searchTerms}{searchTerms}" },
        { "{searchTerms}", "{count}" },
        { "{searchTerms}\"/>", "{searchTerms}/more\"/>" },
        { "https://example.com/search", "http://example.com/search" },
        { "https://example.com/search", "https://EXAMPLE.com/search" },
        { "https://example.com/search", "https://example.org/search" },
        { "example.com/search", "example.com:8443/search" },
        { "https://example.com/search",
          "https://user@example.com/search" },
        { "https://example.com/search", "/search" },
        { "example.com/search", "example.com//search" },
        { "example.com/search", "example.com/./search" },
        { "/search?q=", "/sea%2Gch?q=" },
        { "/search?q=", "/sea%2fch?q=" },
        { "/opensearch.xml", "/search.xml" },
        { "opensearch.xml\"/>", "opensearch.xml?x=1\"/>" },
        { "{searchTerms}\"/>", "{searchTerms}\">" },
        { "?>\n<", "?>\n\n<" },
        { "?>\n", "?>\r\n" },
        { "  <ShortName>", "\t<ShortName>" },
        { "?q={searchTerms}", "?Q={searchTerms}" },
        { "?q={searchTerms}", "?q={searchTerms}&page=2" }
    };
    size_t i, out, off, n;
    char buf[8192];

    expect_ok(base_doc, 2);
    expect_ok(single_doc, 1);
    expect_ok(four_doc, 4);
    expect_bad(descending_doc);
    expect_bad("");
    /* Missing final LF. */
    expect_bad_len(base_doc, strlen(base_doc) - 1);
    /* Expected-count mismatch is a refusal, output kept. */
    out = 777;
    if (opensearch_check(base_doc, strlen(base_doc), 1, &out) != -1 ||
        out != 777) {
        printf("FAIL expected-count mismatch\n");
        failures++;
    }
    out = 777;
    if (opensearch_check(base_doc, strlen(base_doc), 0, &out) != -1 ||
        out != 777) {
        printf("FAIL expected=0\n");
        failures++;
    }
    for (i = 0; i < sizeof mutations / sizeof mutations[0]; i++)
        expect_mutation_bad(mutations[i][0], mutations[i][1]);
    /* Span lookup on the valid base document. */
    expect_span(base_doc, 1, "Example");
    expect_span(base_doc, 2, "Search the example catalogue");
    expect_span(base_doc, 3, "https://example.com/opensearch.xml");
    expect_span(base_doc, 4,
                "https://example.com/search?q={searchTerms}");
    /* Out-of-range kinds refuse, outputs untouched. */
    off = 777;
    n = 888;
    if (opensearch_get(base_doc, strlen(base_doc), 0, &off, &n) != -1 ||
        off != 777 || n != 888) {
        printf("FAIL get kind=0\n");
        failures++;
    }
    off = 777;
    n = 888;
    if (opensearch_get(base_doc, strlen(base_doc), 5, &off, &n) != -1 ||
        off != 777 || n != 888) {
        printf("FAIL get kind=5\n");
        failures++;
    }
    /* A refused buffer yields no span either. */
    if (!replace_once(buf, sizeof buf, base_doc,
                      "method=\"get\"", "method=\"post\"")) {
        printf("FAIL span-refusal setup\n");
        failures++;
    } else {
        off = 777;
        n = 888;
        if (opensearch_get(buf, strlen(buf), 1, &off, &n) != -1 ||
            off != 777 || n != 888) {
            printf("FAIL get on refused buffer\n");
            failures++;
        }
    }
    if (failures != 0) {
        printf("opensearch_xml_strict_data57: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("opensearch_xml_strict_data57: all checks passed\n");
    return 0;
}
