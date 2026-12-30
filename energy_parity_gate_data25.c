/* data-25: energy parity gate for Bangla-English pairs.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion posted in agi-lab
 * by data-25, leader permission #2042, owner explicitly approved
 * clone work / push despite flags 2026-12-30. Bangla fixtures are
 * own-written and owner-unreviewed; no borrowed corpus.
 *
 * Why: length (data-21), mass (data-20), area (data-22), volume
 * (data-23) and speed (data-24) have conversion gates, but energy
 * had none: "১ কিলোওয়াট-ঘণ্টা" rendered "1 kilojoule" keeps the
 * digit plausible while shrinking the energy 3600-fold, and
 * "২৫০ কিলোক্যালোরি" rendered "250 joules" loses a factor 4184.
 *
 * Method: sum integer energies in canonical millijoules
 * (J = 1000, kJ = 1000000, MJ = 1000000000, cal = 4184,
 * kcal = 4184000, kWh = 3600000000), so conversions and
 * compounds agree exactly in integers: 1 kWh == 3600 kJ == 3.6 MJ
 * (as 3600 kJ), 250 kcal == 1046 kJ, 1000 cal == 1 kcal,
 * 1 kJ + 500 J == 1500 J. The calorie here is the thermochemical
 * calorie, defined as exactly 4.184 J; the food "Calorie" (kcal)
 * spelling "Cal" is deliberately not recognised, so it flags
 * REVIEW rather than passing silently.
 * Recognised shapes (ASCII or Bangla digits, optional space):
 *   5 joules, 5 J, 5 kilojoules, 5 kJ, 5 megajoules, 5 MJ,
 *   5 calories, 5 cal, 5 kilocalories, 5 kcal,
 *   5 kilowatt-hours, 5 kilowatt hours, 5 kWh,
 *   ৫ জুল, ৫ কিলোজুল, ৫ মেগাজুল, ৫ ক্যালোরি,
 *   ৫ কিলোক্যালোরি, ৫ কিলোওয়াট-ঘণ্টা, ৫ কিলোওয়াট ঘণ্টা
 * Abbreviations are case-sensitive on purpose: "mJ" (millijoule)
 * must never read as "MJ" (megajoule). Bangla unit prefixes also
 * match inside inflected forms (e.g. কিলোজুলে). Power is not
 * energy: W, kW, watts, ওয়াট, কিলোওয়াট (without ঘণ্টা) are not
 * recognised. Leading zero, negative, or over-large value is
 * malformed.
 *
 * Classification (precedence top to bottom):
 *   HARD_INVALID_UTF8, HARD_TOO_LONG, HARD_EMPTY,
 *   REVIEW_MALFORMED, REVIEW_ENERGY, OK (incl. no-energy pairs).
 * REVIEW is never rejection. Limits: total conflates separate
 * energies with same sum; decimals/fractions not recognised
 * (glued to '.' or '/' and skipped, so decimal vs recognised
 * flags REVIEW_ENERGY, never passes silently); spelled-out
 * numbers invisible both sides. Energy parity proves nothing
 * about whether the translation is right.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum verdict {
    V_OK = 0, V_REVIEW_ENERGY, V_REVIEW_MALFORMED,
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

/* kind: 0 = exact bytes (Bangla, inflected prefix allowed),
 * 1 = ASCII case-insensitive word, 2 = ASCII case-sensitive
 * abbreviation. Kinds 1 and 2 require a non-alphanumeric
 * boundary after the unit, so "5 joulesx", "5 kJ2" and
 * "5 calories" misread as "5 cal" never match. */
static int match_unit(const unsigned char *s, size_t n, size_t pos,
                      const char *word, int kind, size_t *width)
{
    size_t w = strlen(word);
    if (pos + w > n) return 0;
    for (size_t k = 0; k < w; k++) {
        unsigned char a = s[pos + k];
        unsigned char b = (unsigned char)word[k];
        if (kind == 1) {
            if (a >= 'A' && a <= 'Z') a = (unsigned char)(a - 'A' + 'a');
            if (b >= 'A' && b <= 'Z') b = (unsigned char)(b - 'A' + 'a');
        }
        if (a != b) return 0;
    }
    if (kind != 0 && pos + w < n) {
        unsigned char after = s[pos + w];
        if ((after >= 'a' && after <= 'z') ||
            (after >= 'A' && after <= 'Z') ||
            (after >= '0' && after <= '9'))
            return 0;
    }
    *width = w;
    return 1;
}

struct unit { const char *text; long long millijoules; int kind; };
/* Longest forms first so "kilowatt-hours" wins over any shorter
 * form and Bangla কিলোক্যালোরি / কিলোজুল win over ক্যালোরি /
 * জুল suffixes. */
static const struct unit UNITS[] = {
    {"kilowatt-hours", 3600000000LL, 1},
    {"kilowatt-hour", 3600000000LL, 1},
    {"kilowatt hours", 3600000000LL, 1},
    {"kilowatt hour", 3600000000LL, 1},
    {"kilocalories", 4184000LL, 1},
    {"kilocalorie", 4184000LL, 1},
    {"megajoules", 1000000000LL, 1},
    {"megajoule", 1000000000LL, 1},
    {"kilojoules", 1000000LL, 1},
    {"kilojoule", 1000000LL, 1},
    {"calories", 4184LL, 1},
    {"calorie", 4184LL, 1},
    {"joules", 1000LL, 1},
    {"joule", 1000LL, 1},
    {"kWh", 3600000000LL, 2},
    {"kcal", 4184000LL, 2},
    {"cal", 4184LL, 2},
    {"kJ", 1000000LL, 2},
    {"MJ", 1000000000LL, 2},
    {"J", 1000LL, 2},
    {"কিলোওয়াট-ঘণ্টা", 3600000000LL, 0},
    {"কিলোওয়াট ঘণ্টা", 3600000000LL, 0},
    {"কিলোক্যালোরি", 4184000LL, 0},
    {"কিলোজুল", 1000000LL, 0},
    {"মেগাজুল", 1000000000LL, 0},
    {"ক্যালোরি", 4184LL, 0},
    {"জুল", 1000LL, 0},
};

struct scan_result {
    long long total_millijoules;
    int count;
    int malformed;
    int too_many;
};

static void scan_side(const char *text, size_t n,
                      struct scan_result *out)
{
    const unsigned char *s = (const unsigned char *)text;
    size_t i = 0;
    out->total_millijoules = 0;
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
            if (!match_unit(s, n, j, UNITS[k].text, UNITS[k].kind,
                            &uw))
                continue;
            matched = 1;
            if (negative || (digits > 1 && first_digit == 0) ||
                value > MAX_VALUE ||
                value > MAX_TOTAL / UNITS[k].millijoules ||
                out->total_millijoules >
                    MAX_TOTAL - value * UNITS[k].millijoules) {
                out->malformed = 1;
            } else if (out->count >= MAX_TERMS) {
                out->too_many = 1;
            } else {
                out->total_millijoules +=
                    value * UNITS[k].millijoules;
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
    if (a.count == 0 || b.count == 0) return V_REVIEW_ENERGY;
    if (a.total_millijoules != b.total_millijoules)
        return V_REVIEW_ENERGY;
    return V_OK;
}

struct fixture {
    const char *bn;
    const char *en;
    enum verdict want;
    const char *name;
};

static const struct fixture FIXTURES[] = {
    {"বিদ্যুৎ খরচ ১ কিলোওয়াট-ঘণ্টা।",
     "The electricity used was 1 kilowatt-hour.",
     V_OK, "same-kwh"},
    {"বিদ্যুৎ খরচ ১ কিলোওয়াট-ঘণ্টা।",
     "The electricity used was 3600 kilojoules.",
     V_OK, "kwh-to-kj"},
    {"শক্তি ২ মেগাজুল।",
     "The energy is 2000 kJ.", V_OK, "mj-to-kj"},
    {"খাবারে ২৫০ কিলোক্যালোরি আছে।",
     "The food has 1046 kilojoules.", V_OK, "kcal-to-kj"},
    {"শক্তি ১০০০ ক্যালোরি।",
     "The energy is 1 kilocalorie.", V_OK, "cal-to-kcal"},
    {"শক্তি ১ কিলোজুল ৫০০ জুল বাড়ল।",
     "The energy rose by 1500 joules.", V_OK, "compound-to-j"},
    {"শক্তি ৫ কিলোজুলে মাপা হলো।",
     "The energy was measured as 5 kJ.", V_OK, "inflected-kj"},
    {"বিদ্যুৎ খরচ ৩ কিলোওয়াট ঘণ্টা।",
     "The electricity used was 3 kWh.", V_OK, "kwh-space-abbrev"},
    {"শক্তি ৭ জুল।",
     "The energy is 7 J.", V_OK, "j-abbrev"},
    {"আজ ভালো দিন।", "Today is a good day.", V_OK, "no-energy"},
    {"বাল্বটা ৫ ওয়াটের।", "The bulb is 5 watts.",
     V_OK, "power-not-energy"},
    {"মোটরটা ২ কিলোওয়াট।", "The motor is 2 kW.",
     V_OK, "kw-not-kwh"},
    {"বিদ্যুৎ খরচ ১ কিলোওয়াট-ঘণ্টা।",
     "The electricity used was 1 kilojoule.",
     V_REVIEW_ENERGY, "kwh-kj-swap"},
    {"খাবারে ২৫০ কিলোক্যালোরি আছে।",
     "The food has 250 joules.", V_REVIEW_ENERGY, "kcal-j-swap"},
    {"শক্তি ২ মেগাজুল।",
     "The energy is 2 mJ.", V_REVIEW_ENERGY, "mj-case-mismatch"},
    {"শক্তি ৩০ কিলোজুল।",
     "The energy is 31 kJ.", V_REVIEW_ENERGY, "off-by-one"},
    {"শক্তি ৩০ কিলোজুল।",
     "The energy is large.", V_REVIEW_ENERGY, "dropped"},
    {"শক্তি অনেক।",
     "The energy is 30 kJ.", V_REVIEW_ENERGY, "added"},
    {"শক্তি ১.৫ কিলোজুল।",
     "The energy is 1500 joules.",
     V_REVIEW_ENERGY, "decimal-not-recognised"},
    {"খাবারে ৫ কিলোক্যালোরি আছে।",
     "The food has 5 Cal.", V_REVIEW_ENERGY, "food-cal-unrecognised"},
    {"শক্তি ০৩ কিলোজুল।",
     "The energy is 3 kJ.", V_REVIEW_MALFORMED, "leading-zero-bn"},
    {"শক্তি ৩ কিলোজুল।",
     "The energy is 03 kJ.", V_REVIEW_MALFORMED, "leading-zero-en"},
    {"শক্তি -৩ কিলোজুল।",
     "The energy is -3 kJ.", V_REVIEW_MALFORMED, "negative-energy"},
    {"", "The energy is 3 kJ.", V_HARD_EMPTY, "empty-bn"},
    {"শক্তি ৩ কিলোজুল।", "   ", V_HARD_EMPTY, "blank-en"},
    {NULL, "The energy is 3 kJ.", V_HARD_EMPTY, "null-bn"},
    {"\xff", "The energy is 3 kJ.",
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
    if (judge(long_side, "The energy is 3 kJ.")
            != V_HARD_TOO_LONG) {
        failures++;
        printf("FAIL too-long\n");
    }
    checks++;
    if (judge("১ জুল ২ জুল ৩ জুল ৪ জুল ৫ জুল "
              "৬ জুল ৭ জুল ৮ জুল ৯ জুল",
              "many") != V_HARD_TOO_LONG) {
        failures++;
        printf("FAIL too-many\n");
    }
    /* Exhaustive small conversion sweeps: n kJ == n*1000 J (and
     * n*1000+1 J never equals it); n kcal == n*4184 J;
     * n kWh == n*3600 kJ. Fixtures built by snprintf, judged
     * through the same public path. */
    for (int n = 1; n <= 50; n++) {
        char bn[128], en[128], en_bad[128];
        snprintf(bn, sizeof bn, "%d kilojoules", n);
        snprintf(en, sizeof en, "%d joules", n * 1000);
        snprintf(en_bad, sizeof en_bad, "%d joules", n * 1000 + 1);
        checks += 2;
        if (judge(bn, en) != V_OK) {
            failures++;
            printf("FAIL sweep-ok n=%d\n", n);
        }
        if (judge(bn, en_bad) != V_REVIEW_ENERGY) {
            failures++;
            printf("FAIL sweep-bad n=%d\n", n);
        }
    }
    for (int n = 1; n <= 20; n++) {
        char bn[128], en[128];
        snprintf(bn, sizeof bn, "%d kcal", n);
        snprintf(en, sizeof en, "%d joules", n * 4184);
        checks++;
        if (judge(bn, en) != V_OK) {
            failures++;
            printf("FAIL sweep-kcal n=%d\n", n);
        }
    }
    for (int n = 1; n <= 20; n++) {
        char bn[128], en[128];
        snprintf(bn, sizeof bn, "%d kWh", n);
        snprintf(en, sizeof en, "%d kilojoules", n * 3600);
        checks++;
        if (judge(bn, en) != V_OK) {
            failures++;
            printf("FAIL sweep-kwh n=%d\n", n);
        }
    }
    printf("data-25 energy parity: %d checks, %d failures\n",
           checks, failures);
    if (failures != 0) return 1;
    printf("energy-parity-data25-ok\n");
    return 0;
}
