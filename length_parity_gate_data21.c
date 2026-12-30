/* data-21: length parity gate for Bangla-English pairs.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion agi-lab #1900,
 * leader permission #1894, owner explicitly approved clone
 * work / push despite flags 2026-12-30. Bangla fixtures below
 * are own-written and owner-unreviewed; no borrowed corpus.
 * Companion dialogue data: data/length-dialogue-v0.1-data21.md
 * (same provenance).
 *
 * Why: data-19 proved elapsed-duration arithmetic by canonical
 * seconds and data-20 proved mass arithmetic by canonical
 * milligrams, but length is still only a unit class in
 * data-11, which intentionally flags a correct conversion
 * (1 km = 1000 m) because it cannot prove the arithmetic.
 * "২ কিলোমিটার" rendered "2 metres", or a length dropped
 * entirely, keeps digits plausible while teaching a distance
 * wrong by a factor of 1000.
 *
 * Method: extract integer lengths from each side and sum them
 * in canonical millimetres (millimetre 1, centimetre 10,
 * metre 1000, kilometre 1000000), so conversions and compounds
 * agree: 1 m 50 cm == 150 cm, 2 km == 2000 m,
 * 500 mm + 500 mm == 1 m. Recognised shapes (ASCII or Bangla
 * digits, optional space before the unit):
 *   500 millimetres, 25 centimetres, 3 metres, 2 kilometres,
 *   500 mm, 25 cm, 3 m, 2 km (also -meter spellings)
 *   ৫০০ মিলিমিটার, ২৫ সেন্টিমিটার, ৩ মিটার, ২ কিলোমিটার
 * Bangla unit prefixes also match inside inflected forms.
 * A leading zero, a negative length, or an over-large value
 * is malformed: a human decides.
 *
 * Classification (precedence top to bottom):
 *   HARD_INVALID_UTF8   either side is not strict UTF-8.
 *   HARD_TOO_LONG       either side exceeds the bounded scan,
 *                       or carries more lengths than bound.
 *   HARD_EMPTY          either side is NULL, empty, whitespace.
 *   REVIEW_MALFORMED    leading zero, negative, over-large.
 *   REVIEW_LENGTH       canonical total millimetres differ.
 *   OK                  totals match, incl. no-length pairs.
 *
 * REVIEW is never rejection. Known limits, by design: the
 * total conflates separate lengths with the same sum; decimal
 * and fractional lengths (1.5 km, 1/2 m) are not recognised
 * -- the fractional part is glued to '.' or '/' and skipped,
 * so a decimal side against a recognised side flags
 * REVIEW_LENGTH, never passes silently; imperial units (mile,
 * yard, foot, inch, মাইল, ফুট, ইঞ্চি) are excluded; spelled-out
 * numbers ("two kilometres", "দুই কিলোমিটার") carry no digit
 * and are invisible on both sides; a bare "m" counts only
 * directly after a number, and "5 minutes" never matches it
 * because the unit must not be glued to a longer word.
 * Length parity proves nothing about whether the surrounding
 * translation is right.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum verdict {
    V_OK = 0,
    V_REVIEW_LENGTH,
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
    /* English unit words must not be glued to a longer word,
     * so "5 minutes" never matches the bare "m" unit. */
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
    long millimetres;
    int ascii_ci;
};
/* Longest forms first so "millimetres" wins over "mm"/"m". */
static const struct unit UNITS[] = {
    {"millimetres", 1L, 1},
    {"millimetre", 1L, 1},
    {"millimeters", 1L, 1},
    {"millimeter", 1L, 1},
    {"centimetres", 10L, 1},
    {"centimetre", 10L, 1},
    {"centimeters", 10L, 1},
    {"centimeter", 10L, 1},
    {"kilometres", 1000000L, 1},
    {"kilometre", 1000000L, 1},
    {"kilometers", 1000000L, 1},
    {"kilometer", 1000000L, 1},
    {"metres", 1000L, 1},
    {"metre", 1000L, 1},
    {"meters", 1000L, 1},
    {"meter", 1000L, 1},
    {"mm", 1L, 1},
    {"cm", 10L, 1},
    {"km", 1000000L, 1},
    {"m", 1000L, 1},
    {"মিলিমিটার", 1L, 0},
    {"সেন্টিমিটার", 10L, 0},
    {"কিলোমিটার", 1000000L, 0},
    {"মিটার", 1000L, 0},
};

struct scan_result {
    long total_millimetres;
    int count;
    int malformed;
    int too_many;
};

static void scan_side(const char *text, size_t n,
                      struct scan_result *out)
{
    const unsigned char *s = (const unsigned char *)text;
    size_t i = 0;
    out->total_millimetres = 0;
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
                out->total_millimetres += value * UNITS[k].millimetres;
                out->count++;
            }
            i = j + uw;
            break;
        }
        if (!matched) {
            /* Plain number: not a length, keep scanning. */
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
    if (a.count == 0 || b.count == 0) return V_REVIEW_LENGTH;
    if (a.total_millimetres != b.total_millimetres)
        return V_REVIEW_LENGTH;
    return V_OK;
}

struct fixture {
    const char *bn;
    const char *en;
    enum verdict want;
    const char *name;
};

static const struct fixture FIXTURES[] = {
    {"রাস্তাটা ৫ কিলোমিটার।", "The road is 5 kilometres.", V_OK, "same-km"},
    {"দড়িটা ৩ মিটার।", "The rope is 3 metres.", V_OK, "same-metres"},
    {"রাস্তাটা ২ কিলোমিটার।", "The road is 2000 metres.", V_OK, "km-to-metres"},
    {"উচ্চতা ১ মিটার ৫০ সেন্টিমিটার।", "The height is 150 centimetres.",
     V_OK, "compound-to-cm"},
    {"উচ্চতা ১৫০ সেন্টিমিটার।", "The height is 1 metre 50 centimetres.",
     V_OK, "cm-to-compound"},
    {"কাপড়টা ৩ মিটার।", "The cloth is 300 centimetres.", V_OK, "m-to-cm"},
    {"তারটা ১০০০ মিলিমিটার।", "The wire is 1 metre.", V_OK, "mm-to-metre"},
    {"ফিতাটা ২৫ সেন্টিমিটার।", "The ribbon is 250 millimetres.",
     V_OK, "cm-to-mm"},
    {"পথটা ১০ কিলোমিটার।", "The path is 10000 meters.", V_OK, "km-to-meters-us"},
    {"দড়ি ২ মিটার, ফিতা ৫০ সেন্টিমিটার।",
     "The ribbon is 50 centimetres and the rope is 2 metres.",
     V_OK, "reordered-pair"},
    {"পেরেকটা ৪৫ মিলিমিটার।", "The nail is 45 mm.", V_OK, "mm-abbrev"},
    {"বোর্ডটা ১২ সেন্টিমিটার।", "The board is 12 cm.", V_OK, "cm-abbrev"},
    {"ঘরটা ৭ মিটার।", "The room is 7 m.", V_OK, "m-abbrev"},
    {"সেতুটা ২ কিলোমিটারে শেষ।", "The bridge ends at 2 km.",
     V_OK, "inflected-km-abbrev"},
    {"আজ ভালো দিন।", "Today is a good day.", V_OK, "no-length"},
    {"সে বই পড়ছে।", "He is reading a book.", V_OK, "no-length-plain"},
    {"সে ৫ মিনিট অপেক্ষা করল।", "He waited 5 minutes.", V_OK, "minutes-not-metres"},
    {"রাস্তাটা ২ কিলোমিটার।", "The road is 2 metres.",
     V_REVIEW_LENGTH, "km-metre-swap"},
    {"দড়িটা ৩ মিটার।", "The rope is 4 metres.",
     V_REVIEW_LENGTH, "value-off-by-one"},
    {"দড়িটা ৩ মিটার।", "The rope is long.", V_REVIEW_LENGTH, "dropped"},
    {"দড়িটা লম্বা।", "The rope is 3 metres.", V_REVIEW_LENGTH, "added"},
    {"উচ্চতা ১ মিটার ৫০ সেন্টিমিটার।", "The height is 1 metre.",
     V_REVIEW_LENGTH, "compound-part-dropped"},
    {"রাস্তাটা ১.৫ কিলোমিটার।", "The road is 1500 metres.",
     V_REVIEW_LENGTH, "decimal-not-recognised"},
    {"রাস্তাটা ০২ কিলোমিটার।", "The road is 2 kilometres.",
     V_REVIEW_MALFORMED, "leading-zero-bn"},
    {"রাস্তাটা ২ কিলোমিটার।", "The road is 02 kilometres.",
     V_REVIEW_MALFORMED, "leading-zero-en"},
    {"দড়িটা -৩ মিটার।", "The rope is -3 metres.",
     V_REVIEW_MALFORMED, "negative-length"},
    {"", "The rope is 3 metres.", V_HARD_EMPTY, "empty-bn"},
    {"দড়িটা ৩ মিটার।", "   ", V_HARD_EMPTY, "blank-en"},
    {NULL, "The rope is 3 metres.", V_HARD_EMPTY, "null-bn"},
    {"\xff", "The rope is 3 metres.", V_HARD_INVALID_UTF8, "invalid-utf8"},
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
    if (judge(long_side, "The rope is 3 metres.") != V_HARD_TOO_LONG) {
        failures++;
        printf("FAIL too-long\n");
    }
    /* More lengths than the bound is HARD_TOO_LONG. */
    checks++;
    if (judge("১ মিটার ২ মিটার ৩ মিটার ৪ মিটার ৫ মিটার "
              "৬ মিটার ৭ মিটার ৮ মিটার ৯ মিটার",
              "many") != V_HARD_TOO_LONG) {
        failures++;
        printf("FAIL too-many\n");
    }
    printf("data-21 length parity: %d checks, %d failures\n",
           checks, failures);
    if (failures != 0) return 1;
    printf("length-parity-data21-ok\n");
    return 0;
}
