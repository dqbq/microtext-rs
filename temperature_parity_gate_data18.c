/* data-18: temperature parity gate for Bangla-English pairs.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion agi-lab #1810,
 * leader permission brainGAS #1800, owner explicitly approved
 * clone work / push despite flags 2026-12-30. Bangla fixtures
 * below are own-written and owner-unreviewed; no borrowed
 * corpus. Companion dialogue data:
 * data/temperature-dialogue-v0.1-data18.md (same provenance).
 *
 * Why: data-11 checks unit classes (kg, taka, percent) but no
 * temperature scale, data-17 fractions, data-16 ordinals,
 * data-15 clock times. "৩০ ডিগ্রি সেলসিয়াস" rendered "30 degrees
 * Fahrenheit", or a temperature dropped entirely, keeps digits
 * and units plausible while teaching a wrong quantity.
 *
 * Method: extract integer temperatures from each side and
 * canonicalise to a reduced rational in degrees Celsius:
 * Celsius v -> v/1, Fahrenheit v -> (v-32)*5/9 reduced by gcd,
 * so 0 C == 32 F, 100 C == 212 F and -40 C == -40 F all match.
 * Compare as a MULTISET (order may differ, duplicates may not).
 * Recognised shapes (ASCII or Bangla digits, optional minus):
 *   30 degrees Celsius, 86 degree Fahrenheit, 30°C, 86°F
 *   ৩০ ডিগ্রি সেলসিয়াস, ৮৬ ডিগ্রি ফারেনহাইট
 * A degree marker with no scale ("30 degrees", "৩০ ডিগ্রি",
 * "30°") is malformed here: angle and temperature cannot be
 * told apart, so a human decides. A leading zero or an
 * over-large value is malformed too.
 *
 * Classification (precedence top to bottom):
 *   HARD_INVALID_UTF8   either side is not strict UTF-8.
 *   HARD_TOO_LONG       either side exceeds the bounded scan,
 *                       or carries more temperatures than bound.
 *   HARD_EMPTY          either side is NULL, empty, whitespace.
 *   REVIEW_MALFORMED    degree marker without a scale, leading
 *                       zero, or out-of-bound value.
 *   REVIEW_TEMPERATURE  canonical temperature multisets differ.
 *   OK                  multisets match, incl. no-temperature.
 *
 * REVIEW is never rejection. Known limits, by design: decimal
 * temperatures (98.6) and Kelvin are not recognised -- the
 * integer part would read as a plain number and a converted
 * decimal pair flags REVIEW_TEMPERATURE, never passes silently
 * when the other side carries a recognised temperature; bare
 * "30 C" is not guessed (initials, grades); a scale word with
 * no number ("the Celsius scale") carries no temperature and
 * is ignored on both sides. Temperature parity proves nothing
 * about whether the surrounding translation is right.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum verdict {
    V_OK = 0,
    V_REVIEW_TEMPERATURE,
    V_REVIEW_MALFORMED,
    V_HARD_EMPTY,
    V_HARD_TOO_LONG,
    V_HARD_INVALID_UTF8
};

#define MAX_SCAN 4096
#define MAX_TEMPS 8
#define MAX_ABS_VALUE 10000

struct rational {
    long num;
    long den; /* always positive */
};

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
    /* English scale words must not be glued to a longer word. */
    if (pos + w < n) {
        unsigned char after = s[pos + w];
        if ((after >= 'a' && after <= 'z') ||
            (after >= 'A' && after <= 'Z'))
            return 0;
    }
    *width = w;
    return 1;
}

static long gcd_long(long a, long b)
{
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        long t = a % b;
        a = b;
        b = t;
    }
    return a == 0 ? 1 : a;
}

struct scan_result {
    struct rational temps[MAX_TEMPS];
    int count;
    int malformed;
    int too_many;
};

/* Suffix table: text, is_fahrenheit, ascii_case_insensitive. */
struct suffix {
    const char *text;
    int fahrenheit;
    int ascii_ci;
};
static const struct suffix SUFFIXES[] = {
    {"degrees fahrenheit", 1, 1},
    {"degrees celsius", 0, 1},
    {"degree fahrenheit", 1, 1},
    {"degree celsius", 0, 1},
    {"ডিগ্রি ফারেনহাইট", 1, 0},
    {"ডিগ্রি সেলসিয়াস", 0, 0},
    {"°F", 1, 0},
    {"°C", 0, 0},
    {"°f", 1, 0},
    {"°c", 0, 0},
};
static const struct suffix MARKERS[] = {
    {"degrees", 0, 1},
    {"degree", 0, 1},
    {"ডিগ্রি", 0, 0},
    {"°", 0, 0},
};

static void scan_side(const char *text, size_t n,
                      struct scan_result *out)
{
    const unsigned char *s = (const unsigned char *)text;
    size_t i = 0;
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
        /* A digit glued to a preceding letter/digit is not a
         * fresh number start (the scan advances past numbers). */
        if (start > 0) {
            unsigned char prev = s[start - 1];
            if ((prev >= 'a' && prev <= 'z') ||
                (prev >= 'A' && prev <= 'Z') ||
                (prev >= '0' && prev <= '9')) {
                i = start + 1;
                continue;
            }
        }
        long value = 0;
        int digits = 0;
        int first_digit = d;
        while (d >= 0) {
            if (value <= MAX_ABS_VALUE)
                value = value * 10 + d;
            digits++;
            i += w;
            d = digit_at(s, n, i, &w);
        }
        if (negative) value = -value;
        size_t j = i;
        while (j < n && (s[j] == ' ' || s[j] == '\t')) j++;
        int matched = 0;
        for (size_t k = 0;
             k < sizeof(SUFFIXES) / sizeof(SUFFIXES[0]); k++) {
            size_t sw = 0;
            int hit = SUFFIXES[k].ascii_ci
                ? match_ascii_ci(s, n, j, SUFFIXES[k].text, &sw)
                : match_bytes(s, n, j, SUFFIXES[k].text, &sw);
            if (!hit) continue;
            matched = 1;
            if ((digits > 1 && first_digit == 0) ||
                value > MAX_ABS_VALUE || value < -MAX_ABS_VALUE) {
                out->malformed = 1;
            } else if (out->count >= MAX_TEMPS) {
                out->too_many = 1;
            } else {
                struct rational r;
                if (SUFFIXES[k].fahrenheit) {
                    r.num = (value - 32) * 5;
                    r.den = 9;
                } else {
                    r.num = value;
                    r.den = 1;
                }
                long g = gcd_long(r.num, r.den);
                r.num /= g;
                r.den /= g;
                out->temps[out->count++] = r;
            }
            i = j + sw;
            break;
        }
        if (matched) continue;
        for (size_t k = 0;
             k < sizeof(MARKERS) / sizeof(MARKERS[0]); k++) {
            size_t mw = 0;
            int hit = MARKERS[k].ascii_ci
                ? match_ascii_ci(s, n, j, MARKERS[k].text, &mw)
                : match_bytes(s, n, j, MARKERS[k].text, &mw);
            if (!hit) continue;
            out->malformed = 1; /* degree marker, no scale */
            i = j + mw;
            matched = 1;
            break;
        }
        if (!matched) {
            /* Plain number: not a temperature, keep scanning. */
            continue;
        }
    }
}

static void sort_temps(struct scan_result *r)
{
    for (int a = 0; a < r->count; a++)
        for (int b = a + 1; b < r->count; b++) {
            long left = r->temps[a].num * r->temps[b].den;
            long right = r->temps[b].num * r->temps[a].den;
            if (left > right) {
                struct rational t = r->temps[a];
                r->temps[a] = r->temps[b];
                r->temps[b] = t;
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
    if (a.count != b.count) return V_REVIEW_TEMPERATURE;
    sort_temps(&a);
    sort_temps(&b);
    for (int k = 0; k < a.count; k++)
        if (a.temps[k].num != b.temps[k].num ||
            a.temps[k].den != b.temps[k].den)
            return V_REVIEW_TEMPERATURE;
    return V_OK;
}

struct fixture {
    const char *bn;
    const char *en;
    enum verdict want;
    const char *name;
};

static const struct fixture FIXTURES[] = {
    {"আজ ৩০ ডিগ্রি সেলসিয়াস।", "It is 30 degrees Celsius today.", V_OK, "same-celsius"},
    {"জ্বর ১০২ ডিগ্রি ফারেনহাইট।", "The fever is 102 degrees Fahrenheit.", V_OK, "same-fahrenheit"},
    {"পানি ১০০ ডিগ্রি সেলসিয়াসে ফোটে।", "Water boils at 212 degrees Fahrenheit.", V_OK, "conversion-boil"},
    {"বরফ ০ ডিগ্রি সেলসিয়াসে গলে।", "Ice melts at 32 degrees Fahrenheit.", V_OK, "conversion-melt"},
    {"তাপমাত্রা -৪০ ডিগ্রি সেলসিয়াস।", "The temperature is -40 degrees Fahrenheit.", V_OK, "minus-forty"},
    {"ঘরটা ২৫ ডিগ্রি সেলসিয়াস।", "The room is 25°C.", V_OK, "degree-symbol"},
    {"ফ্রিজ -১৮ ডিগ্রি সেলসিয়াস।", "The freezer is -18°C.", V_OK, "negative-symbol"},
    {"সকালে ১৮ ডিগ্রি সেলসিয়াস, দুপুরে ৩১ ডিগ্রি সেলসিয়াস।",
     "At noon 31 degrees Celsius; in the morning 18 degrees Celsius.",
     V_OK, "reordered-pair"},
    {"ওভেন ১৮০ ডিগ্রি সেলসিয়াস।", "The oven is 356 degrees Fahrenheit.", V_OK, "oven-conversion"},
    {"ল্যাব ২০ ডিগ্রি সেলসিয়াসে রাখা।", "The lab is kept at 68 degrees Fahrenheit.", V_OK, "lab-conversion"},
    {"সেলসিয়াস একটি স্কেল।", "Celsius is a scale.", V_OK, "scale-word-no-number"},
    {"সে বই পড়ছে।", "He is reading a book.", V_OK, "no-temperature"},
    {"আজ ৩০ ডিগ্রি সেলসিয়াস।", "It is 30 degrees Fahrenheit today.", V_REVIEW_TEMPERATURE, "scale-swap"},
    {"আজ ৩০ ডিগ্রি সেলসিয়াস।", "It is 31 degrees Celsius today.", V_REVIEW_TEMPERATURE, "value-off-by-one"},
    {"আজ ৩০ ডিগ্রি সেলসিয়াস।", "It is warm today.", V_REVIEW_TEMPERATURE, "dropped"},
    {"আজ গরম।", "It is 30 degrees Celsius today.", V_REVIEW_TEMPERATURE, "added"},
    {"সকালে ১৮ ডিগ্রি সেলসিয়াস, দুপুরে ১৮ ডিগ্রি সেলসিয়াস।",
     "In the morning 18 degrees Celsius.", V_REVIEW_TEMPERATURE, "duplicate-dropped"},
    {"কোণটা ৩০ ডিগ্রি।", "The angle is 30 degrees.", V_REVIEW_MALFORMED, "degree-no-scale"},
    {"আজ ৩০ ডিগ্রি সেলসিয়াস।", "It is 30° today.", V_REVIEW_MALFORMED, "symbol-no-scale"},
    {"আজ ০৩০ ডিগ্রি সেলসিয়াস।", "It is 30 degrees Celsius today.", V_REVIEW_MALFORMED, "leading-zero"},
    {"আজ ৩০ ডিগ্রি সেলসিয়াস।", "It is 030 degrees Celsius today.", V_REVIEW_MALFORMED, "leading-zero-en"},
    {"", "It is 30 degrees Celsius.", V_HARD_EMPTY, "empty-bn"},
    {"আজ ৩০ ডিগ্রি সেলসিয়াস।", "   ", V_HARD_EMPTY, "blank-en"},
    {NULL, "It is 30 degrees Celsius.", V_HARD_EMPTY, "null-bn"},
    {"\xff", "It is 30 degrees Celsius.", V_HARD_INVALID_UTF8, "invalid-utf8"},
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
    if (judge(long_side, "It is 30 degrees Celsius.") != V_HARD_TOO_LONG) {
        failures++;
        printf("FAIL too-long\n");
    }
    /* More temperatures than the bound is HARD_TOO_LONG. */
    checks++;
    if (judge("১ ডিগ্রি সেলসিয়াস ২ ডিগ্রি সেলসিয়াস ৩ ডিগ্রি সেলসিয়াস "
              "৪ ডিগ্রি সেলসিয়াস ৫ ডিগ্রি সেলসিয়াস ৬ ডিগ্রি সেলসিয়াস "
              "৭ ডিগ্রি সেলসিয়াস ৮ ডিগ্রি সেলসিয়াস ৯ ডিগ্রি সেলসিয়াস",
              "many") != V_HARD_TOO_LONG) {
        failures++;
        printf("FAIL too-many\n");
    }
    printf("data-18 temperature parity: %d checks, %d failures\n",
           checks, failures);
    if (failures != 0) return 1;
    printf("temperature-parity-data18-ok\n");
    return 0;
}
