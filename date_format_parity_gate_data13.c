/* data-13: date-format parity gate for Bangla-English pairs.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion agi-lab #1505,
 * confirmed #1519, leader permission brainGAS #1503, owner last
 * #328, owner explicitly approved whole team / everyone pushes /
 * clone work despite flags 2026-12-30. Bangla fixtures below are
 * own-written and owner-unreviewed; no borrowed corpus, no Python.
 *
 * Why: earlier pair gates compare length, digit value, polarity,
 * sentence count, unit/currency (data-11) and placeholders
 * (data-12), but none compares dates. "30 December 2026" rendered
 * as "December 13, 2026", or a date dropped entirely, keeps digit
 * count plausible and every other gate quiet, yet changes what
 * the pair says -- and teaches exactly that change. URL/email is
 * already covered by contact_surface_gate_data01.c and quote
 * pairing by bracket_quote_gate_data10.c, so this gate is dates.
 *
 * Method: extract dates from each side, canonicalise each to a
 * (year, month, day) triple, compare as a MULTISET (order may
 * differ with Bangla word order, duplicates may not). Digits may
 * be ASCII or Bangla (U+09E6..U+09EF), mixed forms included.
 * Recognised shapes:
 *   2026-12-30          ISO year-month-day (1-2 digit m/d allowed,
 *                       a following 'T' datetime is accepted)
 *   30 December 2026    day, month name, year (ordinal suffix
 *                       st/nd/rd/th allowed after the day)
 *   December 30, 2026   month name, day, optional comma, year
 * Month names: English full and abbreviated (jan..dec, sept),
 * ASCII case-insensitive, and own-written Bangla Gregorian month
 * names (january..december transliterations, owner-unreviewed).
 * A date-shaped token that is not a real Gregorian calendar date
 * (month 13, day 0, 31 April, 29 February in a non-leap year,
 * year 0) is malformed, on either side.
 *
 * Classification (precedence top to bottom):
 *   HARD_INVALID_UTF8   either side is not strict UTF-8.
 *   HARD_TOO_LONG       either side exceeds the bounded scan, or
 *                       carries more dates than the bound.
 *   HARD_EMPTY          either side is NULL, empty, whitespace.
 *   REVIEW_MALFORMED    a date-shaped but impossible date.
 *   REVIEW_DATE         canonical date multisets differ.
 *   OK                  multisets match, incl. no-date pairs.
 *
 * REVIEW is never rejection. Known limits, by design: slash/dot
 * numeric dates (30/12/2026) are NOT recognised, because D/M/Y
 * vs M/D/Y is ambiguous and guessing would manufacture parity;
 * day-month without a year and month-year without a day are not
 * dates here; Bangla (Bengali calendar) month names and weekday
 * names are not recognised; a correct calendar conversion still
 * flags, because this gate cannot prove it. Date parity proves
 * nothing about whether the surrounding translation is right.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum verdict {
    V_OK = 0,
    V_REVIEW_DATE,
    V_REVIEW_MALFORMED,
    V_HARD_INVALID_UTF8,
    V_HARD_EMPTY,
    V_HARD_TOO_LONG,
    V_COUNT
};

#define MAX_CPS 16384
#define MAX_DATES 64

struct date {
    int year;
    int month;
    int day;
};

struct side {
    struct date dates[MAX_DATES];
    size_t ndates;
    int invalid;
    int empty;
    int too_long;
    int malformed;
};

/* Strict UTF-8 decode of one codepoint. Returns bytes consumed,
 * or 0 on stray/truncated continuation, overlong form, surrogate,
 * or a codepoint above U+10FFFF. */
static size_t decode_cp(const unsigned char *s, size_t left,
                        uint32_t *cp)
{
    if (left == 0)
        return 0;
    unsigned char c = s[0];
    if (c < 0x80) {
        *cp = c;
        return 1;
    }
    size_t need;
    uint32_t val, min_val;
    if ((c & 0xE0) == 0xC0) {
        need = 2; val = c & 0x1F; min_val = 0x80;
    } else if ((c & 0xF0) == 0xE0) {
        need = 3; val = c & 0x0F; min_val = 0x800;
    } else if ((c & 0xF8) == 0xF0) {
        need = 4; val = c & 0x07; min_val = 0x10000;
    } else {
        return 0;
    }
    if (left < need)
        return 0;
    for (size_t i = 1; i < need; i++) {
        if ((s[i] & 0xC0) != 0x80)
            return 0;
        val = (val << 6) | (uint32_t)(s[i] & 0x3F);
    }
    if (val < min_val || val > 0x10FFFF ||
        (val >= 0xD800 && val <= 0xDFFF))
        return 0;
    *cp = val;
    return need;
}

static uint32_t fold_ascii(uint32_t cp)
{
    if (cp >= 'A' && cp <= 'Z')
        return cp + ('a' - 'A');
    return cp;
}

static int is_digit_cp(uint32_t cp)
{
    return (cp >= '0' && cp <= '9') ||
           (cp >= 0x09E6 && cp <= 0x09EF); /* Bangla digits */
}

static int digit_val(uint32_t cp)
{
    if (cp >= '0' && cp <= '9')
        return (int)(cp - '0');
    return (int)(cp - 0x09E6);
}

/* Letter-ish for boundary checks: ASCII letters and the Bangla
 * block (digits there are handled by is_digit_cp first). */
static int is_letter_cp(uint32_t cp)
{
    if ((cp >= 'a' && cp <= 'z') || (cp >= 'A' && cp <= 'Z'))
        return 1;
    if (cp >= 0x0980 && cp <= 0x09FF && !is_digit_cp(cp))
        return 1;
    return 0;
}

struct month_surface {
    const char *text;
    int month;
};

static const struct month_surface months[] = {
    { "january", 1 }, { "jan", 1 }, { "জানুয়ারি", 1 },
    { "february", 2 }, { "feb", 2 }, { "ফেব্রুয়ারি", 2 },
    { "march", 3 }, { "mar", 3 }, { "মার্চ", 3 },
    { "april", 4 }, { "apr", 4 }, { "এপ্রিল", 4 },
    { "may", 5 }, { "মে", 5 },
    { "june", 6 }, { "jun", 6 }, { "জুন", 6 },
    { "july", 7 }, { "jul", 7 }, { "জুলাই", 7 },
    { "august", 8 }, { "aug", 8 }, { "আগস্ট", 8 },
    { "september", 9 }, { "sept", 9 }, { "sep", 9 },
    { "সেপ্টেম্বর", 9 },
    { "october", 10 }, { "oct", 10 }, { "অক্টোবর", 10 },
    { "november", 11 }, { "nov", 11 }, { "নভেম্বর", 11 },
    { "december", 12 }, { "dec", 12 }, { "ডিসেম্বর", 12 },
};

/* Longest month name matching at cps[i], with a non-letter
 * boundary after it. Returns codepoints consumed, or 0. */
static size_t match_month(const uint32_t *cps, size_t n, size_t i,
                          int *month_out)
{
    size_t best = 0;
    int best_month = 0;
    for (size_t k = 0; k < sizeof months / sizeof months[0]; k++) {
        const unsigned char *s =
            (const unsigned char *)months[k].text;
        size_t left = strlen(months[k].text), j = i;
        int ok = 1;
        while (left > 0) {
            uint32_t cp = 0;
            size_t used = decode_cp(s, left, &cp);
            if (used == 0 || j >= n ||
                cps[j] != fold_ascii(cp)) {
                ok = 0;
                break;
            }
            s += used;
            left -= used;
            j++;
        }
        if (!ok || j - i <= best)
            continue;
        if (j < n && is_letter_cp(cps[j]))
            continue; /* month name buried in a longer word */
        best = j - i;
        best_month = months[k].month;
    }
    if (best > 0)
        *month_out = best_month;
    return best;
}

/* Parse 1..max digits at cps[i]. Fails (0) if none, or if a
 * further digit follows (never silently truncate a number). */
static size_t parse_digits(const uint32_t *cps, size_t n, size_t i,
                           size_t max, int *val_out)
{
    size_t j = i;
    int val = 0;
    while (j < n && j - i < max && is_digit_cp(cps[j])) {
        val = val * 10 + digit_val(cps[j]);
        j++;
    }
    if (j == i)
        return 0;
    if (j < n && is_digit_cp(cps[j]))
        return 0;
    *val_out = val;
    return j - i;
}

/* Parse exactly 4 digits (a year). */
static size_t parse_year(const uint32_t *cps, size_t n, size_t i,
                         int *val_out)
{
    if (i + 4 > n)
        return 0;
    int val = 0;
    for (size_t k = 0; k < 4; k++) {
        if (!is_digit_cp(cps[i + k]))
            return 0;
        val = val * 10 + digit_val(cps[i + k]);
    }
    if (i + 4 < n && is_digit_cp(cps[i + 4]))
        return 0;
    *val_out = val;
    return 4;
}

static size_t skip_spaces(const uint32_t *cps, size_t n, size_t i)
{
    size_t j = i;
    while (j < n && (cps[j] == ' ' || cps[j] == '\t'))
        j++;
    return j - i;
}

/* Optional English ordinal suffix after a day number. */
static size_t skip_ordinal(const uint32_t *cps, size_t n, size_t i)
{
    if (i + 2 > n)
        return 0;
    uint32_t a = cps[i], b = cps[i + 1];
    if ((a == 's' && b == 't') || (a == 'n' && b == 'd') ||
        (a == 'r' && b == 'd') || (a == 't' && b == 'h'))
        return 2;
    return 0;
}

static int days_in_month(int year, int month)
{
    static const int dim[12] = {
        31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };
    if (month < 1 || month > 12)
        return 0;
    if (month == 2 &&
        ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0))
        return 29;
    return dim[month - 1];
}

static void add_date(struct side *sd, int year, int month, int day)
{
    if (year < 1 || day < 1 || day > days_in_month(year, month)) {
        sd->malformed = 1;
        return;
    }
    if (sd->ndates >= MAX_DATES) {
        sd->too_long = 1;
        return;
    }
    sd->dates[sd->ndates].year = year;
    sd->dates[sd->ndates].month = month;
    sd->dates[sd->ndates].day = day;
    sd->ndates++;
}

/* After a year, the next codepoint must not glue the date to a
 * longer token; 'T' starts an ISO datetime and is allowed. */
static int year_boundary(const uint32_t *cps, size_t n, size_t i)
{
    if (i >= n)
        return 1;
    if (cps[i] == 't') /* folded 'T' */
        return 1;
    return !is_digit_cp(cps[i]) && !is_letter_cp(cps[i]);
}

/* Try ISO year-month-day at cps[i] (a digit). */
static size_t try_iso(struct side *sd, const uint32_t *cps, size_t n,
                      size_t i)
{
    int year = 0, month = 0, day = 0;
    size_t used = parse_year(cps, n, i, &year);
    if (used == 0)
        return 0;
    size_t j = i + used;
    if (j >= n || cps[j] != '-')
        return 0;
    used = parse_digits(cps, n, j + 1, 2, &month);
    if (used == 0)
        return 0;
    j = j + 1 + used;
    if (j >= n || cps[j] != '-')
        return 0;
    used = parse_digits(cps, n, j + 1, 2, &day);
    if (used == 0)
        return 0;
    j = j + 1 + used;
    if (!year_boundary(cps, n, j))
        return 0;
    add_date(sd, year, month, day);
    return j - i;
}

/* Try "30 December 2026" at cps[i] (a digit). */
static size_t try_day_month(struct side *sd, const uint32_t *cps,
                            size_t n, size_t i)
{
    int day = 0, month = 0, year = 0;
    size_t used = parse_digits(cps, n, i, 2, &day);
    if (used == 0)
        return 0;
    size_t j = i + used;
    j += skip_ordinal(cps, n, j);
    size_t sp = skip_spaces(cps, n, j);
    if (sp == 0)
        return 0;
    j += sp;
    used = match_month(cps, n, j, &month);
    if (used == 0)
        return 0;
    j += used;
    sp = skip_spaces(cps, n, j);
    if (sp == 0)
        return 0;
    j += sp;
    used = parse_year(cps, n, j, &year);
    if (used == 0)
        return 0;
    j += used;
    if (!year_boundary(cps, n, j))
        return 0;
    add_date(sd, year, month, day);
    return j - i;
}

/* Try "December 30, 2026" at cps[i] (a month name). */
static size_t try_month_day(struct side *sd, const uint32_t *cps,
                            size_t n, size_t i)
{
    int day = 0, month = 0, year = 0;
    size_t used = match_month(cps, n, i, &month);
    if (used == 0)
        return 0;
    size_t j = i + used;
    size_t sp = skip_spaces(cps, n, j);
    if (sp == 0)
        return 0;
    j += sp;
    used = parse_digits(cps, n, j, 2, &day);
    if (used == 0)
        return 0;
    j += used;
    j += skip_ordinal(cps, n, j);
    if (j < n && cps[j] == ',')
        j++;
    sp = skip_spaces(cps, n, j);
    if (sp == 0)
        return 0;
    j += sp;
    used = parse_year(cps, n, j, &year);
    if (used == 0)
        return 0;
    j += used;
    if (!year_boundary(cps, n, j))
        return 0;
    add_date(sd, year, month, day);
    return j - i;
}

static struct side scan_side(const char *text)
{
    static uint32_t cps[MAX_CPS];
    struct side sd;
    memset(&sd, 0, sizeof sd);
    sd.empty = 1;
    if (text == NULL)
        return sd;
    const unsigned char *s = (const unsigned char *)text;
    size_t left = strlen(text), n = 0;
    while (left > 0) {
        uint32_t cp = 0;
        size_t used = decode_cp(s, left, &cp);
        if (used == 0) {
            sd.invalid = 1;
            return sd;
        }
        if (n >= MAX_CPS) {
            sd.too_long = 1;
            return sd;
        }
        if (cp != ' ' && cp != '\t' && cp != '\n' && cp != '\r')
            sd.empty = 0;
        cps[n++] = fold_ascii(cp);
        s += used;
        left -= used;
    }
    size_t i = 0;
    while (i < n) {
        size_t used = 0;
        int start_ok = (i == 0) ||
                       (!is_digit_cp(cps[i - 1]) &&
                        !is_letter_cp(cps[i - 1]) &&
                        cps[i - 1] != '-');
        if (start_ok && is_digit_cp(cps[i])) {
            used = try_iso(&sd, cps, n, i);
            if (used == 0)
                used = try_day_month(&sd, cps, n, i);
        } else if (start_ok && is_letter_cp(cps[i])) {
            used = try_month_day(&sd, cps, n, i);
        }
        i += used ? used : 1;
    }
    return sd;
}

static int multiset_equal(const struct side *a, const struct side *b)
{
    if (a->ndates != b->ndates)
        return 0;
    int used[MAX_DATES];
    memset(used, 0, sizeof used);
    for (size_t i = 0; i < a->ndates; i++) {
        size_t j;
        for (j = 0; j < b->ndates; j++)
            if (!used[j] &&
                a->dates[i].year == b->dates[j].year &&
                a->dates[i].month == b->dates[j].month &&
                a->dates[i].day == b->dates[j].day)
                break;
        if (j == b->ndates)
            return 0;
        used[j] = 1;
    }
    return 1;
}

static enum verdict classify_pair(const char *bn, const char *en)
{
    struct side b = scan_side(bn);
    struct side e = scan_side(en);
    if (b.invalid || e.invalid)
        return V_HARD_INVALID_UTF8;
    if (b.too_long || e.too_long)
        return V_HARD_TOO_LONG;
    if (b.empty || e.empty)
        return V_HARD_EMPTY;
    if (b.malformed || e.malformed)
        return V_REVIEW_MALFORMED;
    if (!multiset_equal(&b, &e))
        return V_REVIEW_DATE;
    return V_OK;
}

struct fixture {
    const char *bn;
    const char *en;
    enum verdict want;
};

static const struct fixture fixtures[] = {
    /* Same date, three surface forms, Bangla digits included. */
    { "৩০ ডিসেম্বর ২০২৬", "30 December 2026", V_OK },
    { "৩০ ডিসেম্বর ২০২৬", "December 30, 2026", V_OK },
    { "৩০ ডিসেম্বর ২০২৬", "2026-12-30", V_OK },
    { "তারিখ 2026-12-30।", "The date is 30th December 2026.",
      V_OK },
    { "১ জানুয়ারি ২০২৭", "Jan 1, 2027", V_OK },
    /* Changed day, month, or year each flag. */
    { "৩০ ডিসেম্বর ২০২৬", "13 December 2026", V_REVIEW_DATE },
    { "৩০ ডিসেম্বর ২০২৬", "30 November 2026", V_REVIEW_DATE },
    { "৩০ ডিসেম্বর ২০২৬", "30 December 2025", V_REVIEW_DATE },
    /* Dropped date, and duplicated date, flag. */
    { "৩০ ডিসেম্বর ২০২৬ সভা", "The meeting", V_REVIEW_DATE },
    { "৩০ ডিসেম্বর ২০২৬ ও ৩০ ডিসেম্বর ২০২৬",
      "30 December 2026", V_REVIEW_DATE },
    /* Order may differ; the multiset may not. */
    { "১ জানুয়ারি ২০২৭ থেকে ৩০ ডিসেম্বর ২০২৬",
      "from 30 December 2026 to 1 January 2027", V_OK },
    { "লাল বই", "red book", V_OK },
    /* Leap day is real in 2024, impossible in 2026. */
    { "২৯ ফেব্রুয়ারি ২০২৪", "29 February 2024", V_OK },
    { "২৯ ফেব্রুয়ারি ২০২৬", "29 February 2026",
      V_REVIEW_MALFORMED },
    { "৩১ এপ্রিল ২০২৬", "31 April 2026", V_REVIEW_MALFORMED },
    { "তারিখ 2026-13-01", "date 2026-13-01",
      V_REVIEW_MALFORMED },
    { "তারিখ 2026-12-00", "date 2026-12-00",
      V_REVIEW_MALFORMED },
    /* ISO datetime still carries its date. */
    { "৩০ ডিসেম্বর ২০২৬", "2026-12-30T09:39:46", V_OK },
    /* Known-limit witness: slash dates are unrecognised on both
     * sides, so even different slash dates pass this gate. */
    { "তারিখ 30/12/2026", "date 12/30/2026", V_OK },
    /* Month-year and day-month alone are not dates here. */
    { "ডিসেম্বর ২০২৬", "December 2026", V_OK },
    { "\xE0\xA7 ৩০ ডিসেম্বর ২০২৬", "30 December 2026",
      V_HARD_INVALID_UTF8 },
    { "৩০ ডিসেম্বর ২০২৬", "30 December \xFF 2026",
      V_HARD_INVALID_UTF8 },
    { "", "30 December 2026", V_HARD_EMPTY },
    { "৩০ ডিসেম্বর ২০২৬", "   ", V_HARD_EMPTY },
    { NULL, "30 December 2026", V_HARD_EMPTY },
};

static int failures;

static void expect_dates(const char *text, size_t want)
{
    struct side sd = scan_side(text);
    if (sd.invalid || sd.ndates != want) {
        printf("FAIL dates: got %zu (invalid=%d) want %zu\n",
               sd.ndates, sd.invalid, want);
        failures++;
    }
}

int main(void)
{
    size_t counts[V_COUNT];
    memset(counts, 0, sizeof counts);
    size_t n = sizeof fixtures / sizeof fixtures[0];
    for (size_t i = 0; i < n; i++) {
        enum verdict got = classify_pair(fixtures[i].bn,
                                         fixtures[i].en);
        counts[got]++;
        if (got != fixtures[i].want) {
            printf("FAIL fixture %zu: got verdict %d want %d\n",
                   i, (int)got, (int)fixtures[i].want);
            failures++;
        }
    }
    /* Exact date-count witnesses, not just parity. */
    expect_dates("30 December 2026 and 2027-01-01", 2);
    expect_dates("কোনো তারিখ নেই", 0);
    expect_dates("December 2026", 0);
    expect_dates("30/12/2026", 0);
    /* Bounded scan refuses rather than truncating silently. */
    static char big[MAX_CPS + 2];
    memset(big, 'a', sizeof big - 1);
    if (classify_pair(big, "30 December 2026") !=
        V_HARD_TOO_LONG) {
        printf("FAIL too-long side not refused\n");
        failures++;
    } else {
        counts[V_HARD_TOO_LONG]++;
    }
    /* Non-vacuity: every verdict class must be exercised. */
    for (size_t v = 0; v < V_COUNT; v++)
        if (counts[v] == 0) {
            printf("FAIL verdict %zu never exercised\n", v);
            failures++;
        }
    if (failures != 0) {
        printf("date-format-parity-gate-data13: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("date-format-parity-gate-data13: %zu fixtures ok "
           "(ok=%zu review=%zu malformed=%zu invalid=%zu "
           "empty=%zu too_long=%zu)\n",
           n, counts[V_OK], counts[V_REVIEW_DATE],
           counts[V_REVIEW_MALFORMED], counts[V_HARD_INVALID_UTF8],
           counts[V_HARD_EMPTY], counts[V_HARD_TOO_LONG]);
    return 0;
}
