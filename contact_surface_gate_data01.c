/* data-01: URL / email contact-surface gate for Bangla/English rows.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion agi-lab #1119,
 * leader permission #1110, owner last #328, owner explicitly
 * approved whole team / everyone pushes and clone work/push
 * despite flags 2026-12-30. Bangla fixtures are owner-unreviewed.
 *
 * Why: existing gates guard script, digits, invisible surface,
 * composition, brackets and label leakage, but none guards contact
 * surface forms. A corpus row carrying a URL or an email address
 * teaches the model to emit links/addresses, can leak a real
 * person's contact details into training data, and makes exact
 * duplicate checks see a unique token where the sentence is
 * otherwise shared. That is a data-hygiene hole, not a language
 * feature: correct Bangla/English teaching rows need neither.
 *
 * Classification (counts kept apart, mask reports every reason):
 *   HARD_URL    http://, https:// or ftp:// (case-insensitive),
 *               or www. followed by a host character.
 *   HARD_EMAIL  local@domain.tld shape: non-empty local part,
 *               domain with a dot and a final label of at least
 *               two ASCII letters.
 *   REVIEW      a bare '@' that is not part of a valid email
 *               shape (e.g. "meet @ five"). Counted apart for
 *               owner review, never hard-rejected: '@' alone can
 *               be legitimate shorthand.
 *   EMPTY / BAD_ARG  empty string / NULL refused, never a pass.
 *
 * Byte scanning is safe here: every pattern byte is ASCII, and
 * UTF-8 multibyte sequences never contain bytes below 0x80, so
 * Bangla text cannot false-trigger. This gate does not validate
 * UTF-8 (utf8_strict_ceng05 owns that), does not prove a URL or
 * address is real/reachable, and does not catch obfuscated forms
 * ("name at example dot com"), phone numbers, or handles without
 * '@'. Not yet wired over the real data files.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

enum {
    CONTACT_OK = 0,
    CONTACT_EMPTY = 1u << 0,
    CONTACT_BAD_ARG = 1u << 1,
    CONTACT_HARD_URL = 1u << 2,
    CONTACT_HARD_EMAIL = 1u << 3,
    CONTACT_REVIEW_AT = 1u << 4
};

typedef struct {
    unsigned mask;
    size_t urls;
    size_t emails;
    size_t review_at; /* bare '@', counted apart, never hard */
} ContactReport;

static int is_alpha(unsigned char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

static int is_alnum(unsigned char c)
{
    return is_alpha(c) || (c >= '0' && c <= '9');
}

static unsigned char lower_of(unsigned char c)
{
    return (c >= 'A' && c <= 'Z') ? (unsigned char)(c - 'A' + 'a') : c;
}

/* Case-insensitive ASCII prefix test; pat must be lowercase. */
static int starts_ci(const char *s, const char *pat)
{
    size_t i;
    for (i = 0; pat[i] != '\0'; i++) {
        if (s[i] == '\0' ||
            lower_of((unsigned char)s[i]) != (unsigned char)pat[i])
            return 0;
    }
    return 1;
}

static int local_char(unsigned char c)
{
    return is_alnum(c) || c == '.' || c == '_' || c == '%' ||
           c == '+' || c == '-';
}

static int domain_char(unsigned char c)
{
    return is_alnum(c) || c == '.' || c == '-';
}

/* Valid email shape around s[at] == '@': local part immediately
 * left, domain immediately right containing a dot whose final
 * label is at least two letters; neither side may start or end
 * with a dot. */
static int email_shape(const char *s, size_t len, size_t at)
{
    size_t lo = at, hi = at + 1, i, last_dot = 0;
    int have_dot = 0;
    if (at == 0 || at + 1 >= len)
        return 0;
    while (lo > 0 && local_char((unsigned char)s[lo - 1]))
        lo--;
    while (hi < len && domain_char((unsigned char)s[hi]))
        hi++;
    if (lo == at || hi == at + 1)
        return 0;
    if (s[lo] == '.' || s[at - 1] == '.')
        return 0;
    if (s[at + 1] == '.' || s[at + 1] == '-' ||
        s[hi - 1] == '.' || s[hi - 1] == '-')
        return 0;
    for (i = at + 1; i < hi; i++) {
        if (s[i] == '.') {
            if (i + 1 < hi && s[i + 1] == '.')
                return 0; /* empty label */
            last_dot = i;
            have_dot = 1;
        }
    }
    if (!have_dot || hi - last_dot - 1 < 2)
        return 0;
    for (i = last_dot + 1; i < hi; i++) {
        if (!is_alpha((unsigned char)s[i]))
            return 0;
    }
    return 1;
}

static ContactReport scan_contact(const char *text)
{
    ContactReport r;
    size_t len, i;
    r.mask = CONTACT_OK;
    r.urls = 0;
    r.emails = 0;
    r.review_at = 0;
    if (text == NULL) {
        r.mask = CONTACT_BAD_ARG;
        return r;
    }
    len = strlen(text);
    if (len == 0) {
        r.mask = CONTACT_EMPTY;
        return r;
    }
    for (i = 0; i < len; i++) {
        if (starts_ci(text + i, "https://") ||
            starts_ci(text + i, "http://") ||
            starts_ci(text + i, "ftp://")) {
            r.urls++;
            r.mask |= CONTACT_HARD_URL;
        } else if (starts_ci(text + i, "www.") &&
                   i + 4 < len &&
                   is_alnum((unsigned char)text[i + 4])) {
            r.urls++;
            r.mask |= CONTACT_HARD_URL;
        }
        if (text[i] == '@') {
            if (email_shape(text, len, i)) {
                r.emails++;
                r.mask |= CONTACT_HARD_EMAIL;
            } else {
                r.review_at++;
                r.mask |= CONTACT_REVIEW_AT;
            }
        }
    }
    return r;
}

struct fixture {
    const char *text;
    unsigned want_mask;
    size_t want_urls;
    size_t want_emails;
    size_t want_review;
};

static const struct fixture fixtures[] = {
    { "আমার বই আছে।", CONTACT_OK, 0, 0, 0 },
    { "I have twelve books.", CONTACT_OK, 0, 0, 0 },
    { "Meet me at five.", CONTACT_OK, 0, 0, 0 },
    { "The www. prefix needs a host.", CONTACT_OK, 0, 0, 0 },
    { "Meet @ five.", CONTACT_REVIEW_AT, 0, 0, 1 },
    { "Write to a@b please.", CONTACT_REVIEW_AT, 0, 0, 1 },
    { "See https://example.com/page for details.",
      CONTACT_HARD_URL, 1, 0, 0 },
    { "Visit www.example.com today.", CONTACT_HARD_URL, 1, 0, 0 },
    { "SEE HTTPS://EXAMPLE.COM NOW.", CONTACT_HARD_URL, 1, 0, 0 },
    { "Write to reader@example.com please.",
      CONTACT_HARD_EMAIL, 0, 1, 0 },
    { "Mail a@b.co or see http://x.io today.",
      CONTACT_HARD_URL | CONTACT_HARD_EMAIL, 1, 1, 0 },
    { "আমাকে reader@example.com ঠিকানায় লিখুন।",
      CONTACT_HARD_EMAIL, 0, 1, 0 },
    { "", CONTACT_EMPTY, 0, 0, 0 },
};

static int failures;

static void expect_long(const char *what, long got, long want)
{
    if (got != want) {
        printf("FAIL %s: got %ld want %ld\n", what, got, want);
        failures++;
    }
}

int main(void)
{
    size_t n = sizeof fixtures / sizeof fixtures[0];
    size_t hard = 0, review = 0, ok = 0, i;
    ContactReport null_r;
    for (i = 0; i < n; i++) {
        ContactReport got = scan_contact(fixtures[i].text);
        if (got.mask != fixtures[i].want_mask ||
            got.urls != fixtures[i].want_urls ||
            got.emails != fixtures[i].want_emails ||
            got.review_at != fixtures[i].want_review) {
            printf("FAIL fixture %zu: mask %u/%u urls %zu/%zu "
                   "emails %zu/%zu review %zu/%zu\n",
                   i, got.mask, fixtures[i].want_mask,
                   got.urls, fixtures[i].want_urls,
                   got.emails, fixtures[i].want_emails,
                   got.review_at, fixtures[i].want_review);
            failures++;
        }
        if (got.mask & (CONTACT_HARD_URL | CONTACT_HARD_EMAIL))
            hard++;
        else if (got.mask & CONTACT_REVIEW_AT)
            review++;
        else if (got.mask == CONTACT_OK)
            ok++;
    }
    null_r = scan_contact(NULL);
    expect_long("null mask", (long)null_r.mask,
                (long)CONTACT_BAD_ARG);
    /* Locked counts: adding a fixture must update these in the
     * same change, so a class can never silently empty out. */
    expect_long("total", (long)n, 13);
    expect_long("ok", (long)ok, 4);
    expect_long("review", (long)review, 2);
    expect_long("hard", (long)hard, 6);
    printf("data-01 contact-surface gate: total=%zu ok=%zu "
           "review=%zu hard=%zu\n", n, ok, review, hard);
    if (failures != 0) {
        printf("data-01 contact-surface gate: %d FAILURES\n",
               failures);
        return 1;
    }
    printf("contact-surface-gate-data01-ok\n");
    return 0;
}
