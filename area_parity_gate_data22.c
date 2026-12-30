/* data-22: area parity gate for Bangla-English pairs.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion + correction posted
 * in agi-lab by data-22, leader permission #1925, owner explicitly
 * approved clone work / push despite flags 2026-12-30. Bangla
 * fixtures are own-written and owner-unreviewed; no borrowed corpus.
 *
 * Why: data-21 proved length arithmetic in canonical millimetres,
 * but area (length squared) had no gate: no area file existed, and
 * data-11 unit classes do not prove conversions. "২ বর্গকিলোমিটার"
 * rendered "2 square metres" keeps the digit plausible while the
 * land shrinks by a factor of 1,000,000.
 *
 * Method: sum integer areas in canonical square millimetres
 * (sq cm = 100, sq m = 1000000, hectare = 10000 sq m,
 * sq km = 1000000 sq m), so conversions and compounds agree:
 * 1 sq km == 100 hectares, 2 sq m == 20000 sq cm,
 * 1 sq m 5000 sq cm == 15000 sq cm.
 * Recognised shapes (ASCII or Bangla digits, optional space):
 *   5 square millimetres/centimetres/metres/kilometres (+ -meter),
 *   5 sq mm/cm/m/km, 5 mm2/cm2/m2/km2, 3 hectares, 3 ha,
 *   ৫ বর্গমিলিমিটার, ৫ বর্গসেন্টিমিটার, ৫ বর্গমিটার,
 *   ৫ বর্গকিলোমিটার, ৩ হেক্টর
 * Bangla unit prefixes also match inside inflected forms.
 * Leading zero, negative, or over-large value is malformed.
 *
 * Classification (precedence top to bottom):
 *   HARD_INVALID_UTF8, HARD_TOO_LONG, HARD_EMPTY,
 *   REVIEW_MALFORMED, REVIEW_AREA, OK (incl. no-area pairs).
 * REVIEW is never rejection. Limits: total conflates separate
 * areas with same sum; decimals/fractions not recognised (glued
 * to '.' or '/' and skipped, so decimal vs recognised flags
 * REVIEW_AREA, never passes silently); imperial area (acre,
 * sq ft, একর) excluded; spelled-out numbers invisible both
 * sides; superscript-two forms (m²) not recognised. Area parity
 * proves nothing about whether the translation is right.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum verdict {
    V_OK = 0, V_REVIEW_AREA, V_REVIEW_MALFORMED,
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
     * "5 hectaresx" and "5 m22" never match. A trailing '2' is
     * part of the m2-style units themselves, matched whole. */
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

struct unit { const char *text; long long sq_mm; int ascii_ci; };
/* Longest forms first so "square metres" wins over "m2"/"ha". */
static const struct unit UNITS[] = {
    {"square millimetres", 1LL, 1},
    {"square millimetre", 1LL, 1},
    {"square millimeters", 1LL, 1},
    {"square millimeter", 1LL, 1},
    {"square centimetres", 100LL, 1},
    {"square centimetre", 100LL, 1},
    {"square centimeters", 100LL, 1},
    {"square centimeter", 100LL, 1},
    {"square kilometres", 1000000000000LL, 1},
    {"square kilometre", 1000000000000LL, 1},
    {"square kilometers", 1000000000000LL, 1},
    {"square kilometer", 1000000000000LL, 1},
    {"square metres", 1000000LL, 1},
    {"square metre", 1000000LL, 1},
    {"square meters", 1000000LL, 1},
    {"square meter", 1000000LL, 1},
    {"hectares", 10000000000LL, 1},
    {"hectare", 10000000000LL, 1},
    {"sq mm", 1LL, 1},
    {"sq cm", 100LL, 1},
    {"sq km", 1000000000000LL, 1},
    {"sq m", 1000000LL, 1},
    {"mm2", 1LL, 1},
    {"cm2", 100LL, 1},
    {"km2", 1000000000000LL, 1},
    {"m2", 1000000LL, 1},
    {"ha", 10000000000LL, 1},
    {"বর্গমিলিমিটার", 1LL, 0},
    {"বর্গসেন্টিমিটার", 100LL, 0},
    {"বর্গকিলোমিটার", 1000000000000LL, 0},
    {"বর্গমিটার", 1000000LL, 0},
    {"হেক্টর", 10000000000LL, 0},
};

struct scan_result {
    long long total_sq_mm;
    int count;
    int malformed;
    int too_many;
};

static void scan_side(const char *text, size_t n,
                      struct scan_result *out)
{
    const unsigned char *s = (const unsigned char *)text;
    size_t i = 0;
    out->total_sq_mm = 0;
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
                value > MAX_TOTAL / UNITS[k].sq_mm ||
                out->total_sq_mm > MAX_TOTAL - value * UNITS[k].sq_mm) {
                out->malformed = 1;
            } else if (out->count >= MAX_TERMS) {
                out->too_many = 1;
            } else {
                out->total_sq_mm += value * UNITS[k].sq_mm;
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
    if (a.count == 0 || b.count == 0) return V_REVIEW_AREA;
    if (a.total_sq_mm != b.total_sq_mm) return V_REVIEW_AREA;
    return V_OK;
}

struct fixture {
    const char *bn;
    const char *en;
    enum verdict want;
    const char *name;
};

static const struct fixture FIXTURES[] = {
    {"জমিটা ৫ বর্গমিটার।", "The plot is 5 square metres.", V_OK, "same-sqm"},
    {"মাঠটা ২ বর্গকিলোমিটার।", "The field is 2 square kilometres.",
     V_OK, "same-sqkm"},
    {"মাঠটা ১ বর্গকিলোমিটার।", "The field is 100 hectares.",
     V_OK, "sqkm-to-hectares"},
    {"জমিটা ৩ হেক্টর।", "The land is 30000 square metres.",
     V_OK, "hectares-to-sqm"},
    {"ঘরটা ২ বর্গমিটার।", "The room is 20000 square centimetres.",
     V_OK, "sqm-to-sqcm"},
    {"কাগজটা ১ বর্গমিটার।", "The paper is 1000000 square millimetres.",
     V_OK, "sqm-to-sqmm"},
    {"আয়তন ১ বর্গমিটার ৫০০০ বর্গসেন্টিমিটার।",
     "The area is 15000 square centimetres.", V_OK, "compound-to-sqcm"},
    {"বাগানটা ৪ হেক্টর।", "The garden is 4 ha.", V_OK, "ha-abbrev"},
    {"ঘরটা ৯ বর্গমিটার।", "The room is 9 m2.", V_OK, "m2-abbrev"},
    {"মাঠটা ৩ বর্গকিলোমিটার।", "The field is 3 sq km.", V_OK, "sq-km-abbrev"},
    {"টাইলসটা ২৫ বর্গসেন্টিমিটার।", "The tile is 25 cm2.", V_OK, "cm2-abbrev"},
    {"জমিটা ২ হেক্টরে ভাগ হলো।", "The land was split into 2 hectares.",
     V_OK, "inflected-hectare"},
    {"আজ ভালো দিন।", "Today is a good day.", V_OK, "no-area"},
    {"সে ৫ মিটার হাঁটল।", "He walked 5 metres.", V_OK, "length-not-area"},
    {"মাঠটা ২ বর্গকিলোমিটার।", "The field is 2 square metres.",
     V_REVIEW_AREA, "sqkm-sqm-swap"},
    {"ঘরটা ৩ বর্গমিটার।", "The room is 4 square metres.",
     V_REVIEW_AREA, "value-off-by-one"},
    {"ঘরটা ৩ বর্গমিটার।", "The room is large.", V_REVIEW_AREA, "dropped"},
    {"ঘরটা বড়।", "The room is 3 square metres.", V_REVIEW_AREA, "added"},
    {"জমিটা ১ হেক্টর।", "The land is 1000 square metres.",
     V_REVIEW_AREA, "hectare-factor-wrong"},
    {"মাঠটা ১.৫ বর্গকিলোমিটার।", "The field is 150 hectares.",
     V_REVIEW_AREA, "decimal-not-recognised"},
    {"ঘরটা ০৩ বর্গমিটার।", "The room is 3 square metres.",
     V_REVIEW_MALFORMED, "leading-zero-bn"},
    {"ঘরটা ৩ বর্গমিটার।", "The room is 03 square metres.",
     V_REVIEW_MALFORMED, "leading-zero-en"},
    {"ঘরটা -৩ বর্গমিটার।", "The room is -3 square metres.",
     V_REVIEW_MALFORMED, "negative-area"},
    {"", "The room is 3 square metres.", V_HARD_EMPTY, "empty-bn"},
    {"ঘরটা ৩ বর্গমিটার।", "   ", V_HARD_EMPTY, "blank-en"},
    {NULL, "The room is 3 square metres.", V_HARD_EMPTY, "null-bn"},
    {"\xff", "The room is 3 square metres.",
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
    if (judge(long_side, "The room is 3 square metres.")
            != V_HARD_TOO_LONG) {
        failures++;
        printf("FAIL too-long\n");
    }
    checks++;
    if (judge("১ বর্গমিটার ২ বর্গমিটার ৩ বর্গমিটার ৪ বর্গমিটার "
              "৫ বর্গমিটার ৬ বর্গমিটার ৭ বর্গমিটার ৮ বর্গমিটার "
              "৯ বর্গমিটার", "many") != V_HARD_TOO_LONG) {
        failures++;
        printf("FAIL too-many\n");
    }
    /* Exhaustive small conversion sweep: n sq m == n*10000 sq cm,
     * and n+1 sq cm never equals it. Fixtures built by snprintf,
     * judged through the same public path. */
    for (int n = 1; n <= 50; n++) {
        char bn[128], en[128], en_bad[128];
        snprintf(bn, sizeof bn, "%d square metres", n);
        snprintf(en, sizeof en, "%d square centimetres", n * 10000);
        snprintf(en_bad, sizeof en_bad, "%d square centimetres",
                 n * 10000 + 1);
        checks += 2;
        if (judge(bn, en) != V_OK) {
            failures++;
            printf("FAIL sweep-ok n=%d\n", n);
        }
        if (judge(bn, en_bad) != V_REVIEW_AREA) {
            failures++;
            printf("FAIL sweep-bad n=%d\n", n);
        }
    }
    printf("data-22 area parity: %d checks, %d failures\n",
           checks, failures);
    if (failures != 0) return 1;
    printf("area-parity-data22-ok\n");
    return 0;
}
