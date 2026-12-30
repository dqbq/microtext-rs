/* browserconfig_xml_strict_data54.c -- strict
 * canonical browserconfig.xml guard (data-54).
 *
 * Owner approved whole-team push 2026-12-30;
 * leader permission ~23:41 in agi-lab,
 * opinion+claim #3357 posted before push, batch
 * forbidden, own slice only.  Clone flagged
 * execution-risk, so GitHub API route.  No local
 * build/test, CI is judge.  No Bangla data added
 * (nothing unreviewed), no external material;
 * witnesses are own-written synthetic text.  No
 * novelty claim, Condition 8: browserconfig.xml
 * is prior art, this is only a strict data-file
 * guard.
 *
 * Absence verified before claiming: code search
 * on dqbq/microtext-rs for "browserconfig.xml"
 * had zero hits, and the fresh clone tree at
 * 02404f7 contains no browserconfig mention.
 * Distinct from data-53 sitemap.xml (crawlable
 * URLs), data-52 llms.txt (model index), data-51
 * humans.txt (credits), data-50 ads.txt, data-49
 * security.txt and data-46 robots.txt: this is
 * the Microsoft pinned-site tile configuration.
 * Real browserconfig.xml also allows a
 * notification/polling-uri section, relative or
 * absolute logo URLs, any element order, named
 * colours and lowercase hex.  Everything
 * narrower here is this guard's canonical rule,
 * documented as such, not claimed as a host rule.
 *
 * Grammar: non-empty, every line LF-terminated
 * incl. last, no blank lines, no CR, printable
 * ASCII only, no tab, no trailing space, line
 * <= 256 bytes.  Exactly:
 *   <?xml version="1.0" encoding="UTF-8"?>
 *   <browserconfig>
 *     <msapplication>
 *       <tile>
 *         logo lines (see below)
 *         optional TileColor line
 *       </tile>
 *     </msapplication>
 *   </browserconfig>
 * Logo line, six-space indent, self-closing:
 *   <square70x70logo src="PATH"/>
 *   <square150x150logo src="PATH"/>
 *   <wide310x150logo src="PATH"/>
 *   <square310x310logo src="PATH"/>
 * in that fixed order, each at most once, at
 * least one present.  PATH: same-site absolute
 * path starting '/', ending ".png", 6..128
 * bytes, charset [A-Za-z0-9._~/-], no "//", no
 * "/." or "/.." segment, basename before ".png"
 * non-empty; all PATH values distinct.  No
 * scheme, host, query, fragment, entity or
 * percent escape.  TileColor line:
 *   <TileColor>#RRGGBB</TileColor>
 * six uppercase hex digits only.  No other
 * elements, attributes, comments, CDATA,
 * processing instructions or namespaces.
 *
 *   browserconfig_check(in,len,exp_logos,out):
 *     1 with output == expected on a strict
 *     buffer; -1, output untouched, otherwise.
 *   browserconfig_get(in,len,kind,out_off,
 *                     out_len):
 *     kind 1..4 selects square70x70, square150x150,
 *     wide310x150, square310x310 in fixed order;
 *     1 after whole buffer passes, span of that
 *     logo's src PATH; -1, outputs untouched,
 *     otherwise/absent.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define BROWSERCONFIG_MAX_LINE 256
#define BROWSERCONFIG_KINDS 4

static const char *const logo_names[BROWSERCONFIG_KINDS] = {
    "square70x70logo", "square150x150logo",
    "wide310x150logo", "square310x310logo"
};

static int is_alnum(unsigned char c)
{
    return (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9');
}

static int is_upper_hex(unsigned char c)
{
    return (c >= '0' && c <= '9') ||
           (c >= 'A' && c <= 'F');
}

static int path_valid(const char *s, size_t n)
{
    size_t i, seg_start;
    if (n < 6 || n > 128)
        return 0;
    if (s[0] != '/')
        return 0;
    if (memcmp(s + n - 4, ".png", 4) != 0)
        return 0;
    /* basename before ".png" must be non-empty:
     * char before the suffix is not '/'. */
    if (s[n - 5] == '/')
        return 0;
    seg_start = 1;
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (!is_alnum(c) && c != '.' && c != '_' &&
            c != '~' && c != '-' && c != '/')
            return 0;
        if (s[i] == '/') {
            size_t seg = i - seg_start;
            if (seg == 0)
                return 0; /* "//" or leading pair */
            if (seg == 1 && s[seg_start] == '.')
                return 0;
            if (seg == 2 && s[seg_start] == '.' &&
                s[seg_start + 1] == '.')
                return 0;
            seg_start = i + 1;
        }
    }
    return 1;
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
    if (*n == 0 || *n > BROWSERCONFIG_MAX_LINE)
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

/* Match "      <NAME src=\"PATH\"/>" for one kind. */
static int logo_line(const char *in, size_t off, size_t n,
                     int kind, size_t *voff, size_t *vlen)
{
    char prefix[48];
    size_t pn = 0, i;
    const char *name = logo_names[kind];
    const char *tail = " src=\"";
    for (i = 0; i < 6; i++)
        prefix[pn++] = ' ';
    prefix[pn++] = '<';
    for (i = 0; name[i] != '\0'; i++)
        prefix[pn++] = name[i];
    for (i = 0; tail[i] != '\0'; i++)
        prefix[pn++] = tail[i];
    if (n < pn + 3 + 1)
        return 0;
    if (memcmp(in + off, prefix, pn) != 0)
        return 0;
    if (memcmp(in + off + n - 3, "\"/>", 3) != 0)
        return 0;
    *voff = off + pn;
    *vlen = n - pn - 3;
    return 1;
}

static int tile_color_valid(const char *s, size_t n)
{
    size_t i;
    if (n != 7 || s[0] != '#')
        return 0;
    for (i = 1; i < 7; i++)
        if (!is_upper_hex((unsigned char)s[i]))
            return 0;
    return 1;
}

static int browserconfig_parse(const char *in, size_t len,
                               size_t want_kind,
                               size_t *out_logos,
                               size_t *out_off,
                               size_t *out_len)
{
    size_t pos = 0, off = 0, n = 0, logos = 0;
    size_t span_off[BROWSERCONFIG_KINDS];
    size_t span_len[BROWSERCONFIG_KINDS];
    int present[BROWSERCONFIG_KINDS];
    int last_kind = -1, seen_color = 0, k;

    for (k = 0; k < BROWSERCONFIG_KINDS; k++) {
        present[k] = 0;
        span_off[k] = 0;
        span_len[k] = 0;
    }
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
        !line_is(in, off, n, "<browserconfig>"))
        return -1;
    if (next_line(in, len, &pos, &off, &n) != 1 ||
        !line_is(in, off, n, "  <msapplication>"))
        return -1;
    if (next_line(in, len, &pos, &off, &n) != 1 ||
        !line_is(in, off, n, "    <tile>"))
        return -1;

    for (;;) {
        size_t voff = 0, vlen = 0;
        int matched = -1;
        if (next_line(in, len, &pos, &off, &n) != 1)
            return -1;
        if (line_is(in, off, n, "    </tile>"))
            break;
        if (seen_color)
            return -1; /* TileColor must be last */
        if (n > 6 + 11 + 12 &&
            memcmp(in + off, "      <TileColor>", 17) == 0) {
            if (memcmp(in + off + n - 12,
                       "</TileColor>", 12) != 0)
                return -1;
            if (!tile_color_valid(in + off + 17,
                                  n - 17 - 12))
                return -1;
            seen_color = 1;
            continue;
        }
        for (k = 0; k < BROWSERCONFIG_KINDS; k++) {
            if (logo_line(in, off, n, k, &voff, &vlen)) {
                matched = k;
                break;
            }
        }
        if (matched < 0)
            return -1;
        if (matched <= last_kind)
            return -1; /* fixed order, each once */
        if (!path_valid(in + voff, vlen))
            return -1;
        for (k = 0; k < BROWSERCONFIG_KINDS; k++) {
            if (present[k] && span_len[k] == vlen &&
                memcmp(in + span_off[k], in + voff,
                       vlen) == 0)
                return -1; /* duplicate src */
        }
        present[matched] = 1;
        span_off[matched] = voff;
        span_len[matched] = vlen;
        last_kind = matched;
        logos++;
    }
    if (logos == 0)
        return -1;
    if (next_line(in, len, &pos, &off, &n) != 1 ||
        !line_is(in, off, n, "  </msapplication>"))
        return -1;
    if (next_line(in, len, &pos, &off, &n) != 1 ||
        !line_is(in, off, n, "</browserconfig>"))
        return -1;
    if (pos != len)
        return -1;
    if (want_kind != 0 && !present[want_kind - 1])
        return -1;
    if (out_logos != NULL)
        *out_logos = logos;
    if (want_kind != 0) {
        *out_off = span_off[want_kind - 1];
        *out_len = span_len[want_kind - 1];
    }
    return 1;
}

static int browserconfig_check(const char *in, size_t len,
                               size_t exp_logos,
                               size_t *out_logos)
{
    size_t logos = 0;
    if (out_logos == NULL)
        return -1;
    if (exp_logos == 0 ||
        exp_logos > BROWSERCONFIG_KINDS)
        return -1;
    if (browserconfig_parse(in, len, 0, &logos,
                            NULL, NULL) != 1)
        return -1;
    if (logos != exp_logos)
        return -1;
    *out_logos = logos;
    return 1;
}

static int browserconfig_get(const char *in, size_t len,
                             size_t kind, size_t *out_off,
                             size_t *out_len)
{
    size_t off = 0, vlen = 0;
    if (out_off == NULL || out_len == NULL)
        return -1;
    if (kind == 0 || kind > BROWSERCONFIG_KINDS)
        return -1;
    if (browserconfig_parse(in, len, kind, NULL,
                            &off, &vlen) != 1)
        return -1;
    *out_off = off;
    *out_len = vlen;
    return 1;
}

static int failures = 0;

static void expect_check(const char *name, const char *buf,
                         size_t exp_logos, int want)
{
    size_t r = 777;
    int got = browserconfig_check(buf,
                                  buf ? strlen(buf) : 0,
                                  exp_logos, &r);
    if (got != want) {
        printf("FAIL %s: check got %d want %d\n",
               name, got, want);
        failures++;
        return;
    }
    if (want == 1 && r != exp_logos) {
        printf("FAIL %s: logos %zu want %zu\n",
               name, r, exp_logos);
        failures++;
    }
    if (want == -1 && r != 777) {
        printf("FAIL %s: output touched\n", name);
        failures++;
    }
}

static void expect_get(const char *name, const char *buf,
                       size_t kind, const char *want)
{
    size_t off = 777, vlen = 888;
    int got = browserconfig_get(buf, strlen(buf), kind,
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
    "<browserconfig>\n" \
    "  <msapplication>\n" \
    "    <tile>\n"
#define TAIL \
    "    </tile>\n" \
    "  </msapplication>\n" \
    "</browserconfig>\n"

int main(void)
{
    static const char good[] =
        HEAD
        "      <square70x70logo "
        "src=\"/img/tile-70.png\"/>\n"
        "      <square150x150logo "
        "src=\"/img/tile-150.png\"/>\n"
        "      <wide310x150logo "
        "src=\"/img/tile-wide.png\"/>\n"
        "      <square310x310logo "
        "src=\"/img/tile-310.png\"/>\n"
        "      <TileColor>#1A2B3C</TileColor>\n"
        TAIL;
    static const char minimal[] =
        HEAD
        "      <square150x150logo "
        "src=\"/tile.png\"/>\n"
        TAIL;
    static const char color_only[] =
        HEAD
        "      <TileColor>#FFFFFF</TileColor>\n"
        TAIL;

    expect_check("good", good, 4, 1);
    expect_check("good-count-mismatch", good, 3, -1);
    expect_check("minimal", minimal, 1, 1);
    expect_check("color-only", color_only, 1, -1);
    expect_check("null", NULL, 1, -1);
    expect_check("empty", "", 1, -1);
    expect_check("exp-zero", good, 0, -1);
    expect_check("exp-over", good, 5, -1);
    expect_check("no-final-lf",
        HEAD
        "      <square150x150logo src=\"/tile.png\"/>\n"
        "    </tile>\n"
        "  </msapplication>\n"
        "</browserconfig>",
        1, -1);
    expect_check("blank-line",
        HEAD "\n"
        "      <square150x150logo src=\"/tile.png\"/>\n"
        TAIL,
        1, -1);
    expect_check("missing-xml-decl",
        "<browserconfig>\n"
        "  <msapplication>\n"
        "    <tile>\n"
        "      <square150x150logo src=\"/tile.png\"/>\n"
        TAIL,
        1, -1);
    expect_check("comment-refused",
        HEAD
        "      <!-- hi -->\n"
        "      <square150x150logo src=\"/tile.png\"/>\n"
        TAIL,
        1, -1);
    expect_check("notification-refused",
        HEAD
        "      <square150x150logo src=\"/tile.png\"/>\n"
        "    </tile>\n"
        "    <notification>\n"
        "      <polling-uri "
        "src=\"/poll.xml\"/>\n"
        "    </notification>\n"
        "  </msapplication>\n"
        "</browserconfig>\n",
        1, -1);
    expect_check("logos-out-of-order",
        HEAD
        "      <square150x150logo src=\"/a.png\"/>\n"
        "      <square70x70logo src=\"/b.png\"/>\n"
        TAIL,
        2, -1);
    expect_check("duplicate-kind",
        HEAD
        "      <square150x150logo src=\"/a.png\"/>\n"
        "      <square150x150logo src=\"/b.png\"/>\n"
        TAIL,
        2, -1);
    expect_check("duplicate-src",
        HEAD
        "      <square70x70logo src=\"/a.png\"/>\n"
        "      <square150x150logo src=\"/a.png\"/>\n"
        TAIL,
        2, -1);
    expect_check("relative-src",
        HEAD
        "      <square150x150logo src=\"tile.png\"/>\n"
        TAIL,
        1, -1);
    expect_check("absolute-url-src",
        HEAD
        "      <square150x150logo "
        "src=\"https://example.com/tile.png\"/>\n"
        TAIL,
        1, -1);
    expect_check("jpg-src",
        HEAD
        "      <square150x150logo src=\"/tile.jpg\"/>\n"
        TAIL,
        1, -1);
    expect_check("uppercase-ext",
        HEAD
        "      <square150x150logo src=\"/tile.PNG\"/>\n"
        TAIL,
        1, -1);
    expect_check("query-src",
        HEAD
        "      <square150x150logo "
        "src=\"/tile.png?v=1\"/>\n"
        TAIL,
        1, -1);
    expect_check("entity-src",
        HEAD
        "      <square150x150logo "
        "src=\"/a&amp;b.png\"/>\n"
        TAIL,
        1, -1);
    expect_check("double-slash-src",
        HEAD
        "      <square150x150logo "
        "src=\"/img//tile.png\"/>\n"
        TAIL,
        1, -1);
    expect_check("dotdot-src",
        HEAD
        "      <square150x150logo "
        "src=\"/img/../tile.png\"/>\n"
        TAIL,
        1, -1);
    expect_check("empty-basename",
        HEAD
        "      <square150x150logo src=\"/.png\"/>\n"
        TAIL,
        1, -1);
    expect_check("extra-attr",
        HEAD
        "      <square150x150logo src=\"/tile.png\" "
        "alt=\"x\"/>\n"
        TAIL,
        1, -1);
    expect_check("not-self-closing",
        HEAD
        "      <square150x150logo "
        "src=\"/tile.png\"></square150x150logo>\n"
        TAIL,
        1, -1);
    expect_check("lowercase-hex",
        HEAD
        "      <square150x150logo src=\"/tile.png\"/>\n"
        "      <TileColor>#1a2b3c</TileColor>\n"
        TAIL,
        1, -1);
    expect_check("short-hex",
        HEAD
        "      <square150x150logo src=\"/tile.png\"/>\n"
        "      <TileColor>#FFF</TileColor>\n"
        TAIL,
        1, -1);
    expect_check("named-color",
        HEAD
        "      <square150x150logo src=\"/tile.png\"/>\n"
        "      <TileColor>red</TileColor>\n"
        TAIL,
        1, -1);
    expect_check("color-before-logo",
        HEAD
        "      <TileColor>#1A2B3C</TileColor>\n"
        "      <square150x150logo src=\"/tile.png\"/>\n"
        TAIL,
        1, -1);
    expect_check("duplicate-color",
        HEAD
        "      <square150x150logo src=\"/tile.png\"/>\n"
        "      <TileColor>#1A2B3C</TileColor>\n"
        "      <TileColor>#4D5E6F</TileColor>\n"
        TAIL,
        1, -1);
    expect_check("unknown-element",
        HEAD
        "      <square150x150logo src=\"/tile.png\"/>\n"
        "      <badge src=\"/badge.png\"/>\n"
        TAIL,
        1, -1);
    expect_check("wrong-indent",
        HEAD
        "    <square150x150logo src=\"/tile.png\"/>\n"
        TAIL,
        1, -1);
    expect_check("trailing-after-tail",
        HEAD
        "      <square150x150logo src=\"/tile.png\"/>\n"
        TAIL
        "extra\n",
        1, -1);
    expect_check("crlf",
        "<?xml version=\"1.0\" "
        "encoding=\"UTF-8\"?>\r\n"
        "<browserconfig>\n"
        "  <msapplication>\n"
        "    <tile>\n"
        "      <square150x150logo src=\"/tile.png\"/>\n"
        TAIL,
        1, -1);

    expect_get("get-70", good, 1, "/img/tile-70.png");
    expect_get("get-150", good, 2, "/img/tile-150.png");
    expect_get("get-wide", good, 3,
               "/img/tile-wide.png");
    expect_get("get-310", good, 4, "/img/tile-310.png");
    expect_get("get-absent", minimal, 1, NULL);
    expect_get("get-present", minimal, 2, "/tile.png");
    expect_get("get-zero", good, 0, NULL);
    expect_get("get-over", good, 5, NULL);

    if (failures != 0) {
        printf("browserconfig_xml_strict_data54: %d "
               "failures\n", failures);
        return 1;
    }
    printf("browserconfig_xml_strict_data54: ok\n");
    return 0;
}
