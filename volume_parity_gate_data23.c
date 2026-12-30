/* data-23: volume parity gate for Bangla-English pairs.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion posted in agi-lab
 * by data-23, leader permission #1965, owner explicitly approved
 * clone work / push despite flags 2026-12-30. Bangla fixtures are
 * own-written and owner-unreviewed; no borrowed corpus.
 *
 * Why: length (data-21), mass (data-20) and area (data-22) have
 * conversion gates, but volume had none: "৫ লিটার" rendered
 * "5 millilitres" keeps the digit plausible while the water
 * shrinks by a factor of 1,000, and "২ ঘনমিটার" rendered
 * "2 litres" shrinks it by a factor of 1,000,000 in microlitres.
 *
 * Method: sum integer volumes in canonical microlitres
 * (cubic millimetre = 1, millilitre / cubic centimetre = 1000,
 * centilitre = 10000, decilitre = 100000, litre = 1000000,
 * cubic metre = 1000000000), so conversions and compounds agree:
 * 1 cubic metre == 1000 litres, 2 litres == 2000 millilitres,
 * 1 litre 500 millilitres == 1500 millilitres.
 * Recognised shapes (ASCII or Bangla digits, optional space):
 *   5 cubic millimetres/centimetres/metres (+ -meter spellings),
 *   5 millilitres/centilitres/decilitres/litres (+ -liter),
 *   5 mm3/cm3/m3, 5 cc, 5 ml/cl/dl/l,
 *   ৫ ঘনমিলিমিটার, ৫ ঘনসেন্টিমিটার, ৫ ঘনমিটার,
 *   ৫ মিলিলিটার, ৫ সেন্টিলিটার, ৫ ডেসিলিটার, ৫ লিটার
 * Bangla unit prefixes also match inside inflected forms.
 * Leading zero, negative, or over-large value is malformed.
 *
 * Classification (precedence top to bottom):
 *   HARD_INVALID_UTF8, HARD_TOO_LONG, HARD_EMPTY,
 *   REVIEW_MALFORMED, REVIEW_VOLUME, OK (incl. no-volume pairs).
 * REVIEW is never rejection. Limits: total conflates separate
 * volumes with same sum; decimals/fractions not recognised
 * (glued to '.' or '/' and skipped, so decimal vs recognised
 * flags REVIEW_VOLUME, never passes silently); imperial volume
 * (gallon, pint, গ্যালন) excluded; spelled-out numbers invisible
 * both sides; superscript-three forms (m³) not recognised.
 * Volume parity proves nothing about whether the translation
 * is right.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum verdict {
    V_OK = 0, V_REVIEW_VOLUME, V_REVIEW_MALFORMED,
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
     * "5 litresx", "5 lessons" and "5 m33" never match. A
     * trailing '3' is part of the m3-style units themselves,
     * matched whole. */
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

struct unit { const char *text; long long microlitres; int ascii_ci; };
/* Longest forms first so "millilitres" wins over "l" and the
 * Bangla মিলিলিটার wins over its লিটার suffix. */
static const struct unit UNITS[] = {
    {"cubic millimetres", 1LL, 1},
    {"cubic millimetre", 1LL, 1},
    {"cubic millimeters", 1LL, 1},
    {"cubic millimeter", 1LL, 1},
    {"cubic centimetres", 1000LL, 1},
    {"cubic centimetre", 1000LL, 1},
    {"cubic centimeters", 1000LL, 1},
    {"cubic centimeter", 1000LL, 1},
    {"cubic metres", 1000000000LL, 1},
    {"cubic metre", 1000000000LL, 1},
    {"cubic meters", 1000000000LL, 1},
    {"cubic meter", 1000000000LL, 1},
    {"millilitres", 1000LL, 1},
    {"millilitre", 1000LL, 1},
    {"milliliters", 1000LL, 1},
    {"milliliter", 1000LL, 1},
    {"centilitres", 10000LL, 1},
    {"centilitre", 10000LL, 1},
    {"centiliters", 10000LL, 1},
    {"centiliter", 10000LL, 1},
    {"decilitres", 100000LL, 1},
    {"decilitre", 100000LL, 1},
    {"deciliters", 100000LL, 1},
    {"deciliter", 100000LL, 1},
    {"litres", 1000000LL, 1},
    {"litre", 1000000LL, 1},
    {"liters", 1000000LL, 1},
    {"liter", 1000000LL, 1},
    {"mm3", 1LL, 1},
    {"cm3", 1000LL, 1},
    {"m3", 1000000000LL, 1},
    {"cc", 1000LL, 1},
    {"ml", 1000LL, 1},
    {"cl", 10000LL, 1},
    {"dl", 100000LL, 1},
    {"l", 1000000LL, 1},
    {"ঘনমিলিমিটার", 1LL, 0},
    {"ঘনসেন্টিমিটার", 1000LL, 0},
    {"ঘনমিটার", 1000000000LL, 0},
    {"মিলিলিটার", 1000LL, 0},
    {"সেন্টিলিটার", 10000LL, 0},
    {"ডেসিলিটার", 100000LL, 0},
    {"লিটার", 1000000LL, 0},
};

struct scan_result {
    long long total_microlitres;
    int count;
    int malformed;
    int too_many;
};

static void scan_side(const char *text, size_t n,
                      struct scan_result *out)
{
    const unsigned char *s = (const unsigned char *)text;
    size_t i = 0;
    out->total_microlitres = 0;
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
                value > MAX_TOTAL / UNITS[k].microlitres ||
                out->total_microlitres >
                    MAX_TOTAL - value * UNITS[k].microlitres) {
                out->malformed = 1;
            } else if (out->count >= MAX_TERMS) {
                out->too_many = 1;
            } else {
                out->total_microlitres +=
                    value * UNITS[k].microlitres;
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
    if (a.count == 0 || b.count == 0) return V_REVIEW_VOLUME;
    if (a.total_microlitres != b.total_microlitres)
        return V_REVIEW_VOLUME;
    return V_OK;
}

struct fixture {
    const char *bn;
    const char *en;
    enum verdict want;
    const char *name;
};

static const struct fixture FIXTURES[] = {
    {"বোতলে ৫ লিটার পানি।", "The bottle holds 5 litres of water.",
     V_OK, "same-litres"},
    {"ট্যাংকটা ২ ঘনমিটার।", "The tank is 2 cubic metres.",
     V_OK, "same-cubic-metres"},
    {"ট্যাংকটা ১ ঘনমিটার।", "The tank holds 1000 litres.",
     V_OK, "cubic-metre-to-litres"},
    {"বোতলে ৩ লিটার পানি।", "The bottle holds 3000 millilitres.",
     V_OK, "litres-to-millilitres"},
    {"ওষুধটা ২৫০ মিলিলিটার।", "The medicine is 250 cubic centimetres.",
     V_OK, "millilitres-to-cubic-cm"},
    {"মিশ্রণটা ১ লিটার ৫০০ মিলিলিটার।",
     "The mixture is 1500 millilitres.", V_OK, "compound-to-ml"},
    {"বোতলে ৪ লিটার পানি।", "The bottle holds 4 l.", V_OK, "l-abbrev"},
    {"ট্যাংকটা ৯ ঘনমিটার।", "The tank is 9 m3.", V_OK, "m3-abbrev"},
    {"সিরিঞ্জে ৫ মিলিলিটার।", "The syringe holds 5 cc.",
     V_OK, "cc-abbrev"},
    {"কাপে ২ ডেসিলিটার দুধ।", "The cup holds 20 centilitres of milk.",
     V_OK, "decilitres-to-centilitres"},
    {"জারে ৩ লিটারে ভাগ হলো।", "It was split into 3 litres in jars.",
     V_OK, "inflected-litre"},
    {"আজ ভালো দিন।", "Today is a good day.", V_OK, "no-volume"},
    {"সে ৫ মিটার হাঁটল।", "He walked 5 metres.", V_OK, "length-not-volume"},
    {"সে ৫টি পাঠ পড়ল।", "He read 5 lessons.", V_OK, "lessons-not-litres"},
    {"বোতলে ৫ লিটার পানি।", "The bottle holds 5 millilitres of water.",
     V_REVIEW_VOLUME, "litre-millilitre-swap"},
    {"ট্যাংকটা ২ ঘনমিটার।", "The tank holds 2 litres.",
     V_REVIEW_VOLUME, "cubic-metre-litre-swap"},
    {"বোতলে ৩ লিটার পানি।", "The bottle holds 4 litres of water.",
     V_REVIEW_VOLUME, "value-off-by-one"},
    {"বোতলে ৩ লিটার পানি।", "The bottle holds water.",
     V_REVIEW_VOLUME, "dropped"},
    {"বোতলে পানি আছে।", "The bottle holds 3 litres of water.",
     V_REVIEW_VOLUME, "added"},
    {"ট্যাংকটা ১ ঘনমিটার।", "The tank holds 100 litres.",
     V_REVIEW_VOLUME, "cubic-metre-factor-wrong"},
    {"বোতলে ১.৫ লিটার পানি।", "The bottle holds 1500 millilitres.",
     V_REVIEW_VOLUME, "decimal-not-recognised"},
    {"বোতলে ০৩ লিটার পানি।", "The bottle holds 3 litres of water.",
     V_REVIEW_MALFORMED, "leading-zero-bn"},
    {"বোতলে ৩ লিটার পানি।", "The bottle holds 03 litres of water.",
     V_REVIEW_MALFORMED, "leading-zero-en"},
    {"বোতলে -৩ লিটার পানি।", "The bottle holds -3 litres of water.",
     V_REVIEW_MALFORMED, "negative-volume"},
    {"", "The bottle holds 3 litres of water.", V_HARD_EMPTY, "empty-bn"},
    {"বোতলে ৩ লিটার পানি।", "   ", V_HARD_EMPTY, "blank-en"},
    {NULL, "The bottle holds 3 litres of water.", V_HARD_EMPTY, "null-bn"},
    {"\xff", "The bottle holds 3 litres of water.",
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
    if (judge(long_side, "The bottle holds 3 litres of water.")
            != V_HARD_TOO_LONG) {
        failures++;
        printf("FAIL too-long\n");
    }
    checks++;
    if (judge("১ লিটার ২ লিটার ৩ লিটার ৪ লিটার "
              "৫ লিটার ৬ লিটার ৭ লিটার ৮ লিটার "
              "৯ লিটার", "many") != V_HARD_TOO_LONG) {
        failures++;
        printf("FAIL too-many\n");
    }
    /* Exhaustive small conversion sweeps: n litres == n*1000 ml
     * (and n*1000+1 ml never equals it); n cubic metres ==
     * n*1000 litres. Fixtures built by snprintf, judged through
     * the same public path. */
    for (int n = 1; n <= 50; n++) {
        char bn[128], en[128], en_bad[128];
        snprintf(bn, sizeof bn, "%d litres", n);
        snprintf(en, sizeof en, "%d millilitres", n * 1000);
        snprintf(en_bad, sizeof en_bad, "%d millilitres",
                 n * 1000 + 1);
        checks += 2;
        if (judge(bn, en) != V_OK) {
            failures++;
            printf("FAIL sweep-ok n=%d\n", n);
        }
        if (judge(bn, en_bad) != V_REVIEW_VOLUME) {
            failures++;
            printf("FAIL sweep-bad n=%d\n", n);
        }
    }
    for (int n = 1; n <= 20; n++) {
        char bn[128], en[128];
        snprintf(bn, sizeof bn, "%d cubic metres", n);
        snprintf(en, sizeof en, "%d litres", n * 1000);
        checks++;
        if (judge(bn, en) != V_OK) {
            failures++;
            printf("FAIL sweep-cubic n=%d\n", n);
        }
    }
    printf("data-23 volume parity: %d checks, %d failures\n",
           checks, failures);
    if (failures != 0) return 1;
    printf("volume-parity-data23-ok\n");
    return 0;
}
