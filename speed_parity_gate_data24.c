/* data-24: speed parity gate for Bangla-English pairs.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion posted in agi-lab
 * by data-24, leader permission #2003, owner explicitly approved
 * clone work / push despite flags 2026-12-30. Bangla fixtures are
 * own-written and owner-unreviewed; no borrowed corpus.
 *
 * Why: length (data-21), mass (data-20), area (data-22), volume
 * (data-23) and duration (data-19) have conversion gates, but
 * speed had none: "৩৬ কিমি/ঘণ্টা" rendered "36 metres per second"
 * keeps the digit plausible while the car goes 3.6x faster, and
 * "৫ মিটার/সেকেন্ড" rendered "5 km/h" slows it by the same factor.
 *
 * Method: sum integer speeds in canonical millimetres per hour
 * (mm/s = 3600, cm/s = 36000, km/h = 1000000, m/s = 3600000),
 * so conversions and compounds agree exactly in integers:
 * 36 km/h == 10 m/s, 5 m/s == 18 km/h, 100 cm/s == 1 m/s,
 * 1 m/s + 50 cm/s == 150 cm/s.
 * Recognised shapes (ASCII or Bangla digits, optional space):
 *   5 kilometres/kilometers per hour, 5 km/h, 5 kmh,
 *   5 metres/meters per second, 5 m/s,
 *   5 centimetres/centimeters per second, 5 cm/s,
 *   5 millimetres/millimeters per second, 5 mm/s,
 *   ৫ কিলোমিটার/ঘণ্টা, ৫ কিমি/ঘণ্টা, ৫ কিলোমিটার প্রতি ঘণ্টা,
 *   ৫ কিমি প্রতি ঘণ্টা, ৫ মিটার/সেকেন্ড, ৫ মিটার প্রতি সেকেন্ড,
 *   ৫ সেন্টিমিটার/সেকেন্ড, ৫ মিলিমিটার/সেকেন্ড
 * Bangla unit prefixes also match inside inflected forms
 * (e.g. কিমি/ঘণ্টায়). Leading zero, negative, or over-large
 * value is malformed.
 *
 * Classification (precedence top to bottom):
 *   HARD_INVALID_UTF8, HARD_TOO_LONG, HARD_EMPTY,
 *   REVIEW_MALFORMED, REVIEW_SPEED, OK (incl. no-speed pairs).
 * REVIEW is never rejection. Limits: total conflates separate
 * speeds with same sum; decimals/fractions not recognised
 * (glued to '.' or '/' and skipped, so decimal vs recognised
 * flags REVIEW_SPEED, never passes silently); imperial speed
 * (mph, miles per hour, মাইল) excluded; spelled-out numbers
 * invisible both sides; acceleration (m/s2) not recognised
 * because the unit is glued to a digit. Speed parity proves
 * nothing about whether the translation is right.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum verdict {
    V_OK = 0, V_REVIEW_SPEED, V_REVIEW_MALFORMED,
    V_HARD_EMPTY, V_HARD_TOO_LONG, V_HARD_INVALID_UTF8
};

#define MAX_SCAN 4096
#define MAX_TERMS 8
#define MAX_VALUE 100000000LL
#define MAX_TOTAL 9000000000000000LL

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

/* ASCII digit, or Bangla U+09E6..U+09EF (E0 A7 A6..AF). */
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
    /* Unit must not be glued to a longer word or digit, so
     * "5 km/hx", "5 m/s2" (acceleration) and "5 kmh2" never
     * match as speed. */
    if (pos + w < n) {
        unsigned char after = s[pos + w];
        if ((after >= 'a' && after <= 'z') ||
            (after >= 'A' && after <= 'Z') ||
            (after >= '0' && after <= '9'))
            return 0;
    }
    *width = w;
    return 1;
}

struct unit { const char *text; long long mm_per_hour; int ascii_ci; };
/* Longest forms first so "kilometres per hour" wins over "km/h"
 * style abbreviations and Bangla কিলোমিটার/ঘণ্টা wins over any
 * shorter prefix. */
static const struct unit UNITS[] = {
    {"kilometres per hour", 1000000LL, 1},
    {"kilometre per hour", 1000000LL, 1},
    {"kilometers per hour", 1000000LL, 1},
    {"kilometer per hour", 1000000LL, 1},
    {"centimetres per second", 36000LL, 1},
    {"centimetre per second", 36000LL, 1},
    {"centimeters per second", 36000LL, 1},
    {"centimeter per second", 36000LL, 1},
    {"millimetres per second", 3600LL, 1},
    {"millimetre per second", 3600LL, 1},
    {"millimeters per second", 3600LL, 1},
    {"millimeter per second", 3600LL, 1},
    {"metres per second", 3600000LL, 1},
    {"metre per second", 3600000LL, 1},
    {"meters per second", 3600000LL, 1},
    {"meter per second", 3600000LL, 1},
    {"km/h", 1000000LL, 1},
    {"kmh", 1000000LL, 1},
    {"cm/s", 36000LL, 1},
    {"mm/s", 3600LL, 1},
    {"m/s", 3600000LL, 1},
    {"কিলোমিটার প্রতি ঘণ্টা", 1000000LL, 0},
    {"কিমি প্রতি ঘণ্টা", 1000000LL, 0},
    {"কিলোমিটার/ঘণ্টা", 1000000LL, 0},
    {"কিমি/ঘণ্টা", 1000000LL, 0},
    {"সেন্টিমিটার প্রতি সেকেন্ড", 36000LL, 0},
    {"সেন্টিমিটার/সেকেন্ড", 36000LL, 0},
    {"মিলিমিটার প্রতি সেকেন্ড", 3600LL, 0},
    {"মিলিমিটার/সেকেন্ড", 3600LL, 0},
    {"মিটার প্রতি সেকেন্ড", 3600000LL, 0},
    {"মিটার/সেকেন্ড", 3600000LL, 0},
};

struct scan_result {
    long long total_mm_per_hour;
    int count;
    int malformed;
    int too_many;
};

static void scan_side(const char *text, size_t n,
                      struct scan_result *out)
{
    const unsigned char *s = (const unsigned char *)text;
    size_t i = 0;
    out->total_mm_per_hour = 0;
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
        if (d < 0) { i = start + 1; continue; }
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
        long long value = 0;
        int digits = 0;
        int first_digit = d;
        while (d >= 0) {
            if (value <= MAX_VALUE) value = value * 10 + d;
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
                value > MAX_VALUE ||
                value > MAX_TOTAL / UNITS[k].mm_per_hour ||
                out->total_mm_per_hour >
                    MAX_TOTAL - value * UNITS[k].mm_per_hour) {
                out->malformed = 1;
            } else if (out->count >= MAX_TERMS) {
                out->too_many = 1;
            } else {
                out->total_mm_per_hour +=
                    value * UNITS[k].mm_per_hour;
                out->count++;
            }
            i = j + uw;
            break;
        }
        if (!matched) continue;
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
    if (a.count == 0 || b.count == 0) return V_REVIEW_SPEED;
    if (a.total_mm_per_hour != b.total_mm_per_hour)
        return V_REVIEW_SPEED;
    return V_OK;
}

struct fixture {
    const char *bn;
    const char *en;
    enum verdict want;
    const char *name;
};

static const struct fixture FIXTURES[] = {
    {"গাড়ির গতি ৩৬ কিমি/ঘণ্টা।",
     "The car moves at 36 kilometres per hour.",
     V_OK, "same-kmh"},
    {"গাড়ির গতি ৩৬ কিমি/ঘণ্টা।",
     "The car moves at 10 metres per second.",
     V_OK, "kmh-to-ms"},
    {"বলটা ৫ মিটার/সেকেন্ড গতিতে গেল।",
     "The ball went at 18 km/h.", V_OK, "ms-to-kmh"},
    {"পোকাটা ১০০ সেন্টিমিটার/সেকেন্ড গেল।",
     "The insect went at 1 m/s.", V_OK, "cms-to-ms"},
    {"পোকাটা ১০০০ মিলিমিটার/সেকেন্ড গেল।",
     "The insect went at 100 cm/s.", V_OK, "mms-to-cms"},
    {"গতি ১ মিটার/সেকেন্ড ৫০ সেন্টিমিটার/সেকেন্ড বাড়ল।",
     "The speed rose by 150 centimetres per second.",
     V_OK, "compound-to-cms"},
    {"গাড়ির গতি ৪০ কিলোমিটার প্রতি ঘণ্টা।",
     "The car moves at 40 kmh.", V_OK, "proti-kmh-abbrev"},
    {"গাড়িটা ৩৬ কিমি/ঘণ্টায় চলছিল।",
     "The car was moving at 36 km/h.", V_OK, "inflected-kmh"},
    {"বলটা ৭ মিটার প্রতি সেকেন্ড গতিতে গেল।",
     "The ball went at 7 meters per second.",
     V_OK, "proti-ms-us-spelling"},
    {"আজ ভালো দিন।", "Today is a good day.", V_OK, "no-speed"},
    {"সে ৫ মিটার হাঁটল।", "He walked 5 metres.",
     V_OK, "length-not-speed"},
    {"ত্বরণ ৫ m/s2।", "The acceleration is 5 m/s2.",
     V_OK, "acceleration-not-speed"},
    {"গাড়ির গতি ৩৬ কিমি/ঘণ্টা।",
     "The car moves at 36 metres per second.",
     V_REVIEW_SPEED, "kmh-ms-swap"},
    {"বলটা ৫ মিটার/সেকেন্ড গতিতে গেল।",
     "The ball went at 5 km/h.", V_REVIEW_SPEED, "ms-kmh-swap"},
    {"গাড়ির গতি ৩৬ কিমি/ঘণ্টা।",
     "The car moves at 9 metres per second.",
     V_REVIEW_SPEED, "factor-wrong"},
    {"গাড়ির গতি ৩০ কিমি/ঘণ্টা।",
     "The car moves at 31 km/h.", V_REVIEW_SPEED, "off-by-one"},
    {"গাড়ির গতি ৩০ কিমি/ঘণ্টা।",
     "The car moves fast.", V_REVIEW_SPEED, "dropped"},
    {"গাড়িটা দ্রুত চলছিল।",
     "The car was moving at 30 km/h.", V_REVIEW_SPEED, "added"},
    {"গাড়ির গতি ১.৫ মিটার/সেকেন্ড।",
     "The car moves at 150 cm/s.",
     V_REVIEW_SPEED, "decimal-not-recognised"},
    {"গাড়ির গতি ০৩ কিমি/ঘণ্টা।",
     "The car moves at 3 km/h.",
     V_REVIEW_MALFORMED, "leading-zero-bn"},
    {"গাড়ির গতি ৩ কিমি/ঘণ্টা।",
     "The car moves at 03 km/h.",
     V_REVIEW_MALFORMED, "leading-zero-en"},
    {"গাড়ির গতি -৩ কিমি/ঘণ্টা।",
     "The car moves at -3 km/h.",
     V_REVIEW_MALFORMED, "negative-speed"},
    {"", "The car moves at 3 km/h.", V_HARD_EMPTY, "empty-bn"},
    {"গাড়ির গতি ৩ কিমি/ঘণ্টা।", "   ", V_HARD_EMPTY, "blank-en"},
    {NULL, "The car moves at 3 km/h.", V_HARD_EMPTY, "null-bn"},
    {"\xff", "The car moves at 3 km/h.",
     V_HARD_INVALID_UTF8, "invalid-utf8"},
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
    static char long_side[MAX_SCAN + 64];
    memset(long_side, 'a', sizeof(long_side) - 1);
    long_side[sizeof(long_side) - 1] = '\0';
    checks++;
    if (judge(long_side, "The car moves at 3 km/h.")
            != V_HARD_TOO_LONG) {
        failures++;
        printf("FAIL too-long\n");
    }
    checks++;
    if (judge("১ কিমি/ঘণ্টা ২ কিমি/ঘণ্টা ৩ কিমি/ঘণ্টা "
              "৪ কিমি/ঘণ্টা ৫ কিমি/ঘণ্টা ৬ কিমি/ঘণ্টা "
              "৭ কিমি/ঘণ্টা ৮ কিমি/ঘণ্টা ৯ কিমি/ঘণ্টা",
              "many") != V_HARD_TOO_LONG) {
        failures++;
        printf("FAIL too-many\n");
    }
    /* Exhaustive small conversion sweeps: n m/s == n*100 cm/s
     * (and n*100+1 cm/s never equals it); 18k km/h == 5k m/s.
     * Fixtures built by snprintf, judged through the same
     * public path. */
    for (int n = 1; n <= 50; n++) {
        char bn[128], en[128], en_bad[128];
        snprintf(bn, sizeof bn, "%d metres per second", n);
        snprintf(en, sizeof en, "%d centimetres per second",
                 n * 100);
        snprintf(en_bad, sizeof en_bad,
                 "%d centimetres per second", n * 100 + 1);
        checks += 2;
        if (judge(bn, en) != V_OK) {
            failures++;
            printf("FAIL sweep-ok n=%d\n", n);
        }
        if (judge(bn, en_bad) != V_REVIEW_SPEED) {
            failures++;
            printf("FAIL sweep-bad n=%d\n", n);
        }
    }
    for (int k = 1; k <= 20; k++) {
        char bn[128], en[128];
        snprintf(bn, sizeof bn, "%d km/h", 18 * k);
        snprintf(en, sizeof en, "%d m/s", 5 * k);
        checks++;
        if (judge(bn, en) != V_OK) {
            failures++;
            printf("FAIL sweep-kmh k=%d\n", k);
        }
    }
    printf("data-24 speed parity: %d checks, %d failures\n",
           checks, failures);
    if (failures != 0) return 1;
    printf("speed-parity-data24-ok\n");
    return 0;
}
