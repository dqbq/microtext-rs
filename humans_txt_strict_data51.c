/* humans_txt_strict_data51.c -- strict canonical
 * humans.txt guard (data-51).
 *
 * Owner approved whole-team push 2026-12-30; opinion
 * and claim posted in agi-lab before coding (leader
 * permission), batch forbidden, own slice only.
 * No local build/test, CI is judge.  No Bangla data
 * is added in this slice (nothing unreviewed) and no
 * external material is used; every witness below is
 * own-written synthetic text.
 *
 * Absence verified by code search on
 * dqbq/microtext-rs main at b35b2ed: "humans.txt"
 * and "humans_txt" each had zero hits, so no
 * humans.txt guard existed (data-50 had already
 * noted zero humans.txt hits at dc7e0e8).  Distinct
 * from data-50 ads.txt (authorised sellers),
 * data-49 security.txt (disclosure contacts),
 * data-48 CITATION.cff (citation manifest) and
 * data-46 robots.txt (crawler rules): this is the
 * credits file naming the people behind a site.
 * Real humans.txt is a loose convention: free-form
 * sections in any order, blank lines, arbitrary
 * keys, repeated keys, any spacing.  Everything
 * narrower here is this guard's canonical rule,
 * documented as such, not claimed as a host rule.
 *
 * Grammar: non-empty, every line LF-terminated
 * incl. last, no blank lines, no CR, printable
 * ASCII only, no tab, no leading or trailing
 * space, line <= 256 bytes.  Exactly three
 * sections in fixed order, each introduced by a
 * header line exactly:
 *   /* TEAM */
 *   /* THANKS */
 *   /* SITE */
 * Each section holds 1..16 entry lines, each
 * exactly "Key: value" (one colon, one space):
 *   key: 1..32 bytes, first [A-Z], rest
 *     [A-Za-z0-9-], no trailing '-', no "--".
 *   value: 1..160 bytes, first and last
 *     alphanumeric, printable ASCII, no double
 *     space, none of '#' '<' '>' '*' '/' in the
 *     value (so no comment or markup can hide in
 *     a value; a URL with slashes is refused in
 *     this canonical form, documented as such).
 * Keys within a section are strictly ascending
 * bytewise, so duplicate keys are refused and
 * each section is in one canonical order.  TEAM
 * must contain a Name entry and SITE must
 * contain a Software entry (a credits file
 * naming nobody and no software credits
 * nothing).  Total entries 3..48.
 *
 *   humans_check(in,len,exp_entries,out_entries):
 *     1 with output == expected on a strict
 *     buffer; -1, output untouched, on NULL,
 *     empty, expected out of bounds, count
 *     mismatch, or any breach.
 *   humans_get(in,len,section,key,out_off,out_len):
 *     1 after the whole buffer passes, with the
 *     span of the value for the exact key in the
 *     exact section ("TEAM"/"THANKS"/"SITE");
 *     -1, outputs untouched, otherwise or when
 *     the section/key is absent or invalid.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define HUM_MAX_LINE 256
#define HUM_MAX_PER_SECTION 16
#define HUM_MAX_ENTRIES 48
#define HUM_MAX_KEY 32
#define HUM_MAX_VALUE 160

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

static int key_valid(const char *s, size_t n)
{
    size_t i;
    if (n == 0 || n > HUM_MAX_KEY)
        return 0;
    if (!is_upper((unsigned char)s[0]))
        return 0;
    if (s[n - 1] == '-')
        return 0;
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (!is_alnum(c) && c != '-')
            return 0;
        if (i + 1 < n && s[i] == '-' && s[i + 1] == '-')
            return 0;
    }
    return 1;
}

static int value_valid(const char *s, size_t n)
{
    size_t i;
    if (n == 0 || n > HUM_MAX_VALUE)
        return 0;
    if (!is_alnum((unsigned char)s[0]) ||
        !is_alnum((unsigned char)s[n - 1]))
        return 0;
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (c < 0x20 || c > 0x7e)
            return 0;
        if (c == '#' || c == '<' || c == '>' ||
            c == '*' || c == '/')
            return 0;
        if (i + 1 < n && s[i] == ' ' && s[i + 1] == ' ')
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

static const char *const hum_headers[3] = {
    "/* TEAM */", "/* THANKS */", "/* SITE */"
};
static const char *const hum_sections[3] = {
    "TEAM", "THANKS", "SITE"
};

/* Parse and validate the whole buffer.  On success
 * returns 1 and stores the entry count; when
 * want_section >= 0, also stores the value span of
 * want_key in that section and returns 1 only if
 * present.  On any breach returns -1, stores
 * nothing. */
static int humans_parse(const char *in, size_t len,
                        int want_section,
                        const char *want_key,
                        size_t *out_entries,
                        size_t *out_off, size_t *out_len)
{
    size_t pos = 0, entries = 0;
    size_t found_off = 0, found_len = 0;
    size_t want_key_len = want_key ? strlen(want_key) : 0;
    int section, found = 0;

    if (in == NULL || len == 0)
        return -1;
    if (in[len - 1] != '\n')
        return -1;

    for (section = 0; section < 3; section++) {
        size_t start, line_len, header_len;
        size_t prev_off = 0, prev_len = 0;
        size_t in_section = 0;
        int seen_required = 0;

        /* Header line, exactly. */
        if (pos >= len)
            return -1;
        start = pos;
        while (pos < len && in[pos] != '\n')
            pos++;
        if (pos >= len)
            return -1; /* no LF: last-line check above
                          makes this unreachable, kept
                          for safety */
        line_len = pos - start;
        pos++; /* skip the LF */
        header_len = strlen(hum_headers[section]);
        if (line_len != header_len ||
            memcmp(in + start, hum_headers[section],
                   header_len) != 0)
            return -1;

        /* Entry lines until the next header or EOF.
         * A line starting with '/' can only be a
         * header, so it ends this section; the
         * outer loop then demands the exact next
         * header, refusing wrong order, repeats
         * and unknown sections. */
        while (pos < len && in[pos] != '/') {
            size_t i, colon;
            const char *s;
            int have_colon = 0;

            start = pos;
            while (pos < len && in[pos] != '\n')
                pos++;
            line_len = pos - start;
            pos++; /* skip the LF */
            if (line_len == 0 || line_len > HUM_MAX_LINE)
                return -1;
            s = in + start;
            if (s[0] == ' ' || s[line_len - 1] == ' ')
                return -1;
            for (i = 0; i < line_len; i++) {
                unsigned char c = (unsigned char)s[i];
                if (c < 0x20 || c > 0x7e)
                    return -1; /* CR, tab, DEL, non-ASCII */
            }

            /* Exactly "Key: value": first colon is
             * the separator, followed by one space
             * then a non-space; the key itself
             * holds no colon or space (key_valid). */
            colon = 0;
            for (i = 0; i < line_len; i++) {
                if (s[i] == ':') {
                    colon = i;
                    have_colon = 1;
                    break;
                }
            }
            if (!have_colon)
                return -1;
            if (colon + 2 >= line_len ||
                s[colon + 1] != ' ' ||
                s[colon + 2] == ' ')
                return -1;
            if (!key_valid(s, colon))
                return -1;
            if (!value_valid(s + colon + 2,
                             line_len - colon - 2))
                return -1;

            in_section++;
            if (in_section > HUM_MAX_PER_SECTION)
                return -1;
            if (in_section > 1 &&
                !ascending(in + prev_off, prev_len,
                           s, colon))
                return -1; /* duplicate/unsorted key */
            prev_off = start;
            prev_len = colon;

            if (section == 0 && colon == 4 &&
                memcmp(s, "Name", 4) == 0)
                seen_required = 1;
            if (section == 2 && colon == 8 &&
                memcmp(s, "Software", 8) == 0)
                seen_required = 1;

            if (want_section == section && !found &&
                colon == want_key_len &&
                memcmp(s, want_key, want_key_len) == 0) {
                found = 1;
                found_off = start + colon + 2;
                found_len = line_len - colon - 2;
            }
            entries++;
        }

        if (in_section == 0)
            return -1; /* empty section */
        if ((section == 0 || section == 2) &&
            !seen_required)
            return -1;
    }

    if (pos != len)
        return -1; /* trailing header or junk */
    if (entries < 3 || entries > HUM_MAX_ENTRIES)
        return -1;
    if (want_section >= 0 && !found)
        return -1;
    if (out_entries != NULL)
        *out_entries = entries;
    if (want_section >= 0) {
        *out_off = found_off;
        *out_len = found_len;
    }
    return 1;
}

static int humans_check(const char *in, size_t len,
                        size_t exp_entries,
                        size_t *out_entries)
{
    size_t entries = 0;
    if (out_entries == NULL)
        return -1;
    if (exp_entries < 3 || exp_entries > HUM_MAX_ENTRIES)
        return -1;
    if (humans_parse(in, len, -1, NULL, &entries,
                     NULL, NULL) != 1)
        return -1;
    if (entries != exp_entries)
        return -1;
    *out_entries = entries;
    return 1;
}

static int humans_get(const char *in, size_t len,
                      const char *section,
                      const char *key,
                      size_t *out_off, size_t *out_len)
{
    size_t off = 0, vlen = 0;
    int want_section = -1, i;
    if (section == NULL || key == NULL ||
        out_off == NULL || out_len == NULL)
        return -1;
    for (i = 0; i < 3; i++) {
        if (strcmp(section, hum_sections[i]) == 0)
            want_section = i;
    }
    if (want_section < 0)
        return -1;
    if (!key_valid(key, strlen(key)))
        return -1;
    if (humans_parse(in, len, want_section, key, NULL,
                     &off, &vlen) != 1)
        return -1;
    *out_off = off;
    *out_len = vlen;
    return 1;
}

static int failures = 0;

static void expect_check(const char *name, const char *buf,
                         size_t exp_entries, int want)
{
    size_t r = 777;
    int got = humans_check(buf, buf ? strlen(buf) : 0,
                           exp_entries, &r);
    if (got != want) {
        printf("FAIL %s: check got %d want %d\n", name, got,
               want);
        failures++;
        return;
    }
    if (want == 1 && r != exp_entries) {
        printf("FAIL %s: entries %zu want %zu\n", name, r,
               exp_entries);
        failures++;
    }
    if (want == -1 && r != 777) {
        printf("FAIL %s: output touched on refusal\n", name);
        failures++;
    }
}

static void expect_get(const char *name, const char *buf,
                       const char *section, const char *key,
                       const char *want)
{
    size_t off = 777, vlen = 888;
    int got = humans_get(buf, strlen(buf), section, key,
                         &off, &vlen);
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
        "/* TEAM */\n"
        "Contact: ada@example.com\n"
        "Name: Ada Example\n"
        "Role: Engineer\n"
        "/* THANKS */\n"
        "Name: Grace Example\n"
        "Project: Example Library\n"
        "/* SITE */\n"
        "Language: English\n"
        "Last-Update: 2026-12-30\n"
        "Software: MicroText\n"
        "Standards: HTML5\n";
    static const char minimal[] =
        "/* TEAM */\n"
        "Name: Ada Example\n"
        "/* THANKS */\n"
        "Name: Grace Example\n"
        "/* SITE */\n"
        "Software: MicroText\n";

    expect_check("good", good, 9, 1);
    expect_check("good-count-mismatch", good, 8, -1);
    expect_check("minimal", minimal, 3, 1);
    expect_check("value-with-colon-time",
                 "/* TEAM */\n"
                 "Name: Ada Example\n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText 22:37\n",
                 3, 1);
    expect_check("value-hyphen-apostrophe",
                 "/* TEAM */\n"
                 "Name: Ada O'Brien-Smith\n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n",
                 3, 1);

    expect_get("get-team-name", good, "TEAM", "Name",
               "Ada Example");
    expect_get("get-thanks-name", good, "THANKS", "Name",
               "Grace Example");
    expect_get("get-site-software", good, "SITE",
               "Software", "MicroText");
    expect_get("get-absent-key", good, "TEAM", "Twitter",
               NULL);
    expect_get("get-wrong-section", good, "SITE", "Role",
               NULL);
    expect_get("get-invalid-section", good, "team", "Name",
               NULL);
    expect_get("get-unknown-section", good, "CREDITS",
               "Name", NULL);
    expect_get("get-invalid-key", good, "TEAM", "name",
               NULL);
    expect_get("get-empty-key", good, "TEAM", "", NULL);

    expect_check("null", NULL, 3, -1);
    expect_check("empty", "", 3, -1);
    expect_check("exp-too-small", minimal, 2, -1);
    expect_check("exp-too-big", minimal, 49, -1);
    expect_check("no-final-lf",
                 "/* TEAM */\n"
                 "Name: Ada Example\n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText",
                 3, -1);
    expect_check("crlf",
                 "/* TEAM */\r\n"
                 "Name: Ada Example\n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n",
                 3, -1);
    expect_check("blank-line",
                 "/* TEAM */\n"
                 "\n"
                 "Name: Ada Example\n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n",
                 3, -1);
    expect_check("missing-thanks",
                 "/* TEAM */\n"
                 "Name: Ada Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n",
                 3, -1);
    expect_check("sections-out-of-order",
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* TEAM */\n"
                 "Name: Ada Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n",
                 3, -1);
    expect_check("repeated-section",
                 "/* TEAM */\n"
                 "Name: Ada Example\n"
                 "/* TEAM */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n",
                 3, -1);
    expect_check("unknown-section",
                 "/* TEAM */\n"
                 "Name: Ada Example\n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n"
                 "/* EXTRA */\n"
                 "Name: Extra Example\n",
                 4, -1);
    expect_check("empty-section",
                 "/* TEAM */\n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n",
                 3, -1);
    expect_check("header-no-spaces",
                 "/*TEAM*/\n"
                 "Name: Ada Example\n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n",
                 3, -1);
    expect_check("header-lowercase",
                 "/* team */\n"
                 "Name: Ada Example\n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n",
                 3, -1);
    expect_check("team-without-name",
                 "/* TEAM */\n"
                 "Role: Engineer\n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n",
                 3, -1);
    expect_check("site-without-software",
                 "/* TEAM */\n"
                 "Name: Ada Example\n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Language: English\n",
                 3, -1);
    expect_check("duplicate-key",
                 "/* TEAM */\n"
                 "Name: Ada Example\n"
                 "Name: Grace Example\n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n",
                 4, -1);
    expect_check("unsorted-keys",
                 "/* TEAM */\n"
                 "Role: Engineer\n"
                 "Name: Ada Example\n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n",
                 4, -1);
    expect_check("lowercase-key",
                 "/* TEAM */\n"
                 "name: Ada Example\n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n",
                 3, -1);
    expect_check("key-with-space",
                 "/* TEAM */\n"
                 "Full Name: Ada Example\n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n",
                 3, -1);
    expect_check("key-trailing-hyphen",
                 "/* TEAM */\n"
                 "Name-: Ada Example\n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n",
                 3, -1);
    expect_check("no-space-after-colon",
                 "/* TEAM */\n"
                 "Name:Ada Example\n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n",
                 3, -1);
    expect_check("double-space-after-colon",
                 "/* TEAM */\n"
                 "Name:  Ada Example\n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n",
                 3, -1);
    expect_check("space-before-colon",
                 "/* TEAM */\n"
                 "Name : Ada Example\n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n",
                 3, -1);
    expect_check("empty-value",
                 "/* TEAM */\n"
                 "Name: \n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n",
                 3, -1);
    expect_check("value-double-space",
                 "/* TEAM */\n"
                 "Name: Ada  Example\n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n",
                 3, -1);
    expect_check("value-trailing-space",
                 "/* TEAM */\n"
                 "Name: Ada Example \n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n",
                 3, -1);
    expect_check("value-url-slashes",
                 "/* TEAM */\n"
                 "Name: Ada Example\n"
                 "Site: https://example.com\n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n",
                 4, -1);
    expect_check("value-comment",
                 "/* TEAM */\n"
                 "Name: Ada Example # lead\n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n",
                 3, -1);
    expect_check("value-markup",
                 "/* TEAM */\n"
                 "Name: <b>Ada</b> Example\n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n",
                 3, -1);
    expect_check("tab-in-value",
                 "/* TEAM */\n"
                 "Name: Ada\tExample\n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n",
                 3, -1);
    expect_check("entry-before-first-header",
                 "Name: Ada Example\n"
                 "/* TEAM */\n"
                 "Name: Ada Example\n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n",
                 4, -1);
    expect_check("comment-line",
                 "/* TEAM */\n"
                 "# the team\n"
                 "Name: Ada Example\n"
                 "/* THANKS */\n"
                 "Name: Grace Example\n"
                 "/* SITE */\n"
                 "Software: MicroText\n",
                 3, -1);

    if (failures != 0) {
        printf("humans_txt_strict_data51: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("humans_txt_strict_data51: ok\n");
    return 0;
}
