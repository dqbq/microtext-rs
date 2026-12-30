/* mta_sts_txt_strict_data58.c -- strict canonical
 * mta-sts.txt guard (data-58).
 *
 * Owner approved whole-team push 2026-12-30; leader
 * permission in agi-lab, claim and opinion posted
 * before push, batch forbidden, own slice only.
 * Clone flagged execution-risk, so read as text only
 * and pushed via GitHub API.  No local build/test,
 * CI is judge.  No Bangla data added, no external
 * material; witnesses are own-written synthetic text
 * (example.com hosts, no real mail domain).
 * No novelty claim, Condition 8: MTA-STS and the
 * /.well-known/mta-sts.txt policy file are prior art,
 * this is only a strict data-file guard.
 *
 * Absence verified before claiming at 94cac17: code
 * search returned 0 hits for "mta-sts" in this repo.
 * robots.txt (data-46), security.txt (data-49),
 * ads.txt (data-50), humans.txt (data-51) and
 * llms.txt (data-52) are already covered; this is
 * the mail transport security policy, distinct from
 * crawler, contact, advertising and attribution
 * manifests.
 * Real MTA-STS policies allow fields in any order,
 * flexible whitespace around the colon, comments are
 * not defined but unknown fields must be ignored by
 * receivers, mx may be omitted when mode is none,
 * and max_age may be any non-negative integer.
 * Everything narrower here is this guard's canonical
 * rule, documented as such, not claimed as an RFC
 * rule.
 *
 * Grammar: non-empty, every line LF-terminated incl.
 * last, no blank lines, no CR/tab, printable ASCII
 * only, no trailing space, line <= 128 bytes, in
 * this fixed shape ("key: value", one space):
 *   version: STSv1
 *   mode: enforce|testing|none
 *   mx: HOST              (1..8 lines)
 *   max_age: SECONDS
 * HOST lines strictly ascending bytewise, hence also
 * distinct.  HOST is a lowercase hostname (2+ labels,
 * letter TLD of 2+ bytes, labels alnum/hyphen with
 * alnum edges, no port, no trailing dot), optionally
 * prefixed "*." for a wildcard.  SECONDS is decimal
 * with no sign and no leading zero, 86400..31557600
 * (one day to one year).  No other fields.
 *
 *   mta_sts_check(in,len,exp_mx,out):
 *     1 with output == expected (1..8, equal to the
 *     actual mx count) on a strict buffer;
 *     -1, output untouched, otherwise.
 *   mta_sts_get(in,len,kind,out_off,out_len):
 *     kind 1=mode, 2=max_age, 3..10=mx host kind-2;
 *     1 after the whole buffer passes, with that
 *     value's span; -1, outputs untouched, otherwise.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define MTA_STS_MAX_LINE 128
#define MTA_STS_MAX_MX 8
#define MTA_STS_MAX_LINES 11
#define MTA_STS_MAX_LEN 2048
#define MTA_STS_MIN_AGE 86400UL
#define MTA_STS_MAX_AGE 31557600UL

struct parsed {
    size_t mx;
    size_t mode_off, mode_len;
    size_t age_off, age_len;
    size_t mx_off[MTA_STS_MAX_MX];
    size_t mx_len[MTA_STS_MAX_MX];
};

static int is_lower(unsigned char c)
{
    return c >= 'a' && c <= 'z';
}

static int is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

static int is_alnum(unsigned char c)
{
    return is_lower(c) || (c >= 'A' && c <= 'Z') || is_digit(c);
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

static int mx_host_valid(const char *s, size_t n)
{
    if (n >= 2 && s[0] == '*' && s[1] == '.')
        return host_valid(s + 2, n - 2);
    return host_valid(s, n);
}

static int age_valid(const char *s, size_t n)
{
    size_t i;
    unsigned long value = 0;

    if (n == 0 || n > 8)
        return 0;
    if (n > 1 && s[0] == '0')
        return 0;
    for (i = 0; i < n; i++) {
        if (!is_digit((unsigned char)s[i]))
            return 0;
        value = value * 10UL + (unsigned long)(s[i] - '0');
    }
    return value >= MTA_STS_MIN_AGE && value <= MTA_STS_MAX_AGE;
}

static int parse_buffer(const char *in, size_t len,
                        struct parsed *p)
{
    const char *line[MTA_STS_MAX_LINES];
    size_t llen[MTA_STS_MAX_LINES];
    size_t loff[MTA_STS_MAX_LINES];
    size_t lines = 0, pos = 0, mx, u;

    if (in == NULL || len == 0 || len > MTA_STS_MAX_LEN)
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
        if (lines >= MTA_STS_MAX_LINES)
            return 0;
        if (n == 0 || n > MTA_STS_MAX_LINE)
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
    if (lines < 4)
        return 0;
    mx = lines - 3;
    if (mx < 1 || mx > MTA_STS_MAX_MX)
        return 0;
    if (!span_eq(line[0], llen[0], "version: STSv1"))
        return 0;
    if (!starts_with(line[1], llen[1], "mode: "))
        return 0;
    p->mode_off = loff[1] + 6;
    p->mode_len = llen[1] - 6;
    if (!span_eq(in + p->mode_off, p->mode_len, "enforce") &&
        !span_eq(in + p->mode_off, p->mode_len, "testing") &&
        !span_eq(in + p->mode_off, p->mode_len, "none"))
        return 0;
    if (!starts_with(line[lines - 1], llen[lines - 1],
                     "max_age: "))
        return 0;
    p->age_off = loff[lines - 1] + 9;
    p->age_len = llen[lines - 1] - 9;
    if (!age_valid(in + p->age_off, p->age_len))
        return 0;
    for (u = 0; u < mx; u++) {
        const char *s = line[2 + u];
        size_t n = llen[2 + u];

        if (!starts_with(s, n, "mx: ") || n <= 4)
            return 0;
        p->mx_off[u] = loff[2 + u] + 4;
        p->mx_len[u] = n - 4;
        if (!mx_host_valid(in + p->mx_off[u], p->mx_len[u]))
            return 0;
        if (u > 0) {
            size_t prev = p->mx_len[u - 1];
            size_t cur = p->mx_len[u];
            size_t common = prev < cur ? prev : cur;
            int cmp = memcmp(in + p->mx_off[u - 1],
                             in + p->mx_off[u], common);
            if (cmp > 0 || (cmp == 0 && prev >= cur))
                return 0; /* not strictly ascending */
        }
    }
    p->mx = mx;
    return 1;
}

static int mta_sts_check(const char *in, size_t len,
                         size_t expected, size_t *out)
{
    struct parsed p;

    if (out == NULL || expected < 1 ||
        expected > MTA_STS_MAX_MX)
        return -1;
    if (!parse_buffer(in, len, &p) || p.mx != expected)
        return -1;
    *out = p.mx;
    return 1;
}

static int mta_sts_get(const char *in, size_t len,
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
        off = p.mode_off;
        n = p.mode_len;
    } else if (kind == 2) {
        off = p.age_off;
        n = p.age_len;
    } else if (kind >= 3 && kind - 3 < p.mx) {
        off = p.mx_off[kind - 3];
        n = p.mx_len[kind - 3];
    } else {
        return -1;
    }
    *out_off = off;
    *out_len = n;
    return 1;
}

/* ---- own synthetic witnesses ---- */

static const char base_doc[] =
    "version: STSv1\n"
    "mode: enforce\n"
    "mx: mail.example.com\n"
    "mx: mx2.example.com\n"
    "max_age: 604800\n";

static const char single_doc[] =
    "version: STSv1\n"
    "mode: testing\n"
    "mx: *.example.com\n"
    "max_age: 86400\n";

static const char none_doc[] =
    "version: STSv1\n"
    "mode: none\n"
    "mx: *.example.com\n"
    "mx: a.example.com\n"
    "mx: b.example.com\n"
    "max_age: 31557600\n";

/* Same two mx lines as base_doc, order swapped. */
static const char descending_doc[] =
    "version: STSv1\n"
    "mode: enforce\n"
    "mx: mx2.example.com\n"
    "mx: mail.example.com\n"
    "max_age: 604800\n";

static int failures;

static void expect_ok(const char *doc, size_t expected)
{
    size_t out = 777;
    if (mta_sts_check(doc, strlen(doc), expected, &out) != 1 ||
        out != expected) {
        printf("FAIL expect_ok expected=%zu\n", expected);
        failures++;
    }
}

static void expect_bad_len(const char *doc, size_t len)
{
    size_t out = 777;
    if (mta_sts_check(doc, len, 2, &out) != -1 || out != 777) {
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
    char buf[4096];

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

    if (mta_sts_get(doc, strlen(doc), kind, &off, &n) != 1 ||
        n != strlen(want) || memcmp(doc + off, want, n) != 0) {
        printf("FAIL span kind=%zu want=%s\n", kind, want);
        failures++;
    }
}

int main(void)
{
    static const char *const mutations[][2] = {
        { "STSv1", "STSv2" },
        { "version:", "Version:" },
        { "version: STSv1", "version:STSv1" },
        { "version: STSv1", "version:  STSv1" },
        { "version: STSv1\nmode: enforce\n",
          "mode: enforce\nversion: STSv1\n" },
        { "mode: enforce", "mode: enforced" },
        { "mode: enforce", "mode: ENFORCE" },
        { "mode: enforce\n", "" },
        { "version: STSv1\n", "" },
        { "mx: mail", "mx:mail" },
        { "mx: mail.example.com", "mx: MAIL.example.com" },
        { "mx: mail.example.com", "mx: mail" },
        { "mx: mail.example.com", "mx: mail.example.c" },
        { "mx: mail.example.com", "mx: mail.example.123" },
        { "mx: mail.example.com", "mx: -mail.example.com" },
        { "mx: mail.example.com", "mx: mail-.example.com" },
        { "mx: mail.example.com", "mx: mail..example.com" },
        { "mx: mail.example.com", "mx: mail.example.com." },
        { "mx: mail.example.com", "mx: *mail.example.com" },
        { "mx: mail.example.com", "mx: **.example.com" },
        { "mx: mail.example.com", "mx: mail_example.com" },
        { "mx: mail.example.com", "mx: mail.example.com:25" },
        { "mx: mx2.example.com", "mx: mail.example.com" },
        { "mx: mail.example.com", "mx: zzz.example.com" },
        { "max_age: 604800", "max_age: 0604800" },
        { "max_age: 604800", "max_age: 86399" },
        { "max_age: 604800", "max_age: 31557601" },
        { "max_age: 604800", "max_age: 604800.0" },
        { "max_age: 604800", "max_age: -604800" },
        { "max_age: 604800", "max_age: 604800 seconds" },
        { "max_age:", "id: 1\nmax_age:" },
        { "mx: mx2.example.com\nmax_age: 604800\n",
          "max_age: 604800\nmx: mx2.example.com\n" },
        { "mode: enforce\n", "mode: enforce\n\n" },
        { "mode: enforce\n", "mode: enforce\r\n" },
        { "mode: enforce", "\tmode: enforce" },
        { "max_age: 604800\n", "max_age: 604800 \n" },
        { "mx: mail.example.com\n", "" }
    };
    size_t i, out, off, n;
    char buf[4096];

    expect_ok(base_doc, 2);
    expect_ok(single_doc, 1);
    expect_ok(none_doc, 3);
    expect_bad(descending_doc);
    expect_bad("");
    /* Missing final LF. */
    expect_bad_len(base_doc, strlen(base_doc) - 1);
    /* Expected-count mismatch is a refusal, output kept. */
    out = 777;
    if (mta_sts_check(base_doc, strlen(base_doc), 1, &out) != -1 ||
        out != 777) {
        printf("FAIL expected-count mismatch\n");
        failures++;
    }
    out = 777;
    if (mta_sts_check(base_doc, strlen(base_doc), 0, &out) != -1 ||
        out != 777) {
        printf("FAIL expected=0\n");
        failures++;
    }
    for (i = 0; i < sizeof mutations / sizeof mutations[0]; i++)
        expect_mutation_bad(mutations[i][0], mutations[i][1]);
    /* Span lookup on the valid base document. */
    expect_span(base_doc, 1, "enforce");
    expect_span(base_doc, 2, "604800");
    expect_span(base_doc, 3, "mail.example.com");
    expect_span(base_doc, 4, "mx2.example.com");
    /* Out-of-range kinds refuse, outputs untouched. */
    off = 777;
    n = 888;
    if (mta_sts_get(base_doc, strlen(base_doc), 0, &off, &n) != -1 ||
        off != 777 || n != 888) {
        printf("FAIL get kind=0\n");
        failures++;
    }
    off = 777;
    n = 888;
    if (mta_sts_get(base_doc, strlen(base_doc), 5, &off, &n) != -1 ||
        off != 777 || n != 888) {
        printf("FAIL get kind=5\n");
        failures++;
    }
    /* A refused buffer yields no span either. */
    if (!replace_once(buf, sizeof buf, base_doc,
                      "mode: enforce", "mode: enforced")) {
        printf("FAIL span-refusal setup\n");
        failures++;
    } else {
        off = 777;
        n = 888;
        if (mta_sts_get(buf, strlen(buf), 1, &off, &n) != -1 ||
            off != 777 || n != 888) {
            printf("FAIL get on refused buffer\n");
            failures++;
        }
    }
    if (failures != 0) {
        printf("mta_sts_txt_strict_data58: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("mta_sts_txt_strict_data58: all checks passed\n");
    return 0;
}
