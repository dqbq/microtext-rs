/* ads_txt_strict_data50.c -- strict canonical
 * ads.txt guard (data-50).
 *
 * Owner approved whole-team push 2026-12-30; opinion
 * and claim posted in agi-lab before coding (leader
 * permission #3133), batch forbidden, own slice only.
 * No local build/test, CI is judge.  No Bangla data
 * is added in this slice (nothing unreviewed) and no
 * external material is used; every witness below is
 * own-written synthetic text.
 *
 * Absence verified by grep on the main tree at
 * dc7e0e8: "ads.txt", "humans.txt", "app-ads" and
 * "webmanifest" had zero hits in every file, so no
 * ads.txt guard existed.  Distinct from data-49
 * security.txt (disclosure contacts), data-48
 * CITATION.cff (citation manifest), data-47
 * FUNDING.yml (sponsorship) and data-46 robots.txt
 * (crawler rules): this is the authorised-sellers
 * file naming which advertising systems may sell a
 * site's inventory, and under which account.  Real
 * ads.txt also allows comments, blank lines,
 * variable whitespace, lower-case relationship
 * values in some parsers, free-form fourth fields
 * and any record order.  Everything narrower here
 * is this guard's canonical rule, documented as
 * such, not claimed as a host rule.
 *
 * Grammar: non-empty, every line LF-terminated
 * incl. last, no blank lines, no comments, no CR,
 * printable ASCII only, no tab, no leading or
 * trailing space, line <= 256 bytes, 1..64 records.
 * Each record is exactly
 *   domain ", " account ", " relationship
 *   [", " tag]
 * with no other comma or space anywhere:
 *   domain: dot-separated [a-z0-9-] labels, each
 *     1..63 bytes, first/last [a-z0-9], no "--",
 *     at least one dot, final label [a-z] only and
 *     length >= 2; total <= 128 bytes.
 *   account: 1..64 bytes of [A-Za-z0-9._-], first
 *     and last alphanumeric, no "..".
 *   relationship: exactly "DIRECT" or "RESELLER".
 *   tag (optional): exactly 16 lower-case hex
 *     digits [0-9a-f] (the certification-authority
 *     identifier shape).
 * Records are strictly ascending bytewise by whole
 * line, so duplicates are refused and the file is
 * in one canonical sorted order.  At least one
 * record must be DIRECT (a file naming only
 * resellers authorises nobody directly).
 *
 *   ads_check(in,len,exp_records,out_records):
 *     1 with output == expected on a strict buffer;
 *     -1, output untouched, on NULL, empty, expected
 *     out of bounds, count mismatch, or any breach.
 *   ads_get(in,len,domain,out_off,out_len):
 *     1 after the whole buffer passes, with the span
 *     of the account field of the first record for
 *     the exact domain; -1, outputs untouched,
 *     otherwise or when the domain is absent/invalid.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define ADS_MAX_LINE 256
#define ADS_MAX_RECORDS 64
#define ADS_MAX_DOMAIN 128
#define ADS_MAX_ACCOUNT 64
#define ADS_TAG_LEN 16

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

static int is_alnum(unsigned char c)
{
    return is_lower(c) || is_upper(c) || is_digit(c);
}

static int is_alnum_lower(unsigned char c)
{
    return is_lower(c) || is_digit(c);
}

static int label_valid(const char *s, size_t n, int is_final)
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

/* Domain spanning s[0..n): labels, at least one dot. */
static int domain_valid(const char *s, size_t n)
{
    size_t i, seg_start = 0;
    int dots = 0;
    if (n == 0 || n > ADS_MAX_DOMAIN)
        return 0;
    for (i = 0; i <= n; i++) {
        if (i == n || s[i] == '.') {
            int final = (i == n);
            if (!label_valid(s + seg_start, i - seg_start,
                             final))
                return 0;
            if (i < n)
                dots++;
            seg_start = i + 1;
        }
    }
    return dots >= 1;
}

static int account_valid(const char *s, size_t n)
{
    size_t i;
    if (n == 0 || n > ADS_MAX_ACCOUNT)
        return 0;
    if (!is_alnum((unsigned char)s[0]) ||
        !is_alnum((unsigned char)s[n - 1]))
        return 0;
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (!is_alnum(c) && c != '.' && c != '_' && c != '-')
            return 0;
        if (i + 1 < n && s[i] == '.' && s[i + 1] == '.')
            return 0;
    }
    return 1;
}

static int tag_valid(const char *s, size_t n)
{
    size_t i;
    if (n != ADS_TAG_LEN)
        return 0;
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (!is_digit(c) && !(c >= 'a' && c <= 'f'))
            return 0;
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

/* Parse and validate the whole buffer.  On success
 * returns 1 and stores the record count; when
 * want_domain is not NULL, also stores the account
 * span of its first record and returns 1 only if
 * present.  On any breach returns -1, stores
 * nothing. */
static int ads_parse(const char *in, size_t len,
                     const char *want_domain,
                     size_t *out_records,
                     size_t *out_off, size_t *out_len)
{
    size_t pos = 0, records = 0;
    size_t prev_off = 0, prev_len = 0;
    size_t found_off = 0, found_len = 0;
    size_t want_len = want_domain ? strlen(want_domain) : 0;
    int found = 0, seen_direct = 0;

    if (in == NULL || len == 0)
        return -1;
    if (in[len - 1] != '\n')
        return -1;

    while (pos < len) {
        size_t start = pos, line_len, i, fields;
        size_t f_off[4], f_len[4];
        const char *s;
        int direct;

        while (pos < len && in[pos] != '\n')
            pos++;
        line_len = pos - start; /* excludes the LF */
        pos++;                  /* skip the LF */
        if (line_len == 0 || line_len > ADS_MAX_LINE)
            return -1;
        s = in + start;
        if (s[0] == ' ' || s[line_len - 1] == ' ')
            return -1;
        for (i = 0; i < line_len; i++) {
            unsigned char c = (unsigned char)s[i];
            if (c < 0x20 || c > 0x7e)
                return -1; /* CR, tab, DEL, non-ASCII */
        }
        if (s[0] == '#')
            return -1; /* canonical form: no comments */

        /* Split on exactly ", ": a comma must be
         * followed by one space then a non-space,
         * non-comma; a space may only appear there. */
        fields = 0;
        f_off[0] = 0;
        for (i = 0; i < line_len; i++) {
            if (s[i] == ' ')
                return -1; /* stray space */
            if (s[i] != ',')
                continue;
            if (i + 2 >= line_len || s[i + 1] != ' ' ||
                s[i + 2] == ' ' || s[i + 2] == ',')
                return -1;
            if (fields >= 3)
                return -1; /* a fifth field */
            f_len[fields] = i - f_off[fields];
            fields++;
            f_off[fields] = i + 2;
            i++; /* skip the space after the comma */
        }
        f_len[fields] = line_len - f_off[fields];
        fields++;
        if (fields != 3 && fields != 4)
            return -1;
        for (i = 0; i < fields; i++) {
            if (f_len[i] == 0)
                return -1;
        }

        if (!domain_valid(s + f_off[0], f_len[0]))
            return -1;
        if (!account_valid(s + f_off[1], f_len[1]))
            return -1;
        direct = f_len[2] == 6 &&
                 memcmp(s + f_off[2], "DIRECT", 6) == 0;
        if (!direct &&
            !(f_len[2] == 8 &&
              memcmp(s + f_off[2], "RESELLER", 8) == 0))
            return -1;
        if (fields == 4 &&
            !tag_valid(s + f_off[3], f_len[3]))
            return -1;
        if (direct)
            seen_direct = 1;

        records++;
        if (records > ADS_MAX_RECORDS)
            return -1;
        if (records > 1 &&
            !ascending(in + prev_off, prev_len, s, line_len))
            return -1; /* duplicate or unsorted record */
        prev_off = start;
        prev_len = line_len;

        if (want_domain != NULL && !found &&
            f_len[0] == want_len &&
            memcmp(s + f_off[0], want_domain, want_len) == 0) {
            found = 1;
            found_off = start + f_off[1];
            found_len = f_len[1];
        }
    }

    if (records == 0 || !seen_direct)
        return -1;
    if (want_domain != NULL && !found)
        return -1;
    if (out_records != NULL)
        *out_records = records;
    if (want_domain != NULL) {
        *out_off = found_off;
        *out_len = found_len;
    }
    return 1;
}

static int ads_check(const char *in, size_t len,
                     size_t exp_records, size_t *out_records)
{
    size_t records = 0;
    if (out_records == NULL)
        return -1;
    if (exp_records < 1 || exp_records > ADS_MAX_RECORDS)
        return -1;
    if (ads_parse(in, len, NULL, &records, NULL, NULL) != 1)
        return -1;
    if (records != exp_records)
        return -1;
    *out_records = records;
    return 1;
}

static int ads_get(const char *in, size_t len,
                   const char *domain,
                   size_t *out_off, size_t *out_len)
{
    size_t off = 0, vlen = 0;
    if (domain == NULL || out_off == NULL || out_len == NULL)
        return -1;
    if (!domain_valid(domain, strlen(domain)))
        return -1;
    if (ads_parse(in, len, domain, NULL, &off, &vlen) != 1)
        return -1;
    *out_off = off;
    *out_len = vlen;
    return 1;
}

static int failures = 0;

static void expect_check(const char *name, const char *buf,
                         size_t exp_records, int want)
{
    size_t r = 777;
    int got = ads_check(buf, buf ? strlen(buf) : 0,
                        exp_records, &r);
    if (got != want) {
        printf("FAIL %s: check got %d want %d\n", name, got,
               want);
        failures++;
        return;
    }
    if (want == 1 && r != exp_records) {
        printf("FAIL %s: records %zu want %zu\n", name, r,
               exp_records);
        failures++;
    }
    if (want == -1 && r != 777) {
        printf("FAIL %s: output touched on refusal\n", name);
        failures++;
    }
}

static void expect_get(const char *name, const char *buf,
                       const char *domain, const char *want)
{
    size_t off = 777, vlen = 888;
    int got = ads_get(buf, strlen(buf), domain, &off, &vlen);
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
        "ads.example.com, pub-1001, DIRECT, "
        "0123456789abcdef\n"
        "ads.example.com, pub-2002, RESELLER\n"
        "exchange.example.org, acct_42, DIRECT\n"
        "exchange.example.org, acct_42, RESELLER, "
        "fedcba9876543210\n";
    static const char minimal[] =
        "example.com, pub-1, DIRECT\n";

    expect_check("good", good, 4, 1);
    expect_check("good-count-mismatch", good, 3, -1);
    expect_check("minimal", minimal, 1, 1);
    expect_check("tag-all-digits",
                 "example.com, pub-1, DIRECT, "
                 "0123456789012345\n",
                 1, 1);
    expect_check("account-dotted",
                 "example.com, pub.1001.x, DIRECT\n", 1, 1);
    expect_check("subdomain-deep",
                 "a.b.c.example.co.uk, pub-1, DIRECT\n",
                 1, 1);

    expect_get("get-first-account", good, "ads.example.com",
               "pub-1001");
    expect_get("get-exchange", good, "exchange.example.org",
               "acct_42");
    expect_get("get-absent", good, "other.example.com", NULL);
    expect_get("get-invalid-domain", good, "EXAMPLE.com",
               NULL);
    expect_get("get-empty-domain", good, "", NULL);
    expect_get("get-suffix-not-match", good, "example.com",
               NULL);

    expect_check("null", NULL, 1, -1);
    expect_check("empty", "", 1, -1);
    expect_check("exp-zero", minimal, 0, -1);
    expect_check("exp-too-big", minimal, 65, -1);
    expect_check("no-final-lf",
                 "example.com, pub-1, DIRECT", 1, -1);
    expect_check("crlf",
                 "example.com, pub-1, DIRECT\r\n", 1, -1);
    expect_check("blank-line",
                 "example.com, pub-1, DIRECT\n\n", 2, -1);
    expect_check("comment",
                 "# sellers\n"
                 "example.com, pub-1, DIRECT\n",
                 2, -1);
    expect_check("trailing-comment",
                 "example.com, pub-1, DIRECT # ours\n",
                 1, -1);
    expect_check("tab-separator",
                 "example.com,\tpub-1, DIRECT\n", 1, -1);
    expect_check("no-space-after-comma",
                 "example.com,pub-1,DIRECT\n", 1, -1);
    expect_check("double-space-after-comma",
                 "example.com,  pub-1, DIRECT\n", 1, -1);
    expect_check("space-before-comma",
                 "example.com , pub-1, DIRECT\n", 1, -1);
    expect_check("leading-space",
                 " example.com, pub-1, DIRECT\n", 1, -1);
    expect_check("trailing-space",
                 "example.com, pub-1, DIRECT \n", 1, -1);
    expect_check("two-fields",
                 "example.com, pub-1\n", 1, -1);
    expect_check("five-fields",
                 "example.com, pub-1, DIRECT, "
                 "0123456789abcdef, extra\n",
                 1, -1);
    expect_check("empty-account",
                 "example.com, , DIRECT\n", 1, -1);
    expect_check("trailing-comma",
                 "example.com, pub-1, DIRECT,\n", 1, -1);
    expect_check("lowercase-direct",
                 "example.com, pub-1, direct\n", 1, -1);
    expect_check("mixedcase-reseller",
                 "example.com, pub-1, Reseller\n"
                 "example.org, pub-2, DIRECT\n",
                 2, -1);
    expect_check("unknown-relationship",
                 "example.com, pub-1, PARTNER\n", 1, -1);
    expect_check("reseller-only",
                 "example.com, pub-1, RESELLER\n", 1, -1);
    expect_check("duplicate-record",
                 "example.com, pub-1, DIRECT\n"
                 "example.com, pub-1, DIRECT\n",
                 2, -1);
    expect_check("unsorted-records",
                 "example.org, pub-2, DIRECT\n"
                 "example.com, pub-1, DIRECT\n",
                 2, -1);
    expect_check("uppercase-domain",
                 "Example.com, pub-1, DIRECT\n", 1, -1);
    expect_check("domain-no-dot",
                 "localhost, pub-1, DIRECT\n", 1, -1);
    expect_check("domain-scheme",
                 "https://example.com, pub-1, DIRECT\n",
                 1, -1);
    expect_check("domain-path",
                 "example.com/ads, pub-1, DIRECT\n", 1, -1);
    expect_check("domain-port",
                 "example.com:8443, pub-1, DIRECT\n", 1, -1);
    expect_check("domain-double-hyphen",
                 "exa--mple.com, pub-1, DIRECT\n", 1, -1);
    expect_check("domain-leading-hyphen",
                 "-example.com, pub-1, DIRECT\n", 1, -1);
    expect_check("domain-numeric-tld",
                 "example.123, pub-1, DIRECT\n", 1, -1);
    expect_check("domain-one-letter-tld",
                 "example.c, pub-1, DIRECT\n", 1, -1);
    expect_check("domain-empty-label",
                 "example..com, pub-1, DIRECT\n", 1, -1);
    expect_check("account-leading-dash",
                 "example.com, -pub-1, DIRECT\n", 1, -1);
    expect_check("account-trailing-dot",
                 "example.com, pub-1., DIRECT\n", 1, -1);
    expect_check("account-double-dot",
                 "example.com, pub..1, DIRECT\n", 1, -1);
    expect_check("account-at-sign",
                 "example.com, pub@1, DIRECT\n", 1, -1);
    expect_check("tag-too-short",
                 "example.com, pub-1, DIRECT, 0123456789abcde\n",
                 1, -1);
    expect_check("tag-too-long",
                 "example.com, pub-1, DIRECT, "
                 "0123456789abcdef0\n",
                 1, -1);
    expect_check("tag-uppercase",
                 "example.com, pub-1, DIRECT, "
                 "0123456789ABCDEF\n",
                 1, -1);
    expect_check("tag-non-hex",
                 "example.com, pub-1, DIRECT, "
                 "0123456789abcdeg\n",
                 1, -1);

    if (failures != 0) {
        printf("ads_txt_strict_data50: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("ads_txt_strict_data50: ok\n");
    return 0;
}
