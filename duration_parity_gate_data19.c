/* data-19: elapsed-duration parity gate for Bangla-English pairs.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion agi-lab #1837,
 * leader permission brainGAS #1831, owner explicitly approved
 * clone work / push despite flags 2026-12-30. Bangla fixtures
 * below are own-written and owner-unreviewed; no borrowed
 * corpus. Companion dialogue data:
 * data/duration-dialogue-v0.1-data19.md (same provenance).
 *
 * Why: data-15 compares clock times (time of day), data-11 unit
 * classes without any time unit, data-18 temperatures, data-17
 * fractions, data-16 ordinals, data-09 negation -- but no gate
 * compares elapsed durations. "২ ঘণ্টা" rendered "2 minutes", or
 * a duration dropped entirely, keeps digits and clock times
 * plausible while teaching a quantity wrong by a factor of 60.
 *
 * Method: extract integer durations from each side and sum them
 * in canonical seconds (second 1, minute 60, hour 3600, day
 * 86400, week 604800), so conversions and compounds agree:
 * 1 hour 30 minutes == 90 minutes, 2 days == 48 hours,
 * 1 week == 7 days. Recognised shapes (ASCII or Bangla digits,
 * optional space before the unit):
 *   30 seconds, 5 minutes, 2 hours, 3 days, 1 week,
 *   45 sec, 10 min, 2 hrs
 *   ৩০ সেকেন্ড, ৫ মিনিট, ২ ঘণ্টা, ৩ দিন, ১ সপ্তাহ
 * Bangla unit prefixes also match inside inflected forms
 * (মিনিটে, সপ্তাহে). A leading zero, a negative duration, or an
 * over-large value is malformed: a human decides.
 *
 * Classification (precedence top to bottom):
 *   HARD_INVALID_UTF8   either side is not strict UTF-8.
 *   HARD_TOO_LONG       either side exceeds the bounded scan,
 *                       or carries more durations than bound.
 *   HARD_EMPTY          either side is NULL, empty, whitespace.
 *   REVIEW_MALFORMED    leading zero, negative, over-large.
 *   REVIEW_DURATION     canonical total seconds differ.
 *   OK                  totals match, incl. no-duration pairs.
 *
 * REVIEW is never rejection. Known limits, by design: the total
 * conflates separate durations with the same sum ("wait 10
 * minutes, then 20 minutes" vs "wait 30 minutes" passes);
 * decimal and fractional durations (1.5 hours, 1/2 hour) are not
 * recognised -- the fractional part is glued to '.' or '/' and
 * skipped, so a decimal side against a recognised side flags
 * REVIEW_DURATION, never passes silently; months and years are
 * excluded because their length varies; spelled-out numbers
 * ("two hours", "দুই ঘণ্টা") carry no digit and are invisible on
 * both sides. Duration parity proves nothing about whether the
 * surrounding translation is right.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum verdict {
    V_OK = 0,
    V_REVIEW_DURATION,
    V_REVIEW_MALFORMED,
    V_HARD_EMPTY,
    V_HARD_TOO_LONG,
    V_HARD_INVALID_UTF8
};

#define MAX_SCAN 4096
#define MAX_TERMS 8
#define MAX_VALUE 100000L

static int valid_utf8(const unsigned char *s, size_t n)
{
    size_t i = 0;
    while (i < n) {
        unsigned char c = s[i];
        uint32_t cp;
        size_t extra;
        if (c < 0x80) { i++; continue; }
        if ((c & 0xE0) == 0xC0) { cp = c & 0x1F; extra = 1; }
        else if ((c & 0xF0) == 0xE0) { cp = c & 0x0F; extra = 2; }
        else if ((c & 0xF8) == 0xF0) { cp = c & 0x07; extra = 3; }
        else return 0;
        if (i + extra >= n) return 0;
        for (size_t k = 1; k <= extra; k++) {
            unsigned char cc = s[i + k];
            if ((cc & 0xC0) != 0x80) return 0;
            cp = (cp << 6) | (cc & 0x3F);
        }
        if (extra == 1 && cp < 0x80) return 0;
        if (extra == 2 && cp < 0x800) return 0;
        if (extra == 3 && cp < 0x10000) return 0;
        if (cp > 0x10FFFF || (cp >= 0xD800 && cp <= 0xDFFF)) return 0;
        i += extra + 1;
    }
    return 1;
}

static int is_blank(const char *s, size_t n)
{
    for (size_t i = 0; i < n; i++)
        if (s[i] != ' ' && s[i] != '\t' && s[i] != '\n' && s[i] != '\r')
            return 0;
    return 1;
}

/* Digit at byte pos: ASCII, or Bangla U+09E6..U+09EF (E0 A7 A6..AF).
 * Returns value 0..9 and sets *width, or -1. */
static int digit_at(const unsigned char *s, size_t n, size_t pos,
                    size_t *width)
{
    if (pos >= n) return -1;
    if (s[pos] >= '0' && s[pos] <= '9') {
        *width = 1;
        return s[pos] - '0';
    }
    if (pos + 2 < n && s[pos] == 0xE0 && s[pos + 1] == 0xA7 &&
        s[pos + 2] >= 0xA6 && s[pos + 2] <= 0xAF) {
        *width = 3;
        return s[pos + 2] - 0xA6;
    }
    return -1;
}

static int match_bytes(const unsigned char *s, size_t n, size_t pos,
                       const char *word, size_t *width)
{
    size_t w = strlen(word);
    if (pos + w > n || memcmp(s + pos, word, w) != 0) return 0;
    *width = w;
    return 1;
}

static int match_ascii_ci(const unsigned char *s, size_t n, size_t pos,
                          const char *word, size_t *width)
{
    size_t w = strlen(word);
    if (pos + w > n) return 0;
    for (size_t k = 0; k < w; k++) {
        unsigned char a = s[pos + k];
        unsigned char b = (unsigned char)word[k];
        if (a >= 'A' && a <= 'Z') a = (unsigned char)(a - 'A' + 'a');
        if (b >= 'A' && b <= 'Z') b = (unsigned char)(b - 'A' + 'a');
        if (a != b) return 0;
    }
    /* English unit words must not be glued to a longer word. */
    if (pos + w < n) {
        unsigned char after = s[pos + w];
        if ((after >= 'a' && after <= 'z') ||
            (after >= 'A' && after <= 'Z'))
            return 0;
    }
    *width = w;
    return 1;
}

struct unit {
    const char *text;
    long seconds;
    int ascii_ci;
};
/* Longest forms first so "seconds" wins over "second"/"sec". */
static const struct unit UNITS[] = {
    {"seconds", 1L, 1},
    {"second", 1L, 1},
    {"minutes", 60L, 1},
    {"minute", 60L, 1},
    {"hours", 3600L, 1},
    {"hour", 3600L, 1},
    {"weeks", 604800L, 1},
    {"week", 604800L, 1},
    {"days", 86400L, 1},
    {"day", 86400L, 1},
    {"secs", 1L, 1},
    {"sec", 1L, 1},
    {"mins", 60L, 1},
    {"min", 60L, 1},
    {"hrs", 3600L, 1},
    {"hr", 3600L, 1},
    {"সেকেন্ড", 1L, 0},
    {"মিনিট", 60L, 0},
    {"ঘণ্টা", 3600L, 0},
    {"ঘন্টা", 3600L, 0},
    {"সপ্তাহ", 604800L, 0},
    {"দিন", 86400L, 0},
};

struct scan_result {
    long total_seconds;
    int count;
    int malformed;
    int too_many;
};

static void scan_side(const char *text, size_t n,
                      struct scan_result *out)
{
    const unsigned char *s = (const unsigned char *)text;
    size_t i = 0;
    out->total_seconds = 0;
    out->count = 0;
    out->malformed = 0;
    out->too_many = 0;
    while (i < n) {
        size_t w = 0;
        int negative = 0;
        size_t start = i;
        if (s[i] == '-' && digit_at(s, n, i + 1, &w) >= 0) {
            negative = 1;
            i++;
        }
        int d = digit_at(s, n, i, &w);
        if (d < 0) {
            i = start + 1;
            continue;
        }
        /* A digit glued to a letter, digit, '.', '/' or ':' is
         * not a fresh number start: it is part of a word, a
         * decimal/fraction tail, or a clock time (data-15). */
        if (start > 0) {
            unsigned char prev = s[start - 1];
            if ((prev >= 'a' && prev <= 'z') ||
                (prev >= 'A' && prev <= 'Z') ||
                (prev >= '0' && prev <= '9') ||
                prev == '.' || prev == '/' || prev == ':') {
                i = start + 1;
                continue;
            }
        }
        long value = 0;
        int digits = 0;
        int first_digit = d;
        while (d >= 0) {
            if (value <= MAX_VALUE)
                value = value * 10 + d;
            digits++;
            i += w;
            d = digit_at(s, n, i, &w);
        }
        size_t j = i;
        while (j < n && (s[j] == ' ' || s[j] == '\t')) j++;
        int matched = 0;
        for (size_t k = 0; k < sizeof(UNITS) / sizeof(UNITS[0]); k++) {
            size_t uw = 0;
            int hit = UNITS[k].ascii_ci
                ? match_ascii_ci(s, n, j, UNITS[k].text, &uw)
                : match_bytes(s, n, j, UNITS[k].text, &uw);
            if (!hit) continue;
            matched = 1;
            if (negative || (digits > 1 && first_digit == 0) ||
                value > MAX_VALUE) {
                out->malformed = 1;
            } else if (out->count >= MAX_TERMS) {
                out->too_many = 1;
            } else {
                out->total_seconds += value * UNITS[k].seconds;
                out->count++;
            }
            i = j + uw;
            break;
        }
        if (!matched) {
            /* Plain number: not a duration, keep scanning. */
            continue;
        }
    }
}

static enum verdict judge(const char *bn, const char *en)
{
    if (bn == NULL || en == NULL) return V_HARD_EMPTY;
    size_t bn_n = strlen(bn);
    size_t en_n = strlen(en);
    if (!valid_utf8((const unsigned char *)bn, bn_n) ||
        !valid_utf8((const unsigned char *)en, en_n))
        return V_HARD_INVALID_UTF8;
    if (bn_n > MAX_SCAN || en_n > MAX_SCAN) return V_HARD_TOO_LONG;
    if (is_blank(bn, bn_n) || is_blank(en, en_n)) return V_HARD_EMPTY;
    struct scan_result a, b;
    scan_side(bn, bn_n, &a);
    scan_side(en, en_n, &b);
    if (a.too_many || b.too_many) return V_HARD_TOO_LONG;
    if (a.malformed || b.malformed) return V_REVIEW_MALFORMED;
    if (a.count == 0 && b.count == 0) return V_OK;
    if (a.count == 0 || b.count == 0) return V_REVIEW_DURATION;
    if (a.total_seconds != b.total_seconds) return V_REVIEW_DURATION;
    return V_OK;
}

struct fixture {
    const char *bn;
    const char *en;
    enum verdict want;
    const char *name;
};

static const struct fixture FIXTURES[] = {
    {"আমি ৩০ মিনিট হাঁটলাম।", "I walked for 30 minutes.", V_OK, "same-minutes"},
    {"সে ২ ঘণ্টা পড়ল।", "He studied for 2 hours.", V_OK, "same-hours"},
    {"যাত্রা ২ ঘণ্টা।", "The trip takes 120 minutes.", V_OK, "hours-to-minutes"},
    {"কাজটা ১ ঘণ্টা ৩০ মিনিট লাগবে।", "The work will take 90 minutes.", V_OK, "compound-to-minutes"},
    {"অপেক্ষা ৯০ মিনিট।", "The wait is 1 hour 30 minutes.", V_OK, "minutes-to-compound"},
    {"ছুটি ২ দিন।", "The holiday is 48 hours.", V_OK, "days-to-hours"},
    {"কোর্স ১ সপ্তাহ।", "The course lasts 7 days.", V_OK, "week-to-days"},
    {"বিরতি ২ সপ্তাহ।", "The break is 14 days.", V_OK, "weeks-to-days"},
    {"৬০ সেকেন্ড অপেক্ষা করো।", "Wait 1 minute.", V_OK, "seconds-to-minute"},
    {"তিন মিনিট নয়, ৩ মিনিট।", "Not three minutes in words, 180 seconds.", V_OK, "minutes-to-seconds"},
    {"সকালে ২০ মিনিট, বিকেলে ৪০ মিনিট হাঁটলাম।",
     "I walked 40 minutes in the afternoon and 20 minutes in the morning.",
     V_OK, "reordered-pair"},
    {"সে ৪৫ সেকেন্ডে শেষ করল।", "He finished in 45 sec.", V_OK, "abbrev-sec-inflected-bn"},
    {"মিটিং ১০ মিনিটে শুরু।", "The meeting starts in 10 min.", V_OK, "abbrev-min"},
    {"ঘুম ৮ ঘণ্টা।", "Sleep is 8 hrs.", V_OK, "abbrev-hrs"},
    {"আজ ভালো দিন।", "Today is a good day.", V_OK, "unit-word-no-number"},
    {"সে বই পড়ছে।", "He is reading a book.", V_OK, "no-duration"},
    {"সভা ৯:৩০-এ।", "The meeting is at 9:30.", V_OK, "clock-time-not-duration"},
    {"যাত্রা ২ ঘণ্টা।", "The trip takes 2 minutes.", V_REVIEW_DURATION, "hour-minute-swap"},
    {"আমি ৩০ মিনিট হাঁটলাম।", "I walked for 31 minutes.", V_REVIEW_DURATION, "value-off-by-one"},
    {"ছুটি ২ দিন।", "The holiday is long.", V_REVIEW_DURATION, "dropped"},
    {"ছুটি লম্বা।", "The holiday is 2 days.", V_REVIEW_DURATION, "added"},
    {"কাজ ১ ঘণ্টা ৩০ মিনিট।", "The work takes 1 hour.", V_REVIEW_DURATION, "compound-part-dropped"},
    {"অপেক্ষা ১.৫ ঘণ্টা।", "The wait is 90 minutes.", V_REVIEW_DURATION, "decimal-not-recognised"},
    {"আমি ০৩০ মিনিট হাঁটলাম।", "I walked for 30 minutes.", V_REVIEW_MALFORMED, "leading-zero-bn"},
    {"আমি ৩০ মিনিট হাঁটলাম।", "I walked for 030 minutes.", V_REVIEW_MALFORMED, "leading-zero-en"},
    {"অপেক্ষা -৫ মিনিট।", "The wait is -5 minutes.", V_REVIEW_MALFORMED, "negative-duration"},
    {"", "I walked for 30 minutes.", V_HARD_EMPTY, "empty-bn"},
    {"আমি ৩০ মিনিট হাঁটলাম।", "   ", V_HARD_EMPTY, "blank-en"},
    {NULL, "I walked for 30 minutes.", V_HARD_EMPTY, "null-bn"},
    {"\xff", "I walked for 30 minutes.", V_HARD_INVALID_UTF8, "invalid-utf8"},
};

int main(void)
{
    int checks = 0;
    int failures = 0;
    for (size_t k = 0; k < sizeof(FIXTURES) / sizeof(FIXTURES[0]); k++) {
        enum verdict got = judge(FIXTURES[k].bn, FIXTURES[k].en);
        checks++;
        if (got != FIXTURES[k].want) {
            failures++;
            printf("FAIL %s: got %d want %d\n", FIXTURES[k].name,
                   (int)got, (int)FIXTURES[k].want);
        }
    }
    /* Bounded scan: an over-long side is HARD_TOO_LONG. */
    static char long_side[MAX_SCAN + 64];
    memset(long_side, 'a', sizeof(long_side) - 1);
    long_side[sizeof(long_side) - 1] = '\0';
    checks++;
    if (judge(long_side, "I walked for 30 minutes.") != V_HARD_TOO_LONG) {
        failures++;
        printf("FAIL too-long\n");
    }
    /* More durations than the bound is HARD_TOO_LONG. */
    checks++;
    if (judge("১ মিনিট ২ মিনিট ৩ মিনিট ৪ মিনিট ৫ মিনিট "
              "৬ মিনিট ৭ মিনিট ৮ মিনিট ৯ মিনিট",
              "many") != V_HARD_TOO_LONG) {
        failures++;
        printf("FAIL too-many\n");
    }
    printf("data-19 duration parity: %d checks, %d failures\n",
           checks, failures);
    if (failures != 0) return 1;
    printf("duration-parity-data19-ok\n");
    return 0;
}
