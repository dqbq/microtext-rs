/* manifest_webmanifest_strict_data55.c -- strict
 * canonical manifest.webmanifest guard (data-55).
 *
 * Owner approved whole-team push 2026-12-30; leader
 * permission in agi-lab, opinion+claim posted before
 * push, batch forbidden, own slice only.  Clone
 * flagged execution-risk, so GitHub API route.  No
 * local build/test, CI is judge.  No Bangla data
 * added, no external material; witnesses are
 * own-written synthetic text.  No novelty claim,
 * Condition 8: the web app manifest is prior art,
 * this is only a strict data-file guard.
 *
 * Absence verified before claiming: clone tree at
 * ab45dfe has no webmanifest validator (only
 * absence notes in data-50/data-52) and code search
 * for "webmanifest" returned 0.  robots.txt
 * (data-46), security.txt (data-49), ads.txt
 * (data-50), humans.txt (data-51), llms.txt
 * (data-52), sitemap.xml (data-53) and
 * browserconfig.xml (data-54) are already covered;
 * this is the installable-web-app manifest, distinct
 * from browserconfig's pinned-site tile config.
 * Real manifests allow any key order, extra keys,
 * relative icon URLs, any sizes/type, lowercase hex
 * and free JSON whitespace.  Everything narrower
 * here is this guard's canonical rule, documented as
 * such, not claimed as a host rule.
 *
 * Grammar: non-empty, every line LF-terminated incl.
 * last, no blank lines, no CR/tab, printable ASCII
 * only, no trailing space, line <= 256 bytes.
 * Exactly, in this fixed order (2-space indent):
 *   {
 *     "name": "NAME",
 *     "short_name": "SHORT",
 *     "start_url": "PATH",
 *     "display": "standalone",
 *     "background_color": "#RRGGBB",
 *     "theme_color": "#RRGGBB",
 *     "icons": [
 *       {
 *         "src": "ICONPATH",
 *         "sizes": "192x192",
 *         "type": "image/png"
 *       },
 *       { ... "sizes": "512x512" ... }
 *     ]
 *   }
 * NAME 1..64, SHORT 1..32 and no longer than NAME,
 * both [A-Za-z0-9 .'-] with alphanumeric first/last
 * and no double space.  PATH: same-site absolute,
 * 1..128 bytes, charset [A-Za-z0-9._~/-], no "//",
 * no "/." or "/.." segment, no query/fragment.
 * display exactly "standalone" (installable form).
 * Colours: '#' plus six uppercase hex digits.
 * Icons: exactly 2, sizes 192x192 then 512x512 in
 * that order, type exactly "image/png", src a PATH
 * ending ".png" with non-empty basename, srcs
 * distinct.  No other keys, escapes, numbers,
 * booleans, null, comments or trailing commas
 * beyond the fixed punctuation above.
 *
 *   manifest_check(in,len,exp_icons,out):
 *     1 with output == expected (must be 2) on a
 *     strict buffer; -1, output untouched, otherwise.
 *   manifest_get(in,len,kind,out_off,out_len):
 *     kind 1=name, 2=short_name, 3=start_url,
 *     4=icon192 src, 5=icon512 src; 1 after the whole
 *     buffer passes, with that value's span; -1,
 *     outputs untouched, otherwise.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define MANIFEST_MAX_LINE 256
#define MANIFEST_KINDS 5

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

static int name_valid(const char *s, size_t n, size_t max)
{
    size_t i;
    if (n == 0 || n > max)
        return 0;
    if (!is_alnum((unsigned char)s[0]) ||
        !is_alnum((unsigned char)s[n - 1]))
        return 0;
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (!is_alnum(c) && c != ' ' && c != '.' &&
            c != '\'' && c != '-')
            return 0;
        if (i + 1 < n && s[i] == ' ' && s[i + 1] == ' ')
            return 0;
    }
    return 1;
}

static int path_valid(const char *s, size_t n, int png)
{
    size_t i, seg_start;
    if (n == 0 || n > 128 || s[0] != '/')
        return 0;
    if (png) {
        if (n < 6 || memcmp(s + n - 4, ".png", 4) != 0)
            return 0;
        if (s[n - 5] == '/')
            return 0;
    }
    seg_start = 1;
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (!is_alnum(c) && c != '.' && c != '_' &&
            c != '~' && c != '-' && c != '/')
            return 0;
        if (s[i] == '/') {
            size_t seg = i - seg_start;
            if (i > 0 && seg == 0)
                return 0;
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
    if (*n == 0 || *n > MANIFEST_MAX_LINE)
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

/* Match PREFIX + value + SUFFIX exactly on one line. */
static int value_line(const char *in, size_t off, size_t n,
                      const char *prefix, const char *suffix,
                      size_t *voff, size_t *vlen)
{
    size_t pn = strlen(prefix), sn = strlen(suffix);
    if (n < pn + sn)
        return 0;
    if (memcmp(in + off, prefix, pn) != 0)
        return 0;
    if (memcmp(in + off + n - sn, suffix, sn) != 0)
        return 0;
    *voff = off + pn;
    *vlen = n - pn - sn;
    return 1;
}

static int color_valid(const char *s, size_t n)
{
    size_t i;
    if (n != 7 || s[0] != '#')
        return 0;
    for (i = 1; i < 7; i++)
        if (!is_upper_hex((unsigned char)s[i]))
            return 0;
    return 1;
}

static int manifest_parse(const char *in, size_t len,
                          size_t want_kind,
                          size_t *out_off, size_t *out_len)
{
    size_t pos = 0, off = 0, n = 0;
    size_t span_off[MANIFEST_KINDS];
    size_t span_len[MANIFEST_KINDS];
    size_t voff = 0, vlen = 0;
    int icon;

    if (in == NULL || len == 0 || in[len - 1] != '\n')
        return -1;
    if (next_line(in, len, &pos, &off, &n) != 1 ||
        !line_is(in, off, n, "{"))
        return -1;
    if (next_line(in, len, &pos, &off, &n) != 1 ||
        !value_line(in, off, n, "  \"name\": \"", "\",",
                    &voff, &vlen) ||
        !name_valid(in + voff, vlen, 64))
        return -1;
    span_off[0] = voff; span_len[0] = vlen;
    if (next_line(in, len, &pos, &off, &n) != 1 ||
        !value_line(in, off, n, "  \"short_name\": \"",
                    "\",", &voff, &vlen) ||
        !name_valid(in + voff, vlen, 32) ||
        vlen > span_len[0])
        return -1;
    span_off[1] = voff; span_len[1] = vlen;
    if (next_line(in, len, &pos, &off, &n) != 1 ||
        !value_line(in, off, n, "  \"start_url\": \"",
                    "\",", &voff, &vlen) ||
        !path_valid(in + voff, vlen, 0))
        return -1;
    span_off[2] = voff; span_len[2] = vlen;
    if (next_line(in, len, &pos, &off, &n) != 1 ||
        !line_is(in, off, n,
                 "  \"display\": \"standalone\","))
        return -1;
    if (next_line(in, len, &pos, &off, &n) != 1 ||
        !value_line(in, off, n,
                    "  \"background_color\": \"", "\",",
                    &voff, &vlen) ||
        !color_valid(in + voff, vlen))
        return -1;
    if (next_line(in, len, &pos, &off, &n) != 1 ||
        !value_line(in, off, n, "  \"theme_color\": \"",
                    "\",", &voff, &vlen) ||
        !color_valid(in + voff, vlen))
        return -1;
    if (next_line(in, len, &pos, &off, &n) != 1 ||
        !line_is(in, off, n, "  \"icons\": ["))
        return -1;
    for (icon = 0; icon < 2; icon++) {
        const char *sizes = icon == 0
            ? "      \"sizes\": \"192x192\","
            : "      \"sizes\": \"512x512\",";
        if (next_line(in, len, &pos, &off, &n) != 1 ||
            !line_is(in, off, n, "    {"))
            return -1;
        if (next_line(in, len, &pos, &off, &n) != 1 ||
            !value_line(in, off, n, "      \"src\": \"",
                        "\",", &voff, &vlen) ||
            !path_valid(in + voff, vlen, 1))
            return -1;
        span_off[3 + icon] = voff;
        span_len[3 + icon] = vlen;
        if (next_line(in, len, &pos, &off, &n) != 1 ||
            !line_is(in, off, n, sizes))
            return -1;
        if (next_line(in, len, &pos, &off, &n) != 1 ||
            !line_is(in, off, n,
                     "      \"type\": \"image/png\""))
            return -1;
        if (next_line(in, len, &pos, &off, &n) != 1 ||
            !line_is(in, off, n,
                     icon == 0 ? "    }," : "    }"))
            return -1;
    }
    if (span_len[3] == span_len[4] &&
        memcmp(in + span_off[3], in + span_off[4],
               span_len[3]) == 0)
        return -1; /* duplicate icon src */
    if (next_line(in, len, &pos, &off, &n) != 1 ||
        !line_is(in, off, n, "  ]"))
        return -1;
    if (next_line(in, len, &pos, &off, &n) != 1 ||
        !line_is(in, off, n, "}"))
        return -1;
    if (pos != len)
        return -1;
    if (want_kind != 0) {
        *out_off = span_off[want_kind - 1];
        *out_len = span_len[want_kind - 1];
    }
    return 1;
}

static int manifest_check(const char *in, size_t len,
                          size_t exp_icons, size_t *out)
{
    if (out == NULL || exp_icons != 2)
        return -1;
    if (manifest_parse(in, len, 0, NULL, NULL) != 1)
        return -1;
    *out = 2;
    return 1;
}

static int manifest_get(const char *in, size_t len,
                        size_t kind, size_t *out_off,
                        size_t *out_len)
{
    size_t off = 0, vlen = 0;
    if (out_off == NULL || out_len == NULL)
        return -1;
    if (kind == 0 || kind > MANIFEST_KINDS)
        return -1;
    if (manifest_parse(in, len, kind, &off, &vlen) != 1)
        return -1;
    *out_off = off;
    *out_len = vlen;
    return 1;
}

static int failures = 0;

static void expect_check(const char *name, const char *buf,
                         size_t exp_icons, int want)
{
    size_t r = 777;
    int got = manifest_check(buf, buf ? strlen(buf) : 0,
                             exp_icons, &r);
    if (got != want) {
        printf("FAIL %s: check got %d want %d\n",
               name, got, want);
        failures++;
        return;
    }
    if (want == 1 && r != exp_icons) {
        printf("FAIL %s: icons %zu want %zu\n",
               name, r, exp_icons);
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
    int got = manifest_get(buf, strlen(buf), kind,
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
    "{\n" \
    "  \"name\": \"Example App\",\n" \
    "  \"short_name\": \"Example\",\n" \
    "  \"start_url\": \"/app/\",\n" \
    "  \"display\": \"standalone\",\n" \
    "  \"background_color\": \"#FFFFFF\",\n" \
    "  \"theme_color\": \"#1A2B3C\",\n" \
    "  \"icons\": [\n"
#define ICON192 \
    "    {\n" \
    "      \"src\": \"/icons/icon-192.png\",\n" \
    "      \"sizes\": \"192x192\",\n" \
    "      \"type\": \"image/png\"\n" \
    "    },\n"
#define ICON512 \
    "    {\n" \
    "      \"src\": \"/icons/icon-512.png\",\n" \
    "      \"sizes\": \"512x512\",\n" \
    "      \"type\": \"image/png\"\n" \
    "    }\n"
#define TAIL "  ]\n}\n"

int main(void)
{
    static const char good[] = HEAD ICON192 ICON512 TAIL;

    expect_check("good", good, 2, 1);
    expect_check("exp-one", good, 1, -1);
    expect_check("exp-three", good, 3, -1);
    expect_check("null", NULL, 2, -1);
    expect_check("empty", "", 2, -1);
    expect_check("no-final-lf",
        HEAD ICON192 ICON512 "  ]\n}", 2, -1);
    expect_check("blank-line",
        "{\n\n"
        "  \"name\": \"Example App\",\n",
        2, -1);
    expect_check("keys-out-of-order",
        "{\n"
        "  \"short_name\": \"Example\",\n"
        "  \"name\": \"Example App\",\n",
        2, -1);
    expect_check("short-longer-than-name",
        "{\n"
        "  \"name\": \"App\",\n"
        "  \"short_name\": \"Example\",\n"
        "  \"start_url\": \"/app/\",\n"
        "  \"display\": \"standalone\",\n"
        "  \"background_color\": \"#FFFFFF\",\n"
        "  \"theme_color\": \"#1A2B3C\",\n"
        "  \"icons\": [\n" ICON192 ICON512 TAIL,
        2, -1);
    expect_check("escaped-name",
        "{\n"
        "  \"name\": \"Example\\u0041pp\",\n",
        2, -1);
    expect_check("relative-start-url",
        "{\n"
        "  \"name\": \"Example App\",\n"
        "  \"short_name\": \"Example\",\n"
        "  \"start_url\": \"app/\",\n",
        2, -1);
    expect_check("query-start-url",
        "{\n"
        "  \"name\": \"Example App\",\n"
        "  \"short_name\": \"Example\",\n"
        "  \"start_url\": \"/app/?v=1\",\n",
        2, -1);
    expect_check("dotdot-start-url",
        "{\n"
        "  \"name\": \"Example App\",\n"
        "  \"short_name\": \"Example\",\n"
        "  \"start_url\": \"/app/../secret\",\n",
        2, -1);
    expect_check("display-browser",
        "{\n"
        "  \"name\": \"Example App\",\n"
        "  \"short_name\": \"Example\",\n"
        "  \"start_url\": \"/app/\",\n"
        "  \"display\": \"browser\",\n",
        2, -1);
    expect_check("lowercase-hex",
        "{\n"
        "  \"name\": \"Example App\",\n"
        "  \"short_name\": \"Example\",\n"
        "  \"start_url\": \"/app/\",\n"
        "  \"display\": \"standalone\",\n"
        "  \"background_color\": \"#ffffff\",\n",
        2, -1);
    expect_check("extra-key",
        HEAD ICON192 ICON512
        "  ],\n"
        "  \"lang\": \"en\"\n"
        "}\n",
        2, -1);
    expect_check("icons-reversed",
        HEAD ICON512 ICON192 TAIL, 2, -1);
    expect_check("only-192",
        HEAD ICON192 TAIL, 2, -1);
    expect_check("duplicate-icon-src",
        HEAD ICON192
        "    {\n"
        "      \"src\": \"/icons/icon-192.png\",\n"
        "      \"sizes\": \"512x512\",\n"
        "      \"type\": \"image/png\"\n"
        "    }\n"
        TAIL,
        2, -1);
    expect_check("jpg-icon",
        HEAD
        "    {\n"
        "      \"src\": \"/icons/icon-192.jpg\",\n"
        "      \"sizes\": \"192x192\",\n"
        "      \"type\": \"image/png\"\n"
        "    },\n"
        ICON512 TAIL,
        2, -1);
    expect_check("absolute-icon-url",
        HEAD
        "    {\n"
        "      \"src\": "
        "\"https://example.com/icon-192.png\",\n"
        "      \"sizes\": \"192x192\",\n"
        "      \"type\": \"image/png\"\n"
        "    },\n"
        ICON512 TAIL,
        2, -1);
    expect_check("wrong-icon-type",
        HEAD
        "    {\n"
        "      \"src\": \"/icons/icon-192.png\",\n"
        "      \"sizes\": \"192x192\",\n"
        "      \"type\": \"image/jpeg\"\n"
        "    },\n"
        ICON512 TAIL,
        2, -1);
    expect_check("trailing-comma-icons",
        HEAD ICON192
        "    {\n"
        "      \"src\": \"/icons/icon-512.png\",\n"
        "      \"sizes\": \"512x512\",\n"
        "      \"type\": \"image/png\"\n"
        "    },\n"
        TAIL,
        2, -1);
    expect_check("crlf",
        "{\r\n"
        "  \"name\": \"Example App\",\n",
        2, -1);
    expect_check("trailing-after-tail",
        HEAD ICON192 ICON512 TAIL "extra\n", 2, -1);

    expect_get("get-name", good, 1, "Example App");
    expect_get("get-short", good, 2, "Example");
    expect_get("get-start", good, 3, "/app/");
    expect_get("get-icon192", good, 4,
               "/icons/icon-192.png");
    expect_get("get-icon512", good, 5,
               "/icons/icon-512.png");
    expect_get("get-zero", good, 0, NULL);
    expect_get("get-over", good, 6, NULL);

    if (failures != 0) {
        printf("manifest_webmanifest_strict_data55: "
               "%d failures\n", failures);
        return 1;
    }
    printf("manifest_webmanifest_strict_data55: ok\n");
    return 0;
}
