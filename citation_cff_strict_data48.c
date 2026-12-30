/* citation_cff_strict_data48.c -- strict canonical
 * CITATION.cff guard (data-48).
 *
 * Owner approved whole-team push 2026-12-30; opinion
 * and claim posted in agi-lab before push (rotation
 * 21:45), batch forbidden, own slice only.  No local
 * build/test, CI is judge.  No Bangla data is added
 * in this slice (nothing unreviewed added) and no
 * external material is used; every witness below is
 * own-written synthetic text.
 *
 * Absence verified by grep on the main tree at
 * 70b266d: "cff" had zero hits in every file, so no
 * CITATION.cff guard existed.  Distinct from data-47
 * FUNDING.yml (sponsorship manifest), data-46
 * robots.txt (crawler rules), data-45 CODEOWNERS
 * (review ownership), data-44 gitmodules and data-43
 * mailmap: this is the citation manifest naming how
 * the work is cited and who its authors are.  Real
 * CITATION.cff also allows comments, blank lines,
 * quoted scalars, entity authors ("- name:"), many
 * more optional keys, any key order and free-form
 * author fields.  Everything narrower here is this
 * guard's canonical rule, documented as such, not
 * claimed as a host rule.
 *
 * Grammar: non-empty, every line LF-terminated incl.
 * last, no blank lines, no comments, no CR, printable
 * ASCII only, no tab, no trailing space, line <= 512
 * bytes.  Top-level keys, in this fixed order, the
 * first four required and first, the rest optional,
 * each at most once (4..12 entries):
 *   cff-version: exactly "1.2.0"
 *   message:     text (see below), <= 160 bytes
 *   title:       text, <= 80 bytes, no final period
 *   authors:     block, see below
 *   abstract:    text, <= 160 bytes
 *   date-released: YYYY-MM-DD, a real calendar date
 *                (leap years honoured), year 1900..2100
 *   doi:         "10." + 4..9 digits + "/" + suffix of
 *                [a-z0-9._/-], no "..", no trailing
 *                "." or "/", <= 64 bytes
 *   keywords:    flow list "[k, k]" of 1..8 keywords,
 *                [a-z0-9] first/last, [a-z0-9-] inside,
 *                no "--", strictly ascending (sorted,
 *                unique)
 *   license:     one of CC0-1.0, ISC, MIT, MPL-2.0,
 *                Unlicense, Apache-2.0, BSD-2-Clause,
 *                BSD-3-Clause, GPL-3.0-only,
 *                LGPL-3.0-only (fixed set, exact case)
 *   repository-code: https URL (see below)
 *   url:         https URL
 *   version:     three dot-separated numbers, no
 *                leading zero unless the number is 0,
 *                1..6 digits each, no suffix
 *   text: [A-Za-z0-9 ,.'()-] only (no quotes, colon
 *         or '#'), single spaces, first byte
 *         alphanumeric, last byte alphanumeric or "."
 *   https URL: "https://" host [path], host =
 *         dot-separated [a-z0-9-] labels (first/last
 *         [a-z0-9], no "--"), at least one dot, final
 *         label [a-z] only, length >= 2; path =
 *         ("/" segment)+, segment [a-z0-9._~-]+, never
 *         "." or "..", no trailing slash; no port,
 *         userinfo, query or fragment; <= 128 bytes.
 *
 * Authors block: the line "authors:" then 1..8
 * person authors, each exactly
 *     "  - family-names: " name
 *     "    given-names: " name
 *     "    orcid: " orcid-url        (optional)
 * in that order.  A name is 1..64 bytes of space-
 * separated words; each word is letter groups joined
 * by single "-" or "'", each group one uppercase
 * letter followed by lowercase letters (a lone
 * uppercase initial is allowed).  Authors are
 * strictly ascending by (family-names, given-names),
 * so duplicates and unsorted authors are refused.
 * An orcid-url is "https://orcid.org/" plus four
 * groups of four separated by "-", the first fifteen
 * characters digits and the last a digit or "X",
 * with a valid ISO 7064 MOD 11-2 check character;
 * no two authors share an orcid-url.
 *
 *   citation_check(in,len,exp_entries,out_entries):
 *     1 with output == expected on a strict buffer;
 *     -1, output untouched, on NULL, empty, expected
 *     out of bounds, count mismatch, or any breach.
 *   citation_get(in,len,key,out_off,out_len):
 *     1 after the whole buffer passes, with the span
 *     of the value for the exact top-level key (for
 *     "authors", the author block without its final
 *     LF); -1, outputs untouched, otherwise/absent.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define CITATION_MAX_LINE 512
#define CITATION_MAX_ENTRIES 12
#define CITATION_MIN_ENTRIES 4
#define CITATION_MAX_AUTHORS 8
#define CITATION_MAX_KEYWORDS 8
#define CITATION_MAX_URL 128
#define CITATION_MAX_NAME 64

enum citation_kind {
    KIND_VERSION_CFF,
    KIND_MESSAGE,
    KIND_TITLE,
    KIND_AUTHORS,
    KIND_ABSTRACT,
    KIND_DATE,
    KIND_DOI,
    KIND_KEYWORDS,
    KIND_LICENSE,
    KIND_URL,
    KIND_VERSION
};

struct citation_key {
    const char *name;
    enum citation_kind kind;
};

/* Fixed order; index order is the only accepted
 * entry order.  Indices 0..3 are required and must
 * come first, in order. */
static const struct citation_key CITATION_KEYS[] = {
    { "cff-version", KIND_VERSION_CFF },
    { "message", KIND_MESSAGE },
    { "title", KIND_TITLE },
    { "authors", KIND_AUTHORS },
    { "abstract", KIND_ABSTRACT },
    { "date-released", KIND_DATE },
    { "doi", KIND_DOI },
    { "keywords", KIND_KEYWORDS },
    { "license", KIND_LICENSE },
    { "repository-code", KIND_URL },
    { "url", KIND_URL },
    { "version", KIND_VERSION },
};

#define CITATION_NKEYS \
    (sizeof(CITATION_KEYS) / sizeof(CITATION_KEYS[0]))

static const char *const CITATION_LICENSES[] = {
    "CC0-1.0", "ISC", "MIT", "MPL-2.0", "Unlicense",
    "Apache-2.0", "BSD-2-Clause", "BSD-3-Clause",
    "GPL-3.0-only", "LGPL-3.0-only",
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

static int is_alnum_lower(unsigned char c)
{
    return is_lower(c) || is_digit(c);
}

static int text_valid(const char *s, size_t n, size_t max,
                      int allow_final_period)
{
    size_t i;
    if (n == 0 || n > max)
        return 0;
    if (!is_lower((unsigned char)s[0]) &&
        !is_upper((unsigned char)s[0]) &&
        !is_digit((unsigned char)s[0]))
        return 0;
    if (s[n - 1] == '.') {
        if (!allow_final_period)
            return 0;
    } else if (!is_lower((unsigned char)s[n - 1]) &&
               !is_upper((unsigned char)s[n - 1]) &&
               !is_digit((unsigned char)s[n - 1])) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (!is_lower(c) && !is_upper(c) && !is_digit(c) &&
            c != ' ' && c != ',' && c != '.' && c != '\'' &&
            c != '(' && c != ')' && c != '-')
            return 0; /* quotes, ':', '#', ... */
        if (c == ' ' && i + 1 < n && s[i + 1] == ' ')
            return 0; /* single spaces only */
    }
    return 1;
}

static int name_valid(const char *s, size_t n)
{
    size_t i = 0;
    if (n == 0 || n > CITATION_MAX_NAME)
        return 0;
    /* Words separated by single spaces; each word is
     * groups joined by single '-' or '\''; each group
     * is one uppercase letter then lowercase letters. */
    for (;;) {
        if (i >= n || !is_upper((unsigned char)s[i]))
            return 0; /* group must start uppercase */
        i++;
        while (i < n && is_lower((unsigned char)s[i]))
            i++;
        if (i == n)
            return 1;
        if (s[i] == '-' || s[i] == '\'') {
            i++;
            continue; /* next group, same word */
        }
        if (s[i] == ' ') {
            i++;
            if (i >= n)
                return 0; /* trailing space */
            /* Next word: fall through to group check
             * by requiring uppercase at loop top, but
             * a word cannot start after '-' handling;
             * reuse the same loop. */
            if (!is_upper((unsigned char)s[i]))
                return 0;
            continue;
        }
        return 0;
    }
}

static int date_valid(const char *s, size_t n)
{
    static const int days_in_month[12] = {
        31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };
    int year, month, day, leap, max_day, i;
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
    if (year < 1900 || year > 2100)
        return 0;
    if (month < 1 || month > 12)
        return 0;
    leap = (year % 4 == 0 && year % 100 != 0) ||
           year % 400 == 0;
    max_day = days_in_month[month - 1];
    if (month == 2 && leap)
        max_day = 29;
    return day >= 1 && day <= max_day;
}

static int doi_valid(const char *s, size_t n)
{
    size_t i, slash;
    if (n < 8 || n > 64)
        return 0;
    if (memcmp(s, "10.", 3) != 0)
        return 0;
    slash = 3;
    while (slash < n && is_digit((unsigned char)s[slash]))
        slash++;
    if (slash - 3 < 4 || slash - 3 > 9)
        return 0; /* registrant code: 4..9 digits */
    if (slash >= n || s[slash] != '/')
        return 0;
    if (slash + 1 >= n)
        return 0; /* empty suffix */
    if (s[n - 1] == '.' || s[n - 1] == '/')
        return 0;
    for (i = slash + 1; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (!is_alnum_lower(c) && c != '.' && c != '_' &&
            c != '-' && c != '/')
            return 0; /* uppercase, ':', '?', ... */
        if (c == '.' && i + 1 < n && s[i + 1] == '.')
            return 0;
        if (c == '/' && i + 1 < n && s[i + 1] == '/')
            return 0;
    }
    return 1;
}

static int keyword_valid(const char *s, size_t n)
{
    size_t i;
    if (n == 0 || n > 32)
        return 0;
    if (!is_alnum_lower((unsigned char)s[0]))
        return 0;
    if (!is_alnum_lower((unsigned char)s[n - 1]))
        return 0;
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (!is_alnum_lower(c) && c != '-')
            return 0;
        if (c == '-' && i + 1 < n && s[i + 1] == '-')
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

static int keywords_valid(const char *s, size_t n)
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
            return 0;
        if (!keyword_valid(s + pos, end - pos))
            return 0;
        if (items > 0 &&
            !ascending(s + prev_off, prev_len, s + pos,
                       end - pos))
            return 0; /* duplicate or unsorted */
        prev_off = pos;
        prev_len = end - pos;
        items++;
        if (items > CITATION_MAX_KEYWORDS)
            return 0;
        if (end == n - 1)
            break;
        if (end + 2 >= n || s[end + 1] != ' ' ||
            s[end + 2] == ' ' || s[end + 2] == ']')
            return 0;
        pos = end + 2;
    }
    return items >= 1;
}

static int license_valid(const char *s, size_t n)
{
    size_t i;
    for (i = 0;
         i < sizeof(CITATION_LICENSES) /
                 sizeof(CITATION_LICENSES[0]);
         i++) {
        if (strlen(CITATION_LICENSES[i]) == n &&
            memcmp(s, CITATION_LICENSES[i], n) == 0)
            return 1;
    }
    return 0;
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
                return 0;
        } else if (!is_alnum_lower(c) && c != '-') {
            return 0;
        }
        if (c == '-' && i + 1 < n && s[i + 1] == '-')
            return 0;
    }
    return 1;
}

static int url_valid(const char *s, size_t n)
{
    size_t i, host_end, seg_start;
    int dots = 0;
    if (n == 0 || n > CITATION_MAX_URL)
        return 0;
    if (n <= 8 || memcmp(s, "https://", 8) != 0)
        return 0;
    host_end = 8;
    while (host_end < n && s[host_end] != '/')
        host_end++;
    if (host_end == 8)
        return 0;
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
        return 0;
    if (host_end == n)
        return 1;
    if (s[n - 1] == '/')
        return 0;
    seg_start = host_end + 1;
    for (i = host_end + 1; i <= n; i++) {
        if (i == n || s[i] == '/') {
            size_t j, m = i - seg_start;
            if (m == 0)
                return 0;
            if (m == 1 && s[seg_start] == '.')
                return 0;
            if (m == 2 && s[seg_start] == '.' &&
                s[seg_start + 1] == '.')
                return 0;
            for (j = seg_start; j < i; j++) {
                unsigned char c = (unsigned char)s[j];
                if (!is_alnum_lower(c) && c != '.' &&
                    c != '_' && c != '-' && c != '~')
                    return 0;
                if (c == '.' && j + 1 < i &&
                    s[j + 1] == '.')
                    return 0;
            }
            seg_start = i + 1;
        }
    }
    return 1;
}

static int version_valid(const char *s, size_t n)
{
    size_t pos = 0;
    int parts = 0;
    if (n == 0)
        return 0;
    for (;;) {
        size_t start = pos;
        while (pos < n && is_digit((unsigned char)s[pos]))
            pos++;
        if (pos == start || pos - start > 6)
            return 0;
        if (pos - start > 1 && s[start] == '0')
            return 0; /* leading zero */
        parts++;
        if (pos == n)
            break;
        if (s[pos] != '.')
            return 0; /* suffixes refused */
        pos++;
        if (pos >= n)
            return 0;
    }
    return parts == 3;
}

static int orcid_valid(const char *s, size_t n)
{
    static const char prefix[] = "https://orcid.org/";
    const char *id;
    size_t i;
    int total = 0, check, digits = 0;
    if (n != sizeof(prefix) - 1 + 19)
        return 0;
    if (memcmp(s, prefix, sizeof(prefix) - 1) != 0)
        return 0;
    id = s + sizeof(prefix) - 1;
    for (i = 0; i < 19; i++) {
        if (i == 4 || i == 9 || i == 14) {
            if (id[i] != '-')
                return 0;
            continue;
        }
        if (digits < 15) {
            if (!is_digit((unsigned char)id[i]))
                return 0;
            total = (total + (id[i] - '0')) * 2;
            digits++;
        } else {
            /* Sixteenth character: check character. */
            check = (12 - (total % 11)) % 11;
            if (check == 10) {
                if (id[i] != 'X')
                    return 0;
            } else if (id[i] != (char)('0' + check)) {
                return 0;
            }
        }
    }
    return digits == 15;
}

static int value_valid(enum citation_kind kind,
                       const char *s, size_t n)
{
    switch (kind) {
    case KIND_VERSION_CFF:
        return n == 5 && memcmp(s, "1.2.0", 5) == 0;
    case KIND_MESSAGE:
    case KIND_ABSTRACT:
        return text_valid(s, n, 160, 1);
    case KIND_TITLE:
        return text_valid(s, n, 80, 0);
    case KIND_DATE:
        return date_valid(s, n);
    case KIND_DOI:
        return doi_valid(s, n);
    case KIND_KEYWORDS:
        return keywords_valid(s, n);
    case KIND_LICENSE:
        return license_valid(s, n);
    case KIND_URL:
        return url_valid(s, n);
    case KIND_VERSION:
        return version_valid(s, n);
    case KIND_AUTHORS:
        return 0; /* block, never a scalar value */
    }
    return 0;
}

static int key_index(const char *s, size_t n)
{
    size_t i;
    for (i = 0; i < CITATION_NKEYS; i++) {
        if (strlen(CITATION_KEYS[i].name) == n &&
            memcmp(s, CITATION_KEYS[i].name, n) == 0)
            return (int)i;
    }
    return -1;
}

struct citation_line {
    const char *s;  /* line start, excludes the LF */
    size_t n;       /* line length, excludes the LF */
    size_t off;     /* offset of line start in buffer */
};

/* Read one line at *pos.  Returns 1 with the line,
 * 0 at end of buffer, -1 on a malformed line (blank,
 * over-long, trailing space, non-printable).  The
 * caller guarantees the buffer ends with LF. */
static int next_line(const char *in, size_t len,
                     size_t *pos, struct citation_line *out)
{
    size_t start, i;
    if (*pos >= len)
        return 0;
    start = *pos;
    while (*pos < len && in[*pos] != '\n')
        (*pos)++;
    if (*pos >= len)
        return -1; /* no LF: cannot happen, checked */
    out->s = in + start;
    out->n = *pos - start;
    out->off = start;
    (*pos)++; /* skip the LF */
    if (out->n == 0 || out->n > CITATION_MAX_LINE)
        return -1;
    if (out->s[out->n - 1] == ' ')
        return -1;
    for (i = 0; i < out->n; i++) {
        unsigned char c = (unsigned char)out->s[i];
        if (c < 0x20 || c > 0x7e)
            return -1; /* CR, tab, DEL, non-ASCII */
    }
    return 1;
}

static int line_has_prefix(const struct citation_line *line,
                           const char *prefix)
{
    size_t m = strlen(prefix);
    return line->n > m &&
           memcmp(line->s, prefix, m) == 0;
}

/* Parse the authors block; *pos is just after the
 * "authors:" line.  On success returns 1, stores the
 * block span (first author line through the last
 * author line, without its final LF) and leaves *pos
 * at the first line after the block. */
static int authors_parse(const char *in, size_t len,
                         size_t *pos, size_t *block_off,
                         size_t *block_len)
{
    static const char fam_prefix[] = "  - family-names: ";
    static const char giv_prefix[] = "    given-names: ";
    static const char orc_prefix[] = "    orcid: ";
    size_t authors = 0;
    size_t prev_fam_off = 0, prev_fam_len = 0;
    size_t prev_giv_off = 0, prev_giv_len = 0;
    size_t orcid_off[CITATION_MAX_AUTHORS];
    size_t orcids = 0;
    size_t start = *pos, end = *pos;

    for (;;) {
        size_t save = *pos, i;
        struct citation_line line, fam, giv;
        int r = next_line(in, len, pos, &line);
        if (r == 0)
            break; /* block runs to end of buffer */
        if (r < 0)
            return -1;
        if (!line_has_prefix(&line, fam_prefix)) {
            *pos = save; /* first line after the block */
            break;
        }
        fam = line;
        if (!name_valid(line.s + strlen(fam_prefix),
                        line.n - strlen(fam_prefix)))
            return -1;
        if (next_line(in, len, pos, &giv) != 1)
            return -1;
        if (!line_has_prefix(&giv, giv_prefix))
            return -1; /* given-names must follow */
        if (!name_valid(giv.s + strlen(giv_prefix),
                        giv.n - strlen(giv_prefix)))
            return -1;
        end = *pos;
        /* Optional orcid line. */
        save = *pos;
        r = next_line(in, len, pos, &line);
        if (r < 0)
            return -1;
        if (r == 1 && line_has_prefix(&line, orc_prefix)) {
            const char *val = line.s + strlen(orc_prefix);
            size_t vlen = line.n - strlen(orc_prefix);
            if (!orcid_valid(val, vlen))
                return -1;
            for (i = 0; i < orcids; i++) {
                if (memcmp(in + orcid_off[i], val, vlen) ==
                    0)
                    return -1; /* shared orcid */
            }
            orcid_off[orcids++] = line.off +
                                  strlen(orc_prefix);
            end = *pos;
        } else {
            *pos = save; /* not an orcid line */
        }
        /* Strictly ascending (family, given). */
        if (authors > 0) {
            const char *pf = in + prev_fam_off;
            const char *pg = in + prev_giv_off;
            const char *cf = fam.s + strlen(fam_prefix);
            size_t cflen = fam.n - strlen(fam_prefix);
            const char *cg = giv.s + strlen(giv_prefix);
            size_t cglen = giv.n - strlen(giv_prefix);
            if (!ascending(pf, prev_fam_len, cf, cflen) &&
                !(prev_fam_len == cflen &&
                  memcmp(pf, cf, cflen) == 0 &&
                  ascending(pg, prev_giv_len, cg, cglen)))
                return -1; /* duplicate or unsorted */
        }
        prev_fam_off = fam.off + strlen(fam_prefix);
        prev_fam_len = fam.n - strlen(fam_prefix);
        prev_giv_off = giv.off + strlen(giv_prefix);
        prev_giv_len = giv.n - strlen(giv_prefix);
        authors++;
        if (authors > CITATION_MAX_AUTHORS)
            return -1;
    }
    if (authors == 0)
        return -1;
    *block_off = start;
    *block_len = (end - 1) - start; /* drop final LF */
    return 1;
}

/* Parse and validate the whole buffer.  On success
 * returns 1 and stores the entry count; when want_key
 * is not NULL, also stores the value span for that
 * key and returns 1 only if it is present.  On any
 * breach returns -1 and stores nothing. */
static int citation_parse(const char *in, size_t len,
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
        struct citation_line line;
        size_t colon, i;
        int idx;
        if (next_line(in, len, &pos, &line) != 1)
            return -1;
        if (line.s[0] == '#')
            return -1; /* canonical form: no comments */
        if (line.s[0] == ' ')
            return -1; /* indented line outside authors */

        colon = line.n;
        for (i = 0; i < line.n; i++) {
            if (line.s[i] == ':') {
                colon = i;
                break;
            }
        }
        if (colon == line.n || colon == 0)
            return -1;
        idx = key_index(line.s, colon);
        if (idx < 0)
            return -1; /* unknown top-level key */
        if (entries < CITATION_MIN_ENTRIES) {
            if (idx != (int)entries)
                return -1; /* required keys first, in
                              order: cff-version,
                              message, title, authors */
        } else if (idx <= prev_idx) {
            return -1; /* duplicate or out of order */
        }
        prev_idx = idx;
        entries++;
        if (entries > CITATION_MAX_ENTRIES)
            return -1;

        if (CITATION_KEYS[idx].kind == KIND_AUTHORS) {
            size_t block_off = 0, block_len = 0;
            if (line.n != strlen("authors:") ||
                memcmp(line.s, "authors:", line.n) != 0)
                return -1; /* exactly "authors:" */
            if (authors_parse(in, len, &pos, &block_off,
                              &block_len) != 1)
                return -1;
            if (want_key != NULL && !found &&
                strcmp(want_key, "authors") == 0) {
                found = 1;
                found_off = block_off;
                found_len = block_len;
            }
            continue;
        }

        if (colon + 2 >= line.n || line.s[colon + 1] != ' ' ||
            line.s[colon + 2] == ' ')
            return -1; /* exactly "key: value" */
        if (!value_valid(CITATION_KEYS[idx].kind,
                         line.s + colon + 2,
                         line.n - colon - 2))
            return -1;
        if (want_key != NULL && !found &&
            strlen(want_key) == colon &&
            memcmp(line.s, want_key, colon) == 0) {
            found = 1;
            found_off = line.off + colon + 2;
            found_len = line.n - colon - 2;
        }
    }

    if (entries < CITATION_MIN_ENTRIES)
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

static int citation_check(const char *in, size_t len,
                          size_t exp_entries,
                          size_t *out_entries)
{
    size_t entries = 0;
    if (out_entries == NULL)
        return -1;
    if (exp_entries < CITATION_MIN_ENTRIES ||
        exp_entries > CITATION_MAX_ENTRIES)
        return -1;
    if (citation_parse(in, len, NULL, &entries, NULL,
                       NULL) != 1)
        return -1;
    if (entries != exp_entries)
        return -1;
    *out_entries = entries;
    return 1;
}

static int citation_get(const char *in, size_t len,
                        const char *key, size_t *out_off,
                        size_t *out_len)
{
    size_t off = 0, vlen = 0;
    if (key == NULL || out_off == NULL || out_len == NULL)
        return -1;
    if (key_index(key, strlen(key)) < 0)
        return -1;
    if (citation_parse(in, len, key, NULL, &off, &vlen) != 1)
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
    int got = citation_check(buf, buf ? strlen(buf) : 0,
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
    int got = citation_get(buf, strlen(buf), key, &off, &vlen);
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
        "cff-version: 1.2.0\n"
        "message: If you use this software, please cite "
        "it as below.\n"
        "title: Micro Text Research\n"
        "authors:\n"
        "  - family-names: Alpha\n"
        "    given-names: Ann\n"
        "    orcid: https://orcid.org/"
        "0000-0000-0000-0001\n"
        "  - family-names: Beta-Jones\n"
        "    given-names: Bob\n"
        "abstract: A small research system for text.\n"
        "date-released: 2026-12-30\n"
        "doi: 10.5281/zenodo.1234567\n"
        "keywords: [alpha, micro-text, research]\n"
        "license: MIT\n"
        "repository-code: https://example.com/micro-text\n"
        "url: https://example.org/micro-text\n"
        "version: 1.2.3\n";
    static const char minimal[] =
        "cff-version: 1.2.0\n"
        "message: Please cite this work.\n"
        "title: Tiny Tool\n"
        "authors:\n"
        "  - family-names: Alpha\n"
        "    given-names: A\n";

    expect_check("good", good, 12, 1);
    expect_check("good-count-mismatch", good, 11, -1);
    expect_check("minimal", minimal, 4, 1);
    expect_check("leap-day",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n"
                 "date-released: 2024-02-29\n",
                 5, 1);
    expect_check("same-family-given-order",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Bob\n",
                 4, 1);
    expect_check("apostrophe-name",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: O'Brien\n"
                 "    given-names: Ann\n",
                 4, 1);
    expect_check("orcid-check-digit",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n"
                 "    orcid: https://orcid.org/"
                 "0000-0001-2345-6789\n",
                 4, 1);

    expect_get("get-title", good, "title",
               "Micro Text Research");
    expect_get("get-version", good, "version", "1.2.3");
    expect_get("get-authors", minimal, "authors",
               "  - family-names: Alpha\n"
               "    given-names: A");
    expect_get("get-absent", minimal, "doi", NULL);
    expect_get("get-unknown-key", good, "funding", NULL);
    expect_get("get-uppercase-key", good, "Title", NULL);
    expect_get("get-empty-key", good, "", NULL);

    /* Refusals: shape. */
    expect_check("null", NULL, 4, -1);
    expect_check("empty", "", 4, -1);
    expect_check("no-final-lf",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann",
                 4, -1);
    expect_check("crlf",
                 "cff-version: 1.2.0\r\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n",
                 4, -1);
    expect_check("blank-line",
                 "cff-version: 1.2.0\n"
                 "\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n",
                 4, -1);
    expect_check("comment",
                 "# cite us\n"
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n",
                 5, -1);
    expect_check("tab",
                 "cff-version:\t1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n",
                 4, -1);
    expect_check("double-space",
                 "cff-version:  1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n",
                 4, -1);
    expect_check("trailing-space",
                 "cff-version: 1.2.0 \n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n",
                 4, -1);

    /* Refusals: required keys and order. */
    expect_check("wrong-cff-version",
                 "cff-version: 1.1.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n",
                 4, -1);
    expect_check("missing-message",
                 "cff-version: 1.2.0\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n",
                 4, -1);
    expect_check("title-before-message",
                 "cff-version: 1.2.0\n"
                 "title: Tiny Tool\n"
                 "message: Please cite this work.\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n",
                 4, -1);
    expect_check("duplicate-title",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "title: Other Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n",
                 5, -1);
    expect_check("unknown-key",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n"
                 "funding: alpha\n",
                 5, -1);
    expect_check("optional-out-of-order",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n"
                 "version: 1.0.0\n"
                 "license: MIT\n",
                 6, -1);
    expect_check("quoted-title",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: \"Tiny Tool\"\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n",
                 4, -1);
    expect_check("colon-in-title",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny: Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n",
                 4, -1);
    expect_check("title-final-period",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool.\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n",
                 4, -1);

    /* Refusals: authors block. */
    expect_check("no-authors",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "license: MIT\n",
                 5, -1);
    expect_check("authors-scalar",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors: Alpha\n",
                 4, -1);
    expect_check("entity-author",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - name: Alpha Team\n",
                 4, -1);
    expect_check("given-before-family",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - given-names: Ann\n"
                 "    family-names: Alpha\n",
                 4, -1);
    expect_check("missing-given",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "license: MIT\n",
                 5, -1);
    expect_check("lowercase-family",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: alpha\n"
                 "    given-names: Ann\n",
                 4, -1);
    expect_check("uppercase-family",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: ALPHA\n"
                 "    given-names: Ann\n",
                 4, -1);
    expect_check("bad-indent",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "   - family-names: Alpha\n"
                 "    given-names: Ann\n",
                 4, -1);
    expect_check("duplicate-author",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n",
                 4, -1);
    expect_check("unsorted-authors",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Beta\n"
                 "    given-names: Bob\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n",
                 4, -1);
    expect_check("orcid-bad-checksum",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n"
                 "    orcid: https://orcid.org/"
                 "0000-0000-0000-0002\n",
                 4, -1);
    expect_check("orcid-bare-id",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n"
                 "    orcid: 0000-0000-0000-0001\n",
                 4, -1);
    expect_check("orcid-shared",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n"
                 "    orcid: https://orcid.org/"
                 "0000-0000-0000-0001\n"
                 "  - family-names: Beta\n"
                 "    given-names: Bob\n"
                 "    orcid: https://orcid.org/"
                 "0000-0000-0000-0001\n",
                 4, -1);
    expect_check("orcid-before-given",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    orcid: https://orcid.org/"
                 "0000-0000-0000-0001\n"
                 "    given-names: Ann\n",
                 4, -1);

    /* Refusals: optional values. */
    expect_check("bad-date-not-leap",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n"
                 "date-released: 2026-02-29\n",
                 5, -1);
    expect_check("bad-date-month",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n"
                 "date-released: 2026-13-01\n",
                 5, -1);
    expect_check("bad-doi-prefix",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n"
                 "doi: 11.5281/zenodo.1234567\n",
                 5, -1);
    expect_check("bad-doi-uppercase",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n"
                 "doi: 10.5281/Zenodo.1234567\n",
                 5, -1);
    expect_check("keywords-unsorted",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n"
                 "keywords: [beta, alpha]\n",
                 5, -1);
    expect_check("keywords-block-list",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n"
                 "keywords:\n"
                 "  - alpha\n",
                 6, -1);
    expect_check("license-lowercase",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n"
                 "license: mit\n",
                 5, -1);
    expect_check("license-unknown",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n"
                 "license: Proprietary\n",
                 5, -1);
    expect_check("url-http",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n"
                 "url: http://example.com/tool\n",
                 5, -1);
    expect_check("version-two-parts",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n"
                 "version: 1.2\n",
                 5, -1);
    expect_check("version-leading-zero",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n"
                 "version: 01.2.3\n",
                 5, -1);
    expect_check("version-suffix",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Tiny Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n"
                 "version: 1.2.3-alpha\n",
                 5, -1);

    /* Refusals: non-ASCII and expected bounds. */
    expect_check("raw-non-ascii",
                 "cff-version: 1.2.0\n"
                 "message: Please cite this work.\n"
                 "title: Caf\xc3\xa9 Tool\n"
                 "authors:\n"
                 "  - family-names: Alpha\n"
                 "    given-names: Ann\n",
                 4, -1);
    expect_check("exp-too-small", minimal, 3, -1);
    expect_check("exp-too-big", good,
                 CITATION_MAX_ENTRIES + 1, -1);

    if (failures != 0) {
        printf("citation_cff_strict_data48: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("citation_cff_strict_data48: all checks passed\n");
    return 0;
}
