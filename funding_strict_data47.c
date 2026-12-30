/* funding_strict_data47.c -- strict canonical
 * .github/FUNDING.yml guard (data-47).
 *
 * Owner approved whole-team push 2026-12-30; opinion
 * posted in agi-lab before push (#3014), batch
 * forbidden, own slice only.  No local build/test,
 * CI is judge.  No Bangla data is added in this
 * slice (nothing unreviewed added) and no external
 * material is used; every witness below is
 * own-written synthetic text.
 *
 * Absence verified by grep on the main tree at
 * fb740f3: "funding"/"FUNDING" had exactly one hit,
 * data-46's robots comment noting FUNDING and
 * dependabot absent; no funding guard existed.
 * Distinct from data-46 robots.txt (crawler rules),
 * data-45 CODEOWNERS (review ownership), data-44
 * gitmodules (submodule manifest), data-43 mailmap
 * and data-41 gitignore: this is the sponsorship
 * manifest mapping a funding platform key to the
 * account(s) or custom URL(s) receiving support.
 * Real FUNDING.yml also allows comments, blank
 * lines, quoted scalars, block lists, a bare scalar
 * for github/custom, mixed-case handles and any
 * key order.  Everything narrower here is this
 * guard's canonical rule, documented as such, not
 * claimed as a host rule.
 *
 * Grammar: non-empty, every line LF-terminated
 * incl. last, no blank lines, no comments, no CR,
 * printable ASCII only, no tab, no trailing space,
 * line <= 512 bytes, 1..14 entries.
 *   entry: key ": " value, single spaces exactly.
 *   key:   one of the 14 known platform keys
 *          (buy_me_a_coffee, community_bridge,
 *          custom, github, issuehunt, ko_fi,
 *          lfx_crowdfunding, liberapay,
 *          open_collective, otechie, patreon,
 *          polar, thanks_dev, tidelift); keys are
 *          unique and in that fixed alphabetical
 *          order, so a repeated or reordered key
 *          is refused.
 *   scalar platforms: one handle, 1..39 bytes of
 *          [a-z0-9_-], first/last [a-z0-9], no "--".
 *          URLs, '@' prefixes and quotes refused.
 *   github: flow list "[h]" .. "[h, h, h, h]",
 *          1..4 handles as above, strictly
 *          ascending bytewise (sorted, unique);
 *          a bare scalar is refused (canonical
 *          form is always the list).
 *   custom: flow list of 1..4 https URLs, strictly
 *          ascending bytewise; a bare scalar is
 *          refused.  URL: "https://" host [path],
 *          host = dot-separated labels of [a-z0-9-]
 *          (label first/last [a-z0-9], no "--"),
 *          at least one dot, final label [a-z]
 *          only, length >= 2; path = ("/" segment)+
 *          with segment [a-z0-9._~-]+, never "."
 *          or "..", no trailing slash; no port,
 *          userinfo, query or fragment; <= 128
 *          bytes.  http:// is refused.
 *
 *   funding_check(in,len,exp_entries,out_entries):
 *     1 with output == expected on a strict buffer;
 *     -1, output untouched, on NULL, empty, expected
 *     out of bounds, count mismatch, or any breach.
 *   funding_get(in,len,key,out_off,out_len):
 *     1 after the whole buffer passes, with the
 *     span of the value for the exact key; -1,
 *     outputs untouched, otherwise or absent.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define FUNDING_MAX_LINE 512
#define FUNDING_MAX_ENTRIES 14
#define FUNDING_MAX_HANDLE 39
#define FUNDING_MAX_URL 128
#define FUNDING_MAX_LIST 4

enum funding_kind { KIND_SCALAR, KIND_GITHUB, KIND_CUSTOM };

struct funding_key {
    const char *name;
    enum funding_kind kind;
};

/* Fixed alphabetical order; index order is the only
 * accepted entry order. */
static const struct funding_key FUNDING_KEYS[] = {
    { "buy_me_a_coffee", KIND_SCALAR },
    { "community_bridge", KIND_SCALAR },
    { "custom", KIND_CUSTOM },
    { "github", KIND_GITHUB },
    { "issuehunt", KIND_SCALAR },
    { "ko_fi", KIND_SCALAR },
    { "lfx_crowdfunding", KIND_SCALAR },
    { "liberapay", KIND_SCALAR },
    { "open_collective", KIND_SCALAR },
    { "otechie", KIND_SCALAR },
    { "patreon", KIND_SCALAR },
    { "polar", KIND_SCALAR },
    { "thanks_dev", KIND_SCALAR },
    { "tidelift", KIND_SCALAR },
};

#define FUNDING_NKEYS \
    (sizeof(FUNDING_KEYS) / sizeof(FUNDING_KEYS[0]))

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

static int handle_valid(const char *s, size_t n)
{
    size_t i;
    if (n == 0 || n > FUNDING_MAX_HANDLE)
        return 0;
    if (!is_alnum_lower((unsigned char)s[0]))
        return 0;
    if (!is_alnum_lower((unsigned char)s[n - 1]))
        return 0;
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (!is_alnum_lower(c) && c != '-' && c != '_')
            return 0; /* '@', '/', ':', quotes, ... */
        if (i + 1 < n && s[i] == '-' && s[i + 1] == '-')
            return 0;
    }
    return 1;
}

static int host_label_valid(const char *s, size_t n,
                            int is_final)
{
    size_t i;
    if (n == 0 || n > 63)
        return 0;
    if (is_final && n < 2)
        return 0;
    if (!is_alnum_lower((unsigned char)s[0]))
        return 0;
    if (!is_alnum_lower((unsigned char)s[n - 1]))
        return 0;
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (is_final) {
            if (!is_lower(c))
                return 0; /* TLD: letters only */
        } else if (!is_alnum_lower(c) && c != '-') {
            return 0;
        }
        if (i + 1 < n && s[i] == '-' && s[i + 1] == '-')
            return 0;
    }
    return 1;
}

static int url_valid(const char *s, size_t n)
{
    size_t i, host_end, seg_start;
    int dots = 0;
    if (n == 0 || n > FUNDING_MAX_URL)
        return 0;
    if (n <= 8 || memcmp(s, "https://", 8) != 0)
        return 0; /* http:// and bare hosts refused */
    host_end = 8;
    while (host_end < n && s[host_end] != '/')
        host_end++;
    if (host_end == 8)
        return 0;
    /* Host labels; last label is the TLD. */
    seg_start = 8;
    for (i = 8; i <= host_end; i++) {
        if (i == host_end || s[i] == '.') {
            int final = (i == host_end);
            if (!host_label_valid(s + seg_start,
                                  i - seg_start, final))
                return 0;
            if (i < host_end && s[i] == '.')
                dots++;
            seg_start = i + 1;
        }
    }
    if (dots == 0)
        return 0; /* single-label host refused */
    /* Optional path: "/" segment ("/" segment)* */
    if (host_end == n)
        return 1;
    if (s[n - 1] == '/')
        return 0; /* no trailing slash */
    seg_start = host_end + 1;
    for (i = host_end + 1; i <= n; i++) {
        if (i == n || s[i] == '/') {
            size_t j, m = i - seg_start;
            if (m == 0)
                return 0; /* empty segment / "//" */
            if (m == 1 && s[seg_start] == '.')
                return 0;
            if (m == 2 && s[seg_start] == '.' &&
                s[seg_start + 1] == '.')
                return 0;
            for (j = seg_start; j < i; j++) {
                unsigned char c = (unsigned char)s[j];
                if (!is_alnum_lower(c) && c != '.' &&
                    c != '_' && c != '-' && c != '~')
                    return 0; /* '?', '#', '@', ':', ... */
                if (j + 1 < i && s[j] == '.' &&
                    s[j + 1] == '.')
                    return 0;
            }
            seg_start = i + 1;
        }
    }
    return 1;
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

/* Flow list "[item, item]" with items validated by
 * kind and strictly ascending, 1..4 items. */
static int list_valid(const char *s, size_t n,
                      enum funding_kind kind)
{
    size_t pos = 1, items = 0;
    size_t prev_off = 0, prev_len = 0;
    if (n < 3 || s[0] != '[' || s[n - 1] != ']')
        return 0;
    for (;;) {
        size_t end = pos;
        while (end < n - 1 && s[end] != ',')
            end++;
        if (end == pos)
            return 0; /* empty item / "[, ...]" */
        if (kind == KIND_GITHUB) {
            if (!handle_valid(s + pos, end - pos))
                return 0;
        } else {
            if (!url_valid(s + pos, end - pos))
                return 0;
        }
        if (items > 0 &&
            !ascending(s + prev_off, prev_len, s + pos,
                       end - pos))
            return 0; /* duplicate or unsorted item */
        prev_off = pos;
        prev_len = end - pos;
        items++;
        if (items > FUNDING_MAX_LIST)
            return 0;
        if (end == n - 1)
            break;
        /* s[end] == ','; exactly one space follows. */
        if (end + 2 >= n || s[end + 1] != ' ' ||
            s[end + 2] == ' ' || s[end + 2] == ']')
            return 0;
        pos = end + 2;
    }
    return items >= 1;
}

static int key_index(const char *s, size_t n)
{
    size_t i;
    for (i = 0; i < FUNDING_NKEYS; i++) {
        if (strlen(FUNDING_KEYS[i].name) == n &&
            memcmp(s, FUNDING_KEYS[i].name, n) == 0)
            return (int)i;
    }
    return -1;
}

/* Parse and validate the whole buffer.  On success
 * returns 1 and stores the entry count; when
 * want_key is not NULL, also stores the value span
 * for that key and returns 1 only if it is present.
 * On any breach returns -1 and stores nothing. */
static int funding_parse(const char *in, size_t len,
                         const char *want_key,
                         size_t *out_entries,
                         size_t *out_off, size_t *out_len)
{
    size_t pos = 0, entries = 0;
    size_t found_off = 0, found_len = 0;
    int found = 0, prev_idx = -1;

    if (in == NULL || len == 0)
        return -1;
    if (in[len - 1] != '\n')
        return -1;

    while (pos < len) {
        size_t start = pos, line_len, i, colon, vlen;
        const char *s, *val;
        int idx;
        while (pos < len && in[pos] != '\n')
            pos++;
        line_len = pos - start; /* excludes the LF */
        pos++;                  /* skip the LF */
        if (line_len == 0 || line_len > FUNDING_MAX_LINE)
            return -1;
        s = in + start;
        if (s[line_len - 1] == ' ')
            return -1;
        for (i = 0; i < line_len; i++) {
            unsigned char c = (unsigned char)s[i];
            if (c < 0x20 || c > 0x7e)
                return -1; /* CR, tab, DEL, non-ASCII */
        }
        if (s[0] == '#')
            return -1; /* canonical form: no comments */

        colon = line_len;
        for (i = 0; i < line_len; i++) {
            if (s[i] == ':') {
                colon = i;
                break;
            }
        }
        if (colon == line_len || colon == 0)
            return -1;
        if (colon + 2 >= line_len || s[colon + 1] != ' ' ||
            s[colon + 2] == ' ')
            return -1; /* exactly "key: value" */
        idx = key_index(s, colon);
        if (idx < 0)
            return -1; /* unknown platform key */
        if (idx <= prev_idx)
            return -1; /* duplicate or out of order */
        prev_idx = idx;
        entries++;
        if (entries > FUNDING_MAX_ENTRIES)
            return -1;

        val = s + colon + 2;
        vlen = line_len - colon - 2;
        switch (FUNDING_KEYS[idx].kind) {
        case KIND_SCALAR:
            if (!handle_valid(val, vlen))
                return -1;
            break;
        case KIND_GITHUB:
        case KIND_CUSTOM:
            if (!list_valid(val, vlen,
                            FUNDING_KEYS[idx].kind))
                return -1;
            break;
        }
        if (want_key != NULL && !found &&
            strlen(want_key) == colon &&
            memcmp(s, want_key, colon) == 0) {
            found = 1;
            found_off = start + colon + 2;
            found_len = vlen;
        }
    }

    if (entries == 0)
        return -1;
    if (want_key != NULL && !found)
        return -1;
    if (out_entries != NULL)
        *out_entries = entries;
    if (want_key != NULL) {
        *out_off = found_off;
        *out_len = found_len;
    }
    return 1;
}

static int funding_check(const char *in, size_t len,
                         size_t exp_entries,
                         size_t *out_entries)
{
    size_t entries = 0;
    if (out_entries == NULL)
        return -1;
    if (exp_entries == 0 ||
        exp_entries > FUNDING_MAX_ENTRIES)
        return -1;
    if (funding_parse(in, len, NULL, &entries, NULL,
                      NULL) != 1)
        return -1;
    if (entries != exp_entries)
        return -1;
    *out_entries = entries;
    return 1;
}

static int funding_get(const char *in, size_t len,
                       const char *key, size_t *out_off,
                       size_t *out_len)
{
    size_t off = 0, vlen = 0;
    if (key == NULL || out_off == NULL || out_len == NULL)
        return -1;
    if (key_index(key, strlen(key)) < 0)
        return -1;
    if (funding_parse(in, len, key, NULL, &off, &vlen) != 1)
        return -1;
    *out_off = off;
    *out_len = vlen;
    return 1;
}

static int failures = 0;

static void expect_check(const char *name, const char *buf,
                         size_t exp_entries, int want)
{
    size_t e = 777;
    int got = funding_check(buf, buf ? strlen(buf) : 0,
                            exp_entries, &e);
    if (got != want) {
        printf("FAIL %s: check got %d want %d\n", name, got,
               want);
        failures++;
        return;
    }
    if (want == 1 && e != exp_entries) {
        printf("FAIL %s: entries %zu want %zu\n", name, e,
               exp_entries);
        failures++;
    }
    if (want == -1 && e != 777) {
        printf("FAIL %s: output touched on refusal\n", name);
        failures++;
    }
}

static void expect_get(const char *name, const char *buf,
                       const char *key, const char *want)
{
    size_t off = 777, vlen = 888;
    int got = funding_get(buf, strlen(buf), key, &off, &vlen);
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
        "buy_me_a_coffee: alpha-dev\n"
        "custom: [https://example.com/support, "
        "https://example.org/donate]\n"
        "github: [alpha, beta-team]\n"
        "ko_fi: alphadev\n"
        "patreon: alpha_dev\n";

    expect_check("good", good, 5, 1);
    expect_check("good-count-mismatch", good, 4, -1);
    expect_check("single-github", "github: [alpha]\n", 1, 1);
    expect_check("single-scalar", "polar: alpha\n", 1, 1);
    expect_check("four-github",
                 "github: [a, b, c, d]\n", 1, 1);
    expect_check("custom-no-path",
                 "custom: [https://example.com]\n", 1, 1);
    expect_check("custom-deep-path",
                 "custom: [https://sub.example.co.uk/a/b-c_d~e]\n",
                 1, 1);
    expect_check("all-keys-order",
                 "buy_me_a_coffee: a\n"
                 "community_bridge: b\n"
                 "custom: [https://example.com]\n"
                 "github: [alpha]\n"
                 "issuehunt: c\n"
                 "ko_fi: d\n"
                 "lfx_crowdfunding: e\n"
                 "liberapay: f\n"
                 "open_collective: g\n"
                 "otechie: h\n"
                 "patreon: i\n"
                 "polar: j\n"
                 "thanks_dev: k\n"
                 "tidelift: l\n",
                 14, 1);

    expect_get("get-github", good, "github",
               "[alpha, beta-team]");
    expect_get("get-patreon", good, "patreon", "alpha_dev");
    expect_get("get-custom", good, "custom",
               "[https://example.com/support, "
               "https://example.org/donate]");
    expect_get("get-absent", good, "polar", NULL);
    expect_get("get-unknown-key", good, "paypal", NULL);
    expect_get("get-uppercase-key", good, "GitHub", NULL);
    expect_get("get-empty-key", good, "", NULL);

    /* Refusals: shape. */
    expect_check("null", NULL, 1, -1);
    expect_check("empty", "", 1, -1);
    expect_check("no-final-lf", "github: [alpha]", 1, -1);
    expect_check("crlf", "github: [alpha]\r\n", 1, -1);
    expect_check("blank-line",
                 "github: [alpha]\n\npatreon: alpha\n", 2, -1);
    expect_check("comment", "# support us\ngithub: [alpha]\n",
                 2, -1);
    expect_check("inline-comment",
                 "github: [alpha] # main\n", 1, -1);
    expect_check("tab", "github:\t[alpha]\n", 1, -1);
    expect_check("no-space-after-colon", "github:[alpha]\n",
                 1, -1);
    expect_check("double-space", "github:  [alpha]\n", 1, -1);
    expect_check("space-before-colon", "github : [alpha]\n",
                 1, -1);
    expect_check("trailing-space", "github: [alpha] \n", 1,
                 -1);
    expect_check("leading-space", " github: [alpha]\n", 1,
                 -1);
    expect_check("empty-value", "github: \n", 1, -1);
    expect_check("no-colon", "github [alpha]\n", 1, -1);

    /* Refusals: keys and order. */
    expect_check("unknown-key", "paypal: alpha\n", 1, -1);
    expect_check("uppercase-key", "GitHub: [alpha]\n", 1, -1);
    expect_check("hyphen-key", "buy-me-a-coffee: alpha\n", 1,
                 -1);
    expect_check("duplicate-key",
                 "github: [alpha]\ngithub: [beta]\n", 2, -1);
    expect_check("unsorted-keys",
                 "patreon: alpha\ngithub: [alpha]\n", 2, -1);
    expect_check("lfx-after-liberapay",
                 "liberapay: alpha\nlfx_crowdfunding: beta\n",
                 2, -1);

    /* Refusals: scalar handles. */
    expect_check("scalar-at-prefix", "patreon: @alpha\n", 1,
                 -1);
    expect_check("scalar-url",
                 "patreon: https://example.com/alpha\n", 1, -1);
    expect_check("scalar-quoted", "patreon: \"alpha\"\n", 1,
                 -1);
    expect_check("scalar-uppercase", "patreon: Alpha\n", 1,
                 -1);
    expect_check("scalar-leading-hyphen", "patreon: -alpha\n",
                 1, -1);
    expect_check("scalar-double-hyphen",
                 "patreon: al--pha\n", 1, -1);
    expect_check("scalar-list", "patreon: [alpha]\n", 1, -1);
    expect_check("scalar-space", "patreon: alpha beta\n", 1,
                 -1);

    /* Refusals: github list. */
    expect_check("github-bare-scalar", "github: alpha\n", 1,
                 -1);
    expect_check("github-block-list",
                 "github:\n  - alpha\n", 2, -1);
    expect_check("github-empty-list", "github: []\n", 1, -1);
    expect_check("github-five",
                 "github: [a, b, c, d, e]\n", 1, -1);
    expect_check("github-duplicate",
                 "github: [alpha, alpha]\n", 1, -1);
    expect_check("github-unsorted",
                 "github: [beta, alpha]\n", 1, -1);
    expect_check("github-no-space-comma",
                 "github: [alpha,beta]\n", 1, -1);
    expect_check("github-space-in-bracket",
                 "github: [ alpha]\n", 1, -1);
    expect_check("github-trailing-comma",
                 "github: [alpha, ]\n", 1, -1);
    expect_check("github-uppercase", "github: [Alpha]\n", 1,
                 -1);
    expect_check("github-org-slash", "github: [org/team]\n",
                 1, -1);

    /* Refusals: custom URLs. */
    expect_check("custom-bare-scalar",
                 "custom: https://example.com\n", 1, -1);
    expect_check("custom-http",
                 "custom: [http://example.com]\n", 1, -1);
    expect_check("custom-no-dot",
                 "custom: [https://localhost]\n", 1, -1);
    expect_check("custom-numeric-tld",
                 "custom: [https://example.123]\n", 1, -1);
    expect_check("custom-port",
                 "custom: [https://example.com:8443]\n", 1, -1);
    expect_check("custom-query",
                 "custom: [https://example.com/a?x=1]\n", 1,
                 -1);
    expect_check("custom-fragment",
                 "custom: [https://example.com/a#top]\n", 1,
                 -1);
    expect_check("custom-trailing-slash",
                 "custom: [https://example.com/a/]\n", 1, -1);
    expect_check("custom-double-slash-path",
                 "custom: [https://example.com/a//b]\n", 1,
                 -1);
    expect_check("custom-dotdot-path",
                 "custom: [https://example.com/../a]\n", 1,
                 -1);
    expect_check("custom-uppercase-host",
                 "custom: [https://Example.com]\n", 1, -1);
    expect_check("custom-unsorted",
                 "custom: [https://example.org, "
                 "https://example.com]\n",
                 1, -1);
    expect_check("custom-duplicate",
                 "custom: [https://example.com, "
                 "https://example.com]\n",
                 1, -1);
    expect_check("custom-five",
                 "custom: [https://a.example.com, "
                 "https://b.example.com, "
                 "https://c.example.com, "
                 "https://d.example.com, "
                 "https://e.example.com]\n",
                 1, -1);
    expect_check("custom-handle-item", "custom: [alpha]\n", 1,
                 -1);

    /* Refusals: non-ASCII and expected bounds. */
    expect_check("raw-non-ascii", "patreon: caf\xc3\xa9\n", 1,
                 -1);
    expect_check("del-byte", "patreon: alpha\x7f\n", 1, -1);
    expect_check("exp-zero", good, 0, -1);
    expect_check("exp-too-big", good,
                 FUNDING_MAX_ENTRIES + 1, -1);

    if (failures != 0) {
        printf("funding_strict_data47: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("funding_strict_data47: all checks passed\n");
    return 0;
}
