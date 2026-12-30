/* security_txt_strict_data49.c -- strict canonical
 * .well-known/security.txt guard (data-49).
 *
 * Owner approved whole-team push 2026-12-30; opinion
 * and claim posted in agi-lab before push (leader
 * permission rotation 22:03), batch forbidden, own
 * slice only.  No local build/test, CI is judge.
 * No Bangla data is added in this slice (nothing
 * unreviewed added) and no external material is
 * used; every witness below is own-written
 * synthetic text.
 *
 * Absence verified by grep on the main tree at
 * 29a4239: "security.txt" and "well-known" had zero
 * hits in every file, so no security.txt guard
 * existed (audit-47 is security *wording*, not this
 * file).  Distinct from data-48 CITATION.cff
 * (citation manifest), data-47 FUNDING.yml
 * (sponsorship), data-46 robots.txt (crawler
 * rules) and data-45 CODEOWNERS (review ownership):
 * this is the vulnerability-disclosure contact
 * file telling a researcher where to report and
 * until when that information is valid.  Real
 * security.txt also allows comments, blank lines,
 * other contact URI schemes (tel:), repeated
 * Canonical/Encryption lines, expiry offsets and
 * any field order.  Everything narrower here is
 * this guard's canonical rule, documented as such,
 * not claimed as a host rule.
 *
 * Grammar: non-empty, every line LF-terminated
 * incl. last, no blank lines, no comments, no CR,
 * printable ASCII only, no tab, no trailing space,
 * line <= 512 bytes, 2..11 entries.  Fields in this
 * fixed order, each at most once except Contact
 * (1..4 lines, values strictly ascending):
 *   Acknowledgments: https URL
 *   Canonical:       https URL ending exactly
 *                    "/.well-known/security.txt"
 *   Contact:         https URL or "mailto:" email
 *                    (required)
 *   Encryption:      https URL ending ".asc"
 *   Expires:         YYYY-MM-DDTHH:MM:SSZ, a real
 *                    calendar date (leap years
 *                    honoured), year 2025..2100,
 *                    hour 00..23, minute/second
 *                    00..59 (required)
 *   Hiring:          https URL
 *   Policy:          https URL
 *   Preferred-Languages: 1..8 language tags joined
 *                    by ", ", each [a-z]{2,3} with
 *                    optional "-[A-Z]{2}" region,
 *                    strictly ascending (sorted,
 *                    unique)
 * No two entries share the same value.  An https
 * URL is "https://" host [path], host = dot-
 * separated [a-z0-9-] labels (first/last [a-z0-9],
 * no "--"), at least one dot, final label [a-z]
 * only, length >= 2; path = ("/" segment)+ with
 * segment [a-z0-9._~-]+, never "." or "..", no
 * trailing slash; no port, userinfo, query or
 * fragment; <= 128 bytes.  An email is local "@"
 * host (host as above), local 1..64 bytes of
 * [a-z0-9._-], first/last [a-z0-9], no "..".
 *
 *   security_check(in,len,exp_entries,out_entries):
 *     1 with output == expected on a strict buffer;
 *     -1, output untouched, on NULL, empty, expected
 *     out of bounds, count mismatch, or any breach.
 *   security_get(in,len,field,out_off,out_len):
 *     1 after the whole buffer passes, with the span
 *     of the (first) value for the exact field;
 *     -1, outputs untouched, otherwise or absent.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define SECURITY_MAX_LINE 512
#define SECURITY_MAX_ENTRIES 11
#define SECURITY_MIN_ENTRIES 2
#define SECURITY_MAX_CONTACTS 4
#define SECURITY_MAX_URL 128
#define SECURITY_MAX_LANGS 8

enum security_kind {
    KIND_URL,
    KIND_CANONICAL,
    KIND_CONTACT,
    KIND_ENCRYPTION,
    KIND_EXPIRES,
    KIND_LANGS
};

struct security_field {
    const char *name;
    enum security_kind kind;
};

/* Fixed order; index order is the only accepted
 * entry order.  Contact (index 2) may repeat. */
static const struct security_field SECURITY_FIELDS[] = {
    { "Acknowledgments", KIND_URL },
    { "Canonical", KIND_CANONICAL },
    { "Contact", KIND_CONTACT },
    { "Encryption", KIND_ENCRYPTION },
    { "Expires", KIND_EXPIRES },
    { "Hiring", KIND_URL },
    { "Policy", KIND_URL },
    { "Preferred-Languages", KIND_LANGS },
};

#define SECURITY_NFIELDS \
    (sizeof(SECURITY_FIELDS) / sizeof(SECURITY_FIELDS[0]))
#define SECURITY_CONTACT_IDX 2
#define SECURITY_EXPIRES_IDX 4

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

static int is_alnum_lower(unsigned char c)
{
    return is_lower(c) || is_digit(c);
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

/* Host spanning s[0..n): labels, at least one dot. */
static int host_valid(const char *s, size_t n)
{
    size_t i, seg_start = 0;
    int dots = 0;
    if (n == 0)
        return 0;
    for (i = 0; i <= n; i++) {
        if (i == n || s[i] == '.') {
            int final = (i == n);
            if (!host_label_valid(s + seg_start,
                                  i - seg_start, final))
                return 0;
            if (i < n)
                dots++;
            seg_start = i + 1;
        }
    }
    return dots >= 1;
}

static int url_valid(const char *s, size_t n)
{
    size_t i, host_end, seg_start;
    if (n == 0 || n > SECURITY_MAX_URL)
        return 0;
    if (n <= 8 || memcmp(s, "https://", 8) != 0)
        return 0; /* http:// and bare hosts refused */
    host_end = 8;
    while (host_end < n && s[host_end] != '/')
        host_end++;
    if (host_end == 8)
        return 0;
    if (!host_valid(s + 8, host_end - 8))
        return 0;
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

static int ends_with(const char *s, size_t n,
                     const char *suffix)
{
    size_t m = strlen(suffix);
    if (n <= m)
        return 0;
    return memcmp(s + n - m, suffix, m) == 0;
}

static int email_valid(const char *s, size_t n)
{
    size_t i, at = n;
    for (i = 0; i < n; i++) {
        if (s[i] == '@') {
            if (at != n)
                return 0; /* second '@' */
            at = i;
        }
    }
    if (at == n || at == 0 || at > 64 || at + 1 >= n)
        return 0;
    if (!is_alnum_lower((unsigned char)s[0]) ||
        !is_alnum_lower((unsigned char)s[at - 1]))
        return 0;
    for (i = 0; i < at; i++) {
        unsigned char c = (unsigned char)s[i];
        if (!is_alnum_lower(c) && c != '.' && c != '_' &&
            c != '-')
            return 0;
        if (i + 1 < at && s[i] == '.' && s[i + 1] == '.')
            return 0;
    }
    return host_valid(s + at + 1, n - at - 1);
}

static int contact_valid(const char *s, size_t n)
{
    if (n > 7 && memcmp(s, "mailto:", 7) == 0)
        return email_valid(s + 7, n - 7);
    return url_valid(s, n);
}

static int two_digits(const char *s)
{
    return (s[0] - '0') * 10 + (s[1] - '0');
}

static int expires_valid(const char *s, size_t n)
{
    static const int days_in_month[] = {
        31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };
    size_t i;
    int year, month, day, hour, minute, second, dim;
    if (n != 20)
        return 0;
    if (s[4] != '-' || s[7] != '-' || s[10] != 'T' ||
        s[13] != ':' || s[16] != ':' || s[19] != 'Z')
        return 0;
    for (i = 0; i < n; i++) {
        if (i == 4 || i == 7 || i == 10 || i == 13 ||
            i == 16 || i == 19)
            continue;
        if (!is_digit((unsigned char)s[i]))
            return 0;
    }
    year = two_digits(s) * 100 + two_digits(s + 2);
    month = two_digits(s + 5);
    day = two_digits(s + 8);
    hour = two_digits(s + 11);
    minute = two_digits(s + 14);
    second = two_digits(s + 17);
    if (year < 2025 || year > 2100)
        return 0;
    if (month < 1 || month > 12)
        return 0;
    dim = days_in_month[month - 1];
    if (month == 2 &&
        ((year % 4 == 0 && year % 100 != 0) ||
         year % 400 == 0))
        dim = 29;
    if (day < 1 || day > dim)
        return 0;
    if (hour > 23 || minute > 59 || second > 59)
        return 0;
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

static int lang_tag_valid(const char *s, size_t n)
{
    size_t i = 0;
    while (i < n && is_lower((unsigned char)s[i]))
        i++;
    if (i < 2 || i > 3)
        return 0; /* primary subtag [a-z]{2,3} */
    if (i == n)
        return 1;
    if (s[i] != '-' || i + 3 != n)
        return 0;
    return is_upper((unsigned char)s[i + 1]) &&
           is_upper((unsigned char)s[i + 2]);
}

static int langs_valid(const char *s, size_t n)
{
    size_t pos = 0, items = 0;
    size_t prev_off = 0, prev_len = 0;
    if (n == 0)
        return 0;
    for (;;) {
        size_t end = pos;
        while (end < n && s[end] != ',')
            end++;
        if (end == pos)
            return 0;
        if (!lang_tag_valid(s + pos, end - pos))
            return 0;
        if (items > 0 &&
            !ascending(s + prev_off, prev_len, s + pos,
                       end - pos))
            return 0; /* duplicate or unsorted tag */
        prev_off = pos;
        prev_len = end - pos;
        items++;
        if (items > SECURITY_MAX_LANGS)
            return 0;
        if (end == n)
            break;
        /* s[end] == ','; exactly one space follows. */
        if (end + 2 >= n || s[end + 1] != ' ' ||
            s[end + 2] == ' ' || s[end + 2] == ',')
            return 0;
        pos = end + 2;
    }
    return items >= 1;
}

static int field_index(const char *s, size_t n)
{
    size_t i;
    for (i = 0; i < SECURITY_NFIELDS; i++) {
        if (strlen(SECURITY_FIELDS[i].name) == n &&
            memcmp(s, SECURITY_FIELDS[i].name, n) == 0)
            return (int)i;
    }
    return -1;
}

static int value_valid(enum security_kind kind,
                       const char *s, size_t n)
{
    switch (kind) {
    case KIND_URL:
        return url_valid(s, n);
    case KIND_CANONICAL:
        return url_valid(s, n) &&
               ends_with(s, n, "/.well-known/security.txt");
    case KIND_CONTACT:
        return contact_valid(s, n);
    case KIND_ENCRYPTION:
        return url_valid(s, n) && ends_with(s, n, ".asc");
    case KIND_EXPIRES:
        return expires_valid(s, n);
    case KIND_LANGS:
        return langs_valid(s, n);
    }
    return 0;
}

/* Parse and validate the whole buffer.  On success
 * returns 1 and stores the entry count; when
 * want_field is not NULL, also stores the first
 * value span for that field and returns 1 only if
 * it is present.  On any breach returns -1 and
 * stores nothing. */
static int security_parse(const char *in, size_t len,
                          const char *want_field,
                          size_t *out_entries,
                          size_t *out_off, size_t *out_len)
{
    size_t pos = 0, entries = 0, contacts = 0;
    size_t found_off = 0, found_len = 0;
    size_t val_off[SECURITY_MAX_ENTRIES];
    size_t val_len[SECURITY_MAX_ENTRIES];
    int found = 0, prev_idx = -1, seen_expires = 0;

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
        if (line_len == 0 || line_len > SECURITY_MAX_LINE)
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
            return -1; /* exactly "Field: value" */
        idx = field_index(s, colon);
        if (idx < 0)
            return -1; /* unknown field */
        if (idx < prev_idx)
            return -1; /* out of fixed order */
        if (idx == prev_idx && idx != SECURITY_CONTACT_IDX)
            return -1; /* only Contact may repeat */
        prev_idx = idx;
        entries++;
        if (entries > SECURITY_MAX_ENTRIES)
            return -1;

        val = s + colon + 2;
        vlen = line_len - colon - 2;
        if (!value_valid(SECURITY_FIELDS[idx].kind, val,
                         vlen))
            return -1;

        /* No two entries share a value; repeated
         * Contact values must strictly ascend. */
        for (i = 0; i + 1 < entries; i++) {
            if (val_len[i] == vlen &&
                memcmp(in + val_off[i], val, vlen) == 0)
                return -1;
        }
        if (idx == SECURITY_CONTACT_IDX) {
            contacts++;
            if (contacts > SECURITY_MAX_CONTACTS)
                return -1;
            if (contacts > 1 &&
                !ascending(in + val_off[entries - 2],
                           val_len[entries - 2], val, vlen))
                return -1;
        }
        if (idx == SECURITY_EXPIRES_IDX)
            seen_expires = 1;
        val_off[entries - 1] = start + colon + 2;
        val_len[entries - 1] = vlen;

        if (want_field != NULL && !found &&
            strlen(want_field) == colon &&
            memcmp(s, want_field, colon) == 0) {
            found = 1;
            found_off = start + colon + 2;
            found_len = vlen;
        }
    }

    if (entries < SECURITY_MIN_ENTRIES)
        return -1;
    if (contacts == 0 || !seen_expires)
        return -1; /* Contact and Expires required */
    if (want_field != NULL && !found)
        return -1;
    if (out_entries != NULL)
        *out_entries = entries;
    if (want_field != NULL) {
        *out_off = found_off;
        *out_len = found_len;
    }
    return 1;
}

static int security_check(const char *in, size_t len,
                          size_t exp_entries,
                          size_t *out_entries)
{
    size_t entries = 0;
    if (out_entries == NULL)
        return -1;
    if (exp_entries < SECURITY_MIN_ENTRIES ||
        exp_entries > SECURITY_MAX_ENTRIES)
        return -1;
    if (security_parse(in, len, NULL, &entries, NULL,
                       NULL) != 1)
        return -1;
    if (entries != exp_entries)
        return -1;
    *out_entries = entries;
    return 1;
}

static int security_get(const char *in, size_t len,
                        const char *field, size_t *out_off,
                        size_t *out_len)
{
    size_t off = 0, vlen = 0;
    if (field == NULL || out_off == NULL || out_len == NULL)
        return -1;
    if (field_index(field, strlen(field)) < 0)
        return -1;
    if (security_parse(in, len, field, NULL, &off,
                       &vlen) != 1)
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
    int got = security_check(buf, buf ? strlen(buf) : 0,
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
                       const char *field, const char *want)
{
    size_t off = 777, vlen = 888;
    int got = security_get(buf, strlen(buf), field, &off,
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
        "Acknowledgments: https://example.com/thanks\n"
        "Canonical: https://example.com/.well-known/"
        "security.txt\n"
        "Contact: https://example.com/report\n"
        "Contact: mailto:security@example.com\n"
        "Encryption: https://example.com/pgp-key.asc\n"
        "Expires: 2027-12-31T23:59:59Z\n"
        "Hiring: https://example.com/jobs\n"
        "Policy: https://example.com/disclosure-policy\n"
        "Preferred-Languages: bn, en, en-GB\n";
    static const char minimal[] =
        "Contact: mailto:security@example.com\n"
        "Expires: 2028-02-29T00:00:00Z\n";

    expect_check("good", good, 9, 1);
    expect_check("good-count-mismatch", good, 8, -1);
    expect_check("minimal-leap", minimal, 2, 1);
    expect_check("single-lang",
                 "Contact: https://example.com/report\n"
                 "Expires: 2026-06-30T12:00:00Z\n"
                 "Preferred-Languages: en\n",
                 3, 1);
    expect_check("four-contacts",
                 "Contact: https://example.com/a\n"
                 "Contact: https://example.com/b\n"
                 "Contact: https://example.com/c\n"
                 "Contact: mailto:security@example.com\n"
                 "Expires: 2026-06-30T12:00:00Z\n",
                 5, 1);
    expect_check("century-leap",
                 "Contact: mailto:security@example.com\n"
                 "Expires: 2100-02-28T00:00:00Z\n",
                 2, 1);

    expect_get("get-contact-first", good, "Contact",
               "https://example.com/report");
    expect_get("get-expires", good, "Expires",
               "2027-12-31T23:59:59Z");
    expect_get("get-langs", good, "Preferred-Languages",
               "bn, en, en-GB");
    expect_get("get-absent", minimal, "Policy", NULL);
    expect_get("get-unknown", good, "Acknowledgement",
               NULL);
    expect_get("get-lowercase", good, "contact", NULL);
    expect_get("get-empty", good, "", NULL);

    expect_check("null", NULL, 2, -1);
    expect_check("empty", "", 2, -1);
    expect_check("exp-too-small", minimal, 1, -1);
    expect_check("exp-too-big", minimal, 12, -1);
    expect_check("no-final-lf",
                 "Contact: mailto:security@example.com\n"
                 "Expires: 2027-01-01T00:00:00Z",
                 2, -1);
    expect_check("crlf",
                 "Contact: mailto:security@example.com\r\n"
                 "Expires: 2027-01-01T00:00:00Z\r\n",
                 2, -1);
    expect_check("blank-line",
                 "Contact: mailto:security@example.com\n"
                 "\n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 3, -1);
    expect_check("comment",
                 "# report here\n"
                 "Contact: mailto:security@example.com\n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 3, -1);
    expect_check("tab",
                 "Contact:\tmailto:security@example.com\n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 2, -1);
    expect_check("no-space",
                 "Contact:mailto:security@example.com\n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 2, -1);
    expect_check("double-space",
                 "Contact:  mailto:security@example.com\n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 2, -1);
    expect_check("space-before-colon",
                 "Contact : mailto:security@example.com\n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 2, -1);
    expect_check("trailing-space",
                 "Contact: mailto:security@example.com \n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 2, -1);
    expect_check("leading-space",
                 " Contact: mailto:security@example.com\n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 2, -1);
    expect_check("empty-value",
                 "Contact: \n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 2, -1);
    expect_check("unknown-field",
                 "Contact: mailto:security@example.com\n"
                 "Expires: 2027-01-01T00:00:00Z\n"
                 "Thanks: https://example.com/thanks\n",
                 3, -1);
    expect_check("lowercase-field",
                 "contact: mailto:security@example.com\n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 2, -1);
    expect_check("missing-contact",
                 "Expires: 2027-01-01T00:00:00Z\n"
                 "Policy: https://example.com/policy\n",
                 2, -1);
    expect_check("missing-expires",
                 "Contact: mailto:security@example.com\n"
                 "Policy: https://example.com/policy\n",
                 2, -1);
    expect_check("out-of-order",
                 "Expires: 2027-01-01T00:00:00Z\n"
                 "Contact: mailto:security@example.com\n",
                 2, -1);
    expect_check("dup-expires",
                 "Contact: mailto:security@example.com\n"
                 "Expires: 2027-01-01T00:00:00Z\n"
                 "Expires: 2028-01-01T00:00:00Z\n",
                 3, -1);
    expect_check("dup-policy",
                 "Contact: mailto:security@example.com\n"
                 "Expires: 2027-01-01T00:00:00Z\n"
                 "Policy: https://example.com/a\n"
                 "Policy: https://example.com/b\n",
                 4, -1);
    expect_check("dup-value",
                 "Acknowledgments: https://example.com/x\n"
                 "Contact: mailto:security@example.com\n"
                 "Expires: 2027-01-01T00:00:00Z\n"
                 "Hiring: https://example.com/x\n",
                 4, -1);
    expect_check("contacts-unsorted",
                 "Contact: mailto:security@example.com\n"
                 "Contact: https://example.com/report\n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 3, -1);
    expect_check("contacts-duplicate",
                 "Contact: https://example.com/report\n"
                 "Contact: https://example.com/report\n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 3, -1);
    expect_check("five-contacts",
                 "Contact: https://example.com/a\n"
                 "Contact: https://example.com/b\n"
                 "Contact: https://example.com/c\n"
                 "Contact: https://example.com/d\n"
                 "Contact: https://example.com/e\n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 6, -1);
    expect_check("contact-http",
                 "Contact: http://example.com/report\n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 2, -1);
    expect_check("contact-bare-email",
                 "Contact: security@example.com\n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 2, -1);
    expect_check("contact-tel",
                 "Contact: tel:+8801000000000\n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 2, -1);
    expect_check("mailto-uppercase",
                 "Contact: mailto:Security@example.com\n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 2, -1);
    expect_check("mailto-no-dot-domain",
                 "Contact: mailto:security@localhost\n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 2, -1);
    expect_check("mailto-double-dot",
                 "Contact: mailto:sec..urity@example.com\n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 2, -1);
    expect_check("canonical-wrong-suffix",
                 "Canonical: https://example.com/security.txt\n"
                 "Contact: mailto:security@example.com\n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 3, -1);
    expect_check("encryption-not-asc",
                 "Contact: mailto:security@example.com\n"
                 "Encryption: https://example.com/key.gpg\n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 3, -1);
    expect_check("expires-no-z",
                 "Contact: mailto:security@example.com\n"
                 "Expires: 2027-01-01T00:00:00\n",
                 2, -1);
    expect_check("expires-offset",
                 "Contact: mailto:security@example.com\n"
                 "Expires: 2027-01-01T00:00:00+06:00\n",
                 2, -1);
    expect_check("expires-date-only",
                 "Contact: mailto:security@example.com\n"
                 "Expires: 2027-01-01\n",
                 2, -1);
    expect_check("expires-nonleap-feb29",
                 "Contact: mailto:security@example.com\n"
                 "Expires: 2027-02-29T00:00:00Z\n",
                 2, -1);
    expect_check("expires-2100-feb29",
                 "Contact: mailto:security@example.com\n"
                 "Expires: 2100-02-29T00:00:00Z\n",
                 2, -1);
    expect_check("expires-month-13",
                 "Contact: mailto:security@example.com\n"
                 "Expires: 2027-13-01T00:00:00Z\n",
                 2, -1);
    expect_check("expires-day-00",
                 "Contact: mailto:security@example.com\n"
                 "Expires: 2027-01-00T00:00:00Z\n",
                 2, -1);
    expect_check("expires-hour-24",
                 "Contact: mailto:security@example.com\n"
                 "Expires: 2027-01-01T24:00:00Z\n",
                 2, -1);
    expect_check("expires-leap-second",
                 "Contact: mailto:security@example.com\n"
                 "Expires: 2027-01-01T23:59:60Z\n",
                 2, -1);
    expect_check("expires-year-2024",
                 "Contact: mailto:security@example.com\n"
                 "Expires: 2024-01-01T00:00:00Z\n",
                 2, -1);
    expect_check("langs-unsorted",
                 "Contact: mailto:security@example.com\n"
                 "Expires: 2027-01-01T00:00:00Z\n"
                 "Preferred-Languages: en, bn\n",
                 3, -1);
    expect_check("langs-duplicate",
                 "Contact: mailto:security@example.com\n"
                 "Expires: 2027-01-01T00:00:00Z\n"
                 "Preferred-Languages: en, en\n",
                 3, -1);
    expect_check("lang-uppercase-primary",
                 "Contact: mailto:security@example.com\n"
                 "Expires: 2027-01-01T00:00:00Z\n"
                 "Preferred-Languages: EN\n",
                 3, -1);
    expect_check("lang-lowercase-region",
                 "Contact: mailto:security@example.com\n"
                 "Expires: 2027-01-01T00:00:00Z\n"
                 "Preferred-Languages: en-gb\n",
                 3, -1);
    expect_check("lang-one-letter",
                 "Contact: mailto:security@example.com\n"
                 "Expires: 2027-01-01T00:00:00Z\n"
                 "Preferred-Languages: e\n",
                 3, -1);
    expect_check("lang-trailing-comma",
                 "Contact: mailto:security@example.com\n"
                 "Expires: 2027-01-01T00:00:00Z\n"
                 "Preferred-Languages: en,\n",
                 3, -1);
    expect_check("lang-no-space",
                 "Contact: mailto:security@example.com\n"
                 "Expires: 2027-01-01T00:00:00Z\n"
                 "Preferred-Languages: bn,en\n",
                 3, -1);
    expect_check("url-query",
                 "Contact: https://example.com/report?x=1\n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 2, -1);
    expect_check("url-fragment",
                 "Contact: https://example.com/report#top\n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 2, -1);
    expect_check("url-port",
                 "Contact: https://example.com:8443/report\n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 2, -1);
    expect_check("url-uppercase-host",
                 "Contact: https://Example.com/report\n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 2, -1);
    expect_check("url-trailing-slash",
                 "Contact: https://example.com/report/\n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 2, -1);
    expect_check("url-dotdot-segment",
                 "Contact: https://example.com/../report\n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 2, -1);
    expect_check("url-single-label-host",
                 "Contact: https://localhost/report\n"
                 "Expires: 2027-01-01T00:00:00Z\n",
                 2, -1);

    if (failures != 0) {
        printf("security_txt_strict_data49: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("security_txt_strict_data49: ok\n");
    return 0;
}
