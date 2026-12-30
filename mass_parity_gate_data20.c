/* data-20: mass parity gate for Bangla-English pairs.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion agi-lab #1868,
 * leader permission #1862, owner explicitly approved clone
 * work / push despite flags 2026-12-30. Bangla fixtures below
 * are own-written and owner-unreviewed; no borrowed corpus.
 * Companion dialogue data: data/mass-dialogue-v0.1-data20.md
 * (same provenance).
 *
 * Why: data-11 counts unit classes and intentionally flags a
 * correct conversion (1 kg = 1000 g) because it cannot prove
 * the arithmetic; data-19 proved elapsed-duration arithmetic
 * by canonical seconds, but no gate proves mass arithmetic.
 * "২ কেজি" rendered "2 grams", or a mass dropped entirely,
 * keeps digits plausible while teaching a quantity wrong by
 * a factor of 1000.
 *
 * Method: extract integer masses from each side and sum them
 * in canonical milligrams (milligram 1, gram 1000, kilogram
 * 1000000, tonne 1000000000), so conversions and compounds
 * agree: 1 kg 500 g == 1500 g, 2 tonnes == 2000 kg,
 * 500 mg + 500 mg == 1 g. Recognised shapes (ASCII or Bangla
 * digits, optional space before the unit):
 *   500 milligrams, 250 grams, 2 kilograms, 1 tonne,
 *   500 mg, 250 g, 2 kg
 *   ৫০০ মিলিগ্রাম, ২৫০ গ্রাম, ২ কেজি, ২ কিলোগ্রাম, ১ টন
 * Bangla unit prefixes also match inside inflected forms.
 * A leading zero, a negative mass, or an over-large value
 * is malformed: a human decides.
 *
 * Classification (precedence top to bottom):
 *   HARD_INVALID_UTF8   either side is not strict UTF-8.
 *   HARD_TOO_LONG       either side exceeds the bounded scan,
 *                       or carries more masses than bound.
 *   HARD_EMPTY          either side is NULL, empty, whitespace.
 *   REVIEW_MALFORMED    leading zero, negative, over-large.
 *   REVIEW_MASS         canonical total milligrams differ.
 *   OK                  totals match, incl. no-mass pairs.
 *
 * REVIEW is never rejection. Known limits, by design: the
 * total conflates separate masses with the same sum; decimal
 * and fractional masses (1.5 kg, 1/2 kg) are not recognised
 * -- the fractional part is glued to '.' or '/' and skipped,
 * so a decimal side against a recognised side flags
 * REVIEW_MASS, never passes silently; imperial units (pound,
 * ounce, সের) are excluded; spelled-out numbers ("two kilos",
 * "দুই কেজি") carry no digit and are invisible on both sides;
 * গ্রাম also means village, but here it only counts directly
 * after a number. Mass parity proves nothing about whether
 * the surrounding translation is right.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum verdict {
    V_OK = 0,
    V_REVIEW_MASS,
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
    long milligrams;
    int ascii_ci;
};
/* Longest forms first so "milligrams" wins over "mg"/"g". */
static const struct unit UNITS[] = {
    {"milligrams", 1L, 1},
    {"milligram", 1L, 1},
    {"kilograms", 1000000L, 1},
    {"kilogram", 1000000L, 1},
    {"tonnes", 1000000000L, 1},
    {"tonne", 1000000000L, 1},
    {"grams", 1000L, 1},
    {"gram", 1000L, 1},
    {"mg", 1L, 1},
    {"kg", 1000000L, 1},
    {"g", 1000L, 1},
    {"মিলিগ্রাম", 1L, 0},
    {"কিলোগ্রাম", 1000000L, 0},
    {"কেজি", 1000000L, 0},
    {"গ্রাম", 1000L, 0},
    {"টন", 1000000000L, 0},
};

struct scan_result {
    long total_milligrams;
    int count;
    int malformed;
    int too_many;
};

static void scan_side(const char *text, size_t n,
                      struct scan_result *out)
{
    const unsigned char *s = (const unsigned char *)text;
    size_t i = 0;
    out->total_milligrams = 0;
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
                out->total_milligrams += value * UNITS[k].milligrams;
                out->count++;
            }
            i = j + uw;
            break;
        }
        if (!matched) {
            /* Plain number: not a mass, keep scanning. */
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
    if (a.count == 0 || b.count == 0) return V_REVIEW_MASS;
    if (a.total_milligrams != b.total_milligrams) return V_REVIEW_MASS;
    return V_OK;
}

struct fixture {
    const char *bn;
    const char *en;
    enum verdict want;
    const char *name;
};

static const struct fixture FIXTURES[] = {
    {"চাল ৫ কেজি কিনলাম।", "I bought 5 kilograms of rice.", V_OK, "same-kg"},
    {"চিনি ৫০০ গ্রাম।", "The sugar is 500 grams.", V_OK, "same-grams"},
    {"বস্তা ২ কেজি।", "The sack is 2000 grams.", V_OK, "kg-to-grams"},
    {"ওজন ১ কেজি ৫০০ গ্রাম।", "The weight is 1500 grams.", V_OK, "compound-to-grams"},
    {"ওজন ১৫০০ গ্রাম।", "The weight is 1 kilogram 500 grams.", V_OK, "grams-to-compound"},
    {"ট্রাক ২ টন বহন করে।", "The truck carries 2000 kilograms.", V_OK, "tonnes-to-kg"},
    {"ওষুধ ৫০০ মিলিগ্রাম।", "The medicine is 500 mg.", V_OK, "mg-abbrev"},
    {"ওষুধ ১০০০ মিলিগ্রাম।", "The medicine is 1 gram.", V_OK, "mg-to-gram"},
    {"আলু ৩ কিলোগ্রাম।", "The potatoes are 3 kg.", V_OK, "kilogram-word-to-abbrev"},
    {"ময়দা ২৫০ গ্রাম, চিনি ৭৫০ গ্রাম।",
     "The sugar is 750 grams and the flour is 250 grams.",
     V_OK, "reordered-pair"},
    {"সে ৪৫ গ্রামে শেষ করল।", "He finished with 45 g.", V_OK, "abbrev-g-inflected-bn"},
    {"ব্যাগ ১০ কেজিতে ভরা।", "The bag holds 10 kg.", V_OK, "inflected-kg"},
    {"আজ ভালো দিন।", "Today is a good day.", V_OK, "no-mass"},
    {"সে বই পড়ছে।", "He is reading a book.", V_OK, "no-mass-plain"},
    {"গ্রামে অনেক মানুষ।", "Many people live in the village.", V_OK, "gram-village-no-number"},
    {"বস্তা ২ কেজি।", "The sack is 2 grams.", V_REVIEW_MASS, "kg-gram-swap"},
    {"চাল ৫ কেজি।", "The rice is 6 kilograms.", V_REVIEW_MASS, "value-off-by-one"},
    {"চাল ৫ কেজি।", "The rice is heavy.", V_REVIEW_MASS, "dropped"},
    {"চাল ভারী।", "The rice is 5 kilograms.", V_REVIEW_MASS, "added"},
    {"ওজন ১ কেজি ৫০০ গ্রাম।", "The weight is 1 kilogram.", V_REVIEW_MASS, "compound-part-dropped"},
    {"ওজন ১.৫ কেজি।", "The weight is 1500 grams.", V_REVIEW_MASS, "decimal-not-recognised"},
    {"চাল ০৫ কেজি।", "The rice is 5 kilograms.", V_REVIEW_MALFORMED, "leading-zero-bn"},
    {"চাল ৫ কেজি।", "The rice is 05 kilograms.", V_REVIEW_MALFORMED, "leading-zero-en"},
    {"ওজন -৫ কেজি।", "The weight is -5 kilograms.", V_REVIEW_MALFORMED, "negative-mass"},
    {"", "The rice is 5 kilograms.", V_HARD_EMPTY, "empty-bn"},
    {"চাল ৫ কেজি।", "   ", V_HARD_EMPTY, "blank-en"},
    {NULL, "The rice is 5 kilograms.", V_HARD_EMPTY, "null-bn"},
    {"\xff", "The rice is 5 kilograms.", V_HARD_INVALID_UTF8, "invalid-utf8"},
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
    if (judge(long_side, "The rice is 5 kilograms.") != V_HARD_TOO_LONG) {
        failures++;
        printf("FAIL too-long\n");
    }
    /* More masses than the bound is HARD_TOO_LONG. */
    checks++;
    if (judge("১ গ্রাম ২ গ্রাম ৩ গ্রাম ৪ গ্রাম ৫ গ্রাম "
              "৬ গ্রাম ৭ গ্রাম ৮ গ্রাম ৯ গ্রাম",
              "many") != V_HARD_TOO_LONG) {
        failures++;
        printf("FAIL too-many\n");
    }
    printf("data-20 mass parity: %d checks, %d failures\n",
           checks, failures);
    if (failures != 0) return 1;
    printf("mass-parity-data20-ok\n");
    return 0;
}
