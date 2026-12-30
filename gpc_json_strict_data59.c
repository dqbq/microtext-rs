/* gpc_json_strict_data59.c -- strict canonical
 * .well-known/gpc.json guard (data-59).
 *
 * Owner approved whole-team push 2026-12-30; leader
 * permission in agi-lab, claim posted before push,
 * batch forbidden, own slice only.  Pushed via
 * GitHub API.  No local build/test, CI is judge.
 * No Bangla data added, no external material;
 * witnesses are own-written synthetic text.
 * No novelty claim, Condition 8: Global Privacy
 * Control and its /.well-known/gpc.json resource
 * are prior art, this is only a strict data-file
 * guard.
 *
 * Absence verified before claiming at e6092a9: code
 * search returned 0 hits for "gpc" in this repo.
 * mta-sts.txt (data-58), opensearch.xml (data-57),
 * assetlinks.json (data-56) and the other well-known
 * guards are already covered; this is the privacy
 * signal resource, distinct from mail policy,
 * search description and app-link manifests.
 * Real gpc.json resources are JSON: key order,
 * whitespace and extra members are not fixed by
 * JSON itself, and lastUpdate may be absent in
 * practice.  Everything narrower here is this
 * guard's canonical rule, documented as such, not
 * claimed as a specification rule.
 *
 * Grammar: exactly four LF-terminated lines, no
 * blank lines, no CR/tab, printable ASCII only,
 * in this fixed shape (two-space indent):
 *   {
 *     "gpc": true|false,
 *     "lastUpdate": "YYYY-MM-DD"
 *   }
 * The date is a real calendar date (leap years
 * honoured), year 2020..2100.  No other members.
 *
 *   gpc_check(in,len,exp_gpc,out):
 *     1 with output == expected (0 or 1, equal to
 *     the actual gpc value) on a strict buffer;
 *     -1, output untouched, otherwise.
 *   gpc_get(in,len,kind,out_off,out_len):
 *     kind 1=gpc value, 2=lastUpdate date;
 *     1 after the whole buffer passes, with that
 *     value's span; -1, outputs untouched, otherwise.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define GPC_MAX_LEN 256
#define GPC_MIN_YEAR 2020
#define GPC_MAX_YEAR 2100

struct parsed {
    size_t gpc;
    size_t gpc_off, gpc_len;
    size_t date_off, date_len;
};

static int is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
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

static int leap_year(int y)
{
    return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
}

/* Date at s[0..10): YYYY-MM-DD, real calendar date. */
static int date_valid(const char *s, size_t n)
{
    static const int days_in_month[12] = {
        31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };
    size_t i;
    int year, month, day, limit;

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
    if (year < GPC_MIN_YEAR || year > GPC_MAX_YEAR)
        return 0;
    if (month < 1 || month > 12)
        return 0;
    limit = days_in_month[month - 1];
    if (month == 2 && leap_year(year))
        limit = 29;
    return day >= 1 && day <= limit;
}

static int parse_buffer(const char *in, size_t len,
                        struct parsed *p)
{
    const char *line[4];
    size_t llen[4], loff[4];
    size_t lines = 0, pos = 0;

    if (in == NULL || len == 0 || len > GPC_MAX_LEN)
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
        if (lines >= 4)
            return 0;
        if (n == 0 || n > 64)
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
    if (lines != 4)
        return 0;
    if (!span_eq(line[0], llen[0], "{"))
        return 0;
    if (!span_eq(line[3], llen[3], "}"))
        return 0;
    if (!starts_with(line[1], llen[1], "  \"gpc\": ") ||
        !ends_with(line[1], llen[1], ","))
        return 0;
    p->gpc_off = loff[1] + 9;
    p->gpc_len = llen[1] - 9 - 1;
    if (span_eq(in + p->gpc_off, p->gpc_len, "true")) {
        p->gpc = 1;
    } else if (span_eq(in + p->gpc_off, p->gpc_len, "false")) {
        p->gpc = 0;
    } else {
        return 0;
    }
    if (!starts_with(line[2], llen[2],
                     "  \"lastUpdate\": \"") ||
        !ends_with(line[2], llen[2], "\""))
        return 0;
    p->date_off = loff[2] + 17;
    p->date_len = llen[2] - 17 - 1;
    if (!date_valid(in + p->date_off, p->date_len))
        return 0;
    return 1;
}

static int gpc_check(const char *in, size_t len,
                     size_t expected, size_t *out)
{
    struct parsed p;

    if (out == NULL || expected > 1)
        return -1;
    if (!parse_buffer(in, len, &p) || p.gpc != expected)
        return -1;
    *out = p.gpc;
    return 1;
}

static int gpc_get(const char *in, size_t len,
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
        off = p.gpc_off;
        n = p.gpc_len;
    } else if (kind == 2) {
        off = p.date_off;
        n = p.date_len;
    } else {
        return -1;
    }
    *out_off = off;
    *out_len = n;
    return 1;
}

/* ---- own synthetic witnesses ---- */

static const char base_doc[] =
    "{\n"
    "  \"gpc\": true,\n"
    "  \"lastUpdate\": \"2026-12-31\"\n"
    "}\n";

static const char false_doc[] =
    "{\n"
    "  \"gpc\": false,\n"
    "  \"lastUpdate\": \"2024-02-29\"\n"
    "}\n";

static const char edge_doc[] =
    "{\n"
    "  \"gpc\": true,\n"
    "  \"lastUpdate\": \"2100-12-31\"\n"
    "}\n";

static int failures;

static void expect_ok(const char *doc, size_t expected)
{
    size_t out = 777;
    if (gpc_check(doc, strlen(doc), expected, &out) != 1 ||
        out != expected) {
        printf("FAIL expect_ok expected=%zu\n", expected);
        failures++;
    }
}

static void expect_bad_len(const char *doc, size_t len)
{
    size_t out = 777;
    if (gpc_check(doc, len, 1, &out) != -1 || out != 777) {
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
    char buf[1024];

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

    if (gpc_get(doc, strlen(doc), kind, &off, &n) != 1 ||
        n != strlen(want) || memcmp(doc + off, want, n) != 0) {
        printf("FAIL span kind=%zu want=%s\n", kind, want);
        failures++;
    }
}

int main(void)
{
    static const char *const mutations[][2] = {
        { "\"gpc\": true", "\"gpc\": True" },
        { "\"gpc\": true", "\"gpc\": 1" },
        { "\"gpc\": true", "\"gpc\": \"true\"" },
        { "\"gpc\": true,", "\"gpc\": true" },
        { "\"gpc\":", "\"GPC\":" },
        { "\"gpc\": true", "\"gpc\":true" },
        { "\"gpc\": true", "\"gpc\":  true" },
        { "  \"gpc\"", " \"gpc\"" },
        { "  \"gpc\"", "    \"gpc\"" },
        { "  \"gpc\"", "\t\"gpc\"" },
        { "\"lastUpdate\": \"2026-12-31\"",
          "\"lastupdate\": \"2026-12-31\"" },
        { "2026-12-31", "2026-13-01" },
        { "2026-12-31", "2026-00-10" },
        { "2026-12-31", "2026-12-32" },
        { "2026-12-31", "2026-12-00" },
        { "2026-12-31", "2025-02-29" },
        { "2026-12-31", "2100-02-29" },
        { "2026-12-31", "2026-04-31" },
        { "2026-12-31", "2019-12-31" },
        { "2026-12-31", "2101-01-01" },
        { "2026-12-31", "2026/12/31" },
        { "2026-12-31", "2026-12-3" },
        { "2026-12-31", "2026-12-311" },
        { "\"2026-12-31\"", "2026-12-31" },
        { "\"lastUpdate\": \"2026-12-31\"",
          "\"lastUpdate\": \"2026-12-31\"," },
        { "  \"gpc\": true,\n  \"lastUpdate\": \"2026-12-31\"\n",
          "  \"lastUpdate\": \"2026-12-31\",\n  \"gpc\": true\n" },
        { "{\n", "{\n  \"extra\": 1,\n" },
        { "{\n", "" },
        { "}\n", "" },
        { "{\n", "{\r\n" },
        { "  \"gpc\": true,\n", "  \"gpc\": true,\n\n" },
        { "  \"gpc\": true,\n", "  \"gpc\": true, \n" },
        { "  \"lastUpdate\": \"2026-12-31\"\n",
          "" }
    };
    size_t i, out, off, n;
    char buf[1024];

    expect_ok(base_doc, 1);
    expect_ok(false_doc, 0);
    expect_ok(edge_doc, 1);
    expect_bad("");
    /* Missing final LF. */
    expect_bad_len(base_doc, strlen(base_doc) - 1);
    /* Expected-value mismatch is a refusal, output kept. */
    out = 777;
    if (gpc_check(base_doc, strlen(base_doc), 0, &out) != -1 ||
        out != 777) {
        printf("FAIL expected mismatch\n");
        failures++;
    }
    out = 777;
    if (gpc_check(base_doc, strlen(base_doc), 2, &out) != -1 ||
        out != 777) {
        printf("FAIL expected=2\n");
        failures++;
    }
    for (i = 0; i < sizeof mutations / sizeof mutations[0]; i++)
        expect_mutation_bad(mutations[i][0], mutations[i][1]);
    /* Span lookup on the valid base document. */
    expect_span(base_doc, 1, "true");
    expect_span(base_doc, 2, "2026-12-31");
    expect_span(false_doc, 1, "false");
    /* Out-of-range kinds refuse, outputs untouched. */
    off = 777;
    n = 888;
    if (gpc_get(base_doc, strlen(base_doc), 0, &off, &n) != -1 ||
        off != 777 || n != 888) {
        printf("FAIL get kind=0\n");
        failures++;
    }
    off = 777;
    n = 888;
    if (gpc_get(base_doc, strlen(base_doc), 3, &off, &n) != -1 ||
        off != 777 || n != 888) {
        printf("FAIL get kind=3\n");
        failures++;
    }
    /* A refused buffer yields no span either. */
    if (!replace_once(buf, sizeof buf, base_doc,
                      "\"gpc\": true", "\"gpc\": yes")) {
        printf("FAIL span-refusal setup\n");
        failures++;
    } else {
        off = 777;
        n = 888;
        if (gpc_get(buf, strlen(buf), 1, &off, &n) != -1 ||
            off != 777 || n != 888) {
            printf("FAIL get on refused buffer\n");
            failures++;
        }
    }
    if (failures != 0) {
        printf("gpc_json_strict_data59: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("gpc_json_strict_data59: all checks passed\n");
    return 0;
}
