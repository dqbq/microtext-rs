/* data-02: phone / long-identifier contact-surface gate.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion agi-lab #1149,
 * leader permission #1138, owner explicitly approved whole team /
 * everyone pushes and clone work/push despite flags 2026-12-30.
 * Bangla fixtures are owner-unreviewed.
 *
 * Why: data-01 contact_surface_gate_data01.c guards URL/email and
 * explicitly does not catch phone numbers. A teaching row carrying
 * a phone number or a long account-like digit run can leak a real
 * person's contact/identifier details into training data and makes
 * otherwise-shared sentences look unique to duplicate checks.
 * Correct Bangla/English teaching rows need neither.
 *
 * Classification (counts kept apart, mask reports every reason):
 *   HARD_INTL     '+' then 7..15 digits, single space/'-' group
 *                 separators allowed, first digit non-zero.
 *   HARD_BD       Bangladeshi mobile shape 01[3-9] plus 8 digits,
 *                 plain (11 digits) or split 5<sep>6.
 *   HARD_GROUPED  (NNN) NNN-NNNN parenthesised area-code shape.
 *   HARD_LONG     a contiguous digit run of 10..15 digits that is
 *                 none of the above (account/identifier surface).
 *   REVIEW        a contiguous run of 7..9 digits, a run over 15
 *                 digits, or a >=7-digit fractional part after a
 *                 decimal point. Counted apart for owner review,
 *                 never hard: large numbers and decimals can be
 *                 legitimate teaching content.
 *   EMPTY / BAD_ARG  empty string / NULL refused, never a pass.
 *
 * Short runs (years, dates, times, counts, prices) pass. Byte
 * scanning is safe for the ASCII patterns here: UTF-8 multibyte
 * sequences never contain bytes below 0x80, so Bangla text cannot
 * false-trigger. Limits: Bangla-digit phone numbers are not
 * caught, obfuscated forms ("zero one seven ...") are not caught,
 * this does not validate UTF-8 (utf8_strict_ceng05 owns that),
 * does not prove a number is real/assigned, and is not yet wired
 * over the real data files.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

enum {
    PHONE_OK = 0,
    PHONE_EMPTY = 1u << 0,
    PHONE_BAD_ARG = 1u << 1,
    PHONE_HARD_INTL = 1u << 2,
    PHONE_HARD_BD = 1u << 3,
    PHONE_HARD_GROUPED = 1u << 4,
    PHONE_HARD_LONG = 1u << 5,
    PHONE_REVIEW = 1u << 6
};

typedef struct {
    unsigned mask;
    size_t intl;
    size_t bd_mobile;
    size_t grouped;
    size_t long_run;
    size_t review; /* counted apart, never hard */
} PhoneReport;

static int is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

/* Length of the digit run starting at s[i], or 0. */
static size_t digit_run(const char *s, size_t len, size_t i)
{
    size_t n = 0;
    while (i + n < len && is_digit((unsigned char)s[i + n]))
        n++;
    return n;
}

/* Bangladeshi mobile at s[i]: 01[3-9] + 8 digits, plain or 5<sep>6.
 * Returns the consumed length, or 0. Caller guarantees s[i] is a
 * digit; the character after the match must not be a digit. */
static size_t bd_mobile_len(const char *s, size_t len, size_t i)
{
    if (i + 5 > len || s[i] != '0' || s[i + 1] != '1' ||
        s[i + 2] < '3' || s[i + 2] > '9')
        return 0;
    if (digit_run(s, len, i) == 11)
        return 11;
    if (digit_run(s, len, i) == 5 && i + 5 < len &&
        (s[i + 5] == ' ' || s[i + 5] == '-') &&
        digit_run(s, len, i + 6) == 6)
        return 12;
    return 0;
}

/* (NNN) NNN-NNNN at s[i] == '('. Returns consumed length, or 0. */
static size_t grouped_len(const char *s, size_t len, size_t i)
{
    size_t j = i + 1;
    if (digit_run(s, len, j) != 3)
        return 0;
    j += 3;
    if (j >= len || s[j] != ')')
        return 0;
    j++;
    if (j < len && s[j] == ' ')
        j++;
    if (digit_run(s, len, j) != 3)
        return 0;
    j += 3;
    if (j >= len || (s[j] != ' ' && s[j] != '-'))
        return 0;
    j++;
    if (digit_run(s, len, j) != 4)
        return 0;
    return j + 4 - i;
}

/* International form at s[i] == '+': 7..15 digits with single
 * space/'-' separators between digit groups, first digit non-zero.
 * Returns consumed length and sets *digits, or 0 if not this shape
 * (a short '+' number such as +5 is ordinary teaching content). */
static size_t intl_len(const char *s, size_t len, size_t i,
                       size_t *digits)
{
    size_t j = i + 1, total = 0;
    *digits = 0;
    if (j >= len || s[j] < '1' || s[j] > '9')
        return 0;
    while (j < len) {
        if (is_digit((unsigned char)s[j])) {
            total++;
            j++;
        } else if ((s[j] == ' ' || s[j] == '-') && j + 1 < len &&
                   is_digit((unsigned char)s[j + 1]) &&
                   is_digit((unsigned char)s[j - 1])) {
            j++; /* separator inside the number */
        } else {
            break;
        }
    }
    *digits = total;
    if (total < 7 || total > 15)
        return 0;
    return j - i;
}

static PhoneReport scan_phone(const char *text)
{
    PhoneReport r;
    size_t len, i;
    r.mask = PHONE_OK;
    r.intl = 0;
    r.bd_mobile = 0;
    r.grouped = 0;
    r.long_run = 0;
    r.review = 0;
    if (text == NULL) {
        r.mask = PHONE_BAD_ARG;
        return r;
    }
    len = strlen(text);
    if (len == 0) {
        r.mask = PHONE_EMPTY;
        return r;
    }
    for (i = 0; i < len; i++) {
        size_t used, digits;
        if (text[i] == '+') {
            used = intl_len(text, len, i, &digits);
            if (used != 0) {
                r.intl++;
                r.mask |= PHONE_HARD_INTL;
                i += used - 1;
                continue;
            }
            if (digits > 15) {
                r.review++;
                r.mask |= PHONE_REVIEW;
            }
            continue;
        }
        if (text[i] == '(') {
            used = grouped_len(text, len, i);
            if (used != 0) {
                r.grouped++;
                r.mask |= PHONE_HARD_GROUPED;
                i += used - 1;
                continue;
            }
            continue;
        }
        if (!is_digit((unsigned char)text[i]))
            continue;
        used = bd_mobile_len(text, len, i);
        if (used != 0) {
            r.bd_mobile++;
            r.mask |= PHONE_HARD_BD;
            i += used - 1;
            continue;
        }
        digits = digit_run(text, len, i);
        if (digits >= 7) {
            int fractional = i >= 2 && text[i - 1] == '.' &&
                             is_digit((unsigned char)text[i - 2]);
            if (fractional || digits < 10 || digits > 15) {
                r.review++;
                r.mask |= PHONE_REVIEW;
            } else {
                r.long_run++;
                r.mask |= PHONE_HARD_LONG;
            }
        }
        i += digits - 1; /* consume the whole run exactly once */
    }
    return r;
}

struct fixture {
    const char *text;
    unsigned want_mask;
    size_t want_intl;
    size_t want_bd;
    size_t want_grouped;
    size_t want_long;
    size_t want_review;
};

static const struct fixture fixtures[] = {
    { "আমার বই আছে।", PHONE_OK, 0, 0, 0, 0, 0 },
    { "I have twelve books.", PHONE_OK, 0, 0, 0, 0, 0 },
    { "In 2026 I read 12 books.", PHONE_OK, 0, 0, 0, 0, 0 },
    { "The date 2026-12-30 is near.", PHONE_OK, 0, 0, 0, 0, 0 },
    { "The price is 1250 taka at 12:30.", PHONE_OK, 0, 0, 0, 0, 0 },
    { "It is +5 degrees today.", PHONE_OK, 0, 0, 0, 0, 0 },
    { "Room 101 is open.", PHONE_OK, 0, 0, 0, 0, 0 },
    { "Code 1234567 is an example.", PHONE_REVIEW, 0, 0, 0, 0, 1 },
    { "Value 3.1415926535 is shown.", PHONE_REVIEW, 0, 0, 0, 0, 1 },
    { "Number 1234567890123456 is long.", PHONE_REVIEW, 0, 0, 0, 0, 1 },
    { "Call +8801712345678 today.", PHONE_HARD_INTL, 1, 0, 0, 0, 0 },
    { "Call +880 1712-345678 today.", PHONE_HARD_INTL, 1, 0, 0, 0, 0 },
    { "Call +1 202 555 0147 today.", PHONE_HARD_INTL, 1, 0, 0, 0, 0 },
    { "Call 01712345678 today.", PHONE_HARD_BD, 0, 1, 0, 0, 0 },
    { "Call 01712-345678 today.", PHONE_HARD_BD, 0, 1, 0, 0, 0 },
    { "আমাকে 01812345678 নম্বরে ডাকুন।", PHONE_HARD_BD, 0, 1, 0, 0, 0 },
    { "Call (202) 555-0147 today.", PHONE_HARD_GROUPED, 0, 0, 1, 0, 0 },
    { "Account 1234567890 is listed.", PHONE_HARD_LONG, 0, 0, 0, 1, 0 },
    { "Code 01234567890 is listed.", PHONE_HARD_LONG, 0, 0, 0, 1, 0 },
    { "Call +8801712345678 or 01712345678.",
      PHONE_HARD_INTL | PHONE_HARD_BD, 1, 1, 0, 0, 0 },
    { "", PHONE_EMPTY, 0, 0, 0, 0, 0 },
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
    PhoneReport null_r;
    for (i = 0; i < n; i++) {
        PhoneReport got = scan_phone(fixtures[i].text);
        if (got.mask != fixtures[i].want_mask ||
            got.intl != fixtures[i].want_intl ||
            got.bd_mobile != fixtures[i].want_bd ||
            got.grouped != fixtures[i].want_grouped ||
            got.long_run != fixtures[i].want_long ||
            got.review != fixtures[i].want_review) {
            printf("FAIL fixture %zu: mask %u/%u intl %zu/%zu "
                   "bd %zu/%zu grouped %zu/%zu long %zu/%zu "
                   "review %zu/%zu\n",
                   i, got.mask, fixtures[i].want_mask,
                   got.intl, fixtures[i].want_intl,
                   got.bd_mobile, fixtures[i].want_bd,
                   got.grouped, fixtures[i].want_grouped,
                   got.long_run, fixtures[i].want_long,
                   got.review, fixtures[i].want_review);
            failures++;
        }
        if (got.mask & (PHONE_HARD_INTL | PHONE_HARD_BD |
                        PHONE_HARD_GROUPED | PHONE_HARD_LONG))
            hard++;
        else if (got.mask & PHONE_REVIEW)
            review++;
        else if (got.mask == PHONE_OK)
            ok++;
    }
    null_r = scan_phone(NULL);
    expect_long("null mask", (long)null_r.mask, (long)PHONE_BAD_ARG);
    /* Locked counts: adding a fixture must update these in the
     * same change, so a class can never silently empty out. */
    expect_long("total", (long)n, 21);
    expect_long("ok", (long)ok, 7);
    expect_long("review", (long)review, 3);
    expect_long("hard", (long)hard, 10);
    printf("data-02 phone-contact gate: total=%zu ok=%zu "
           "review=%zu hard=%zu\n", n, ok, review, hard);
    if (failures != 0) {
        printf("data-02 phone-contact gate: %d FAILURES\n", failures);
        return 1;
    }
    printf("phone-contact-gate-data02-ok\n");
    return 0;
}
