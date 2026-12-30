/* data-26: power parity gate for Bangla-English pairs.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion posted in agi-lab
 * by data-26 (message #2091), leader permission #2088, owner
 * explicitly approved clone work / push despite flags 2026-12-30.
 * Bangla fixtures are own-written and owner-unreviewed; no
 * borrowed corpus.
 *
 * Why: data-25 gated energy and explicitly excluded power, so
 * power had no gate: "৫ কিলোওয়াট" rendered "5 watts" keeps the
 * digit plausible while shrinking the output 1000-fold, and
 * "২ মেগাওয়াট" rendered "2 kW" does the same.
 *
 * Method: sum integer powers in canonical milliwatts
 * (mW = 1, W = 1000, kW = 1000000, MW = 1000000000,
 * GW = 1000000000000), so conversions and compounds agree exactly
 * in integers: 2 MW == 2000 kW, 5 kW == 5000 W, 1 W == 1000 mW,
 * 1 kW + 500 W == 1500 W.
 * Recognised shapes (ASCII or Bangla digits, optional space):
 *   5 watts, 5 W, 5 kilowatts, 5 kW, 5 megawatts, 5 MW,
 *   5 gigawatts, 5 GW, 5 milliwatts, 5 mW,
 *   ৫ ওয়াট, ৫ কিলোওয়াট, ৫ মেগাওয়াট, ৫ গিগাওয়াট, ৫ মিলিওয়াট
 * Abbreviations are case-sensitive on purpose: "mW" (milliwatt)
 * must never read as "MW" (megawatt). Bangla unit prefixes also
 * match inside inflected forms (e.g. কিলোওয়াটে).
 * Energy is not power: kilowatt-hours, kWh and কিলোওয়াট-ঘণ্টা
 * are energy (data-25 territory) and are deliberately NOT
 * counted here; a unit immediately followed by an hour word
 * (after an optional '-' or space) is skipped, never read as
 * power. Horsepower (hp) is not recognised either, since its
 * watt value is not an exact integer ratio; it flags REVIEW
 * against a recognised power rather than passing silently.
 * Leading zero, negative, or over-large value is malformed.
 *
 * Classification (precedence top to bottom):
 *   HARD_INVALID_UTF8, HARD_TOO_LONG, HARD_EMPTY,
 *   REVIEW_MALFORMED, REVIEW_POWER, OK (incl. no-power pairs).
 * REVIEW is never rejection. Limits: total conflates separate
 * powers with same sum; decimals/fractions not recognised
 * (glued to '.' or '/' and skipped, so decimal vs recognised
 * flags REVIEW_POWER, never passes silently); spelled-out
 * numbers invisible both sides. Power parity proves nothing
 * about whether the translation is right.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum verdict {
    V_OK = 0, V_REVIEW_POWER, V_REVIEW_MALFORMED,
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
 * boundary after the unit, so "5 wattsx", "5 kW2" and "5 kWh"
 * (energy) never match as power. */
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

/* Energy guard: a power unit immediately followed by an hour
 * word (optional '-' or spaces between) is an energy quantity
 * ("kilowatt-hours", "kilowatt hours", "কিলোওয়াট-ঘণ্টা",
 * "কিলোওয়াট ঘণ্টা"), not power, and must not be counted. */
static int followed_by_hour(const unsigned char *s, size_t n, size_t pos)
{
    size_t j = pos;
    if (j < n && s[j] == '-') j++;
    while (j < n && (s[j] == ' ' || s[j] == '\t')) j++;
    static const char en_hour[] = "hour";
    size_t w = sizeof(en_hour) - 1;
    if (j + w <= n) {
        int same = 1;
        for (size_t k = 0; k < w; k++) {
            unsigned char a = s[j + k];
            if (a >= 'A' && a <= 'Z') a = (unsigned char)(a - 'A' + 'a');
            if (a != (unsigned char)en_hour[k]) { same = 0; break; }
        }
        if (same) return 1;
    }
    static const char bn_hour[] = "ঘণ্টা";
    size_t bw = sizeof(bn_hour) - 1;
    if (j + bw <= n && memcmp(s + j, bn_hour, bw) == 0) return 1;
    return 0;
}

struct unit { const char *text; long long milliwatts; int kind; };
/* Longest forms first so Bangla কিলোওয়াট / মেগাওয়াট / গিগাওয়াট /
 * মিলিওয়াট win over the ওয়াট suffix. */
static const struct unit UNITS[] = {
    {"gigawatts", 1000000000000LL, 1},
    {"gigawatt", 1000000000000LL, 1},
    {"megawatts", 1000000000LL, 1},
    {"megawatt", 1000000000LL, 1},
    {"kilowatts", 1000000LL, 1},
    {"kilowatt", 1000000LL, 1},
    {"milliwatts", 1LL, 1},
    {"milliwatt", 1LL, 1},
    {"watts", 1000LL, 1},
    {"watt", 1000LL, 1},
    {"GW", 1000000000000LL, 2},
    {"MW", 1000000000LL, 2},
    {"kW", 1000000LL, 2},
    {"mW", 1LL, 2},
    {"W", 1000LL, 2},
    {"গিগাওয়াট", 1000000000000LL, 0},
    {"মেগাওয়াট", 1000000000LL, 0},
    {"কিলোওয়াট", 1000000LL, 0},
    {"মিলিওয়াট", 1LL, 0},
    {"ওয়াট", 1000LL, 0},
};

struct scan_result {
    long long total_milliwatts;
    int count;
    int malformed;
    int too_many;
};

static void scan_side(const char *text, size_t n,
                      struct scan_result *out)
{
    const unsigned char *s = (const unsigned char *)text;
    size_t i = 0;
    out->total_milliwatts = 0;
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
            if (followed_by_hour(s, n, j + uw)) {
                /* Energy, not power: skip without counting. */
            } else if (negative || (digits > 1 && first_digit == 0) ||
                value > MAX_VALUE ||
                value > MAX_TOTAL / UNITS[k].milliwatts ||
                out->total_milliwatts >
                    MAX_TOTAL - value * UNITS[k].milliwatts) {
                out->malformed = 1;
            } else if (out->count >= MAX_TERMS) {
                out->too_many = 1;
            } else {
                out->total_milliwatts +=
                    value * UNITS[k].milliwatts;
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
    if (a.count == 0 || b.count == 0) return V_REVIEW_POWER;
    if (a.total_milliwatts != b.total_milliwatts)
        return V_REVIEW_POWER;
    return V_OK;
}

struct fixture {
    const char *bn;
    const char *en;
    enum verdict want;
    const char *name;
};

static const struct fixture FIXTURES[] = {
    {"মোটরটা ৫ কিলোওয়াট।",
     "The motor is 5 kilowatts.", V_OK, "same-kw"},
    {"মোটরটা ৫ কিলোওয়াট।",
     "The motor is 5000 watts.", V_OK, "kw-to-w"},
    {"কারখানার ক্ষমতা ২ মেগাওয়াট।",
     "The plant capacity is 2000 kW.", V_OK, "mw-to-kw"},
    {"বিদ্যুৎকেন্দ্রটা ১ গিগাওয়াট।",
     "The power station is 1000 megawatts.", V_OK, "gw-to-mw"},
    {"বাল্বটা ৬০ ওয়াটের।",
     "The bulb is 60000 milliwatts.", V_OK, "w-to-mw"},
    {"ক্ষমতা ১ কিলোওয়াট ৫০০ ওয়াট বাড়ল।",
     "The power rose by 1500 watts.", V_OK, "compound-to-w"},
    {"ক্ষমতা ৫ কিলোওয়াটে মাপা হলো।",
     "The power was measured as 5 kW.", V_OK, "inflected-kw"},
    {"বাল্বটা ৭ ওয়াট।",
     "The bulb is 7 W.", V_OK, "w-abbrev"},
    {"সেন্সরটা ৩ মিলিওয়াট।",
     "The sensor is 3 mW.", V_OK, "mw-abbrev"},
    {"আজ ভালো দিন।", "Today is a good day.", V_OK, "no-power"},
    {"বিদ্যুৎ খরচ ১ কিলোওয়াট-ঘণ্টা।",
     "The electricity used was 1 kilowatt-hour.",
     V_OK, "energy-not-power"},
    {"বিদ্যুৎ খরচ ৩ কিলোওয়াট ঘণ্টা।",
     "The electricity used was 3 kWh.",
     V_OK, "energy-space-not-power"},
    {"মোটরটা ৫ কিলোওয়াট।",
     "The motor is 5 watts.", V_REVIEW_POWER, "kw-w-swap"},
    {"কারখানার ক্ষমতা ২ মেগাওয়াট।",
     "The plant capacity is 2 kW.", V_REVIEW_POWER, "mw-kw-swap"},
    {"ক্ষমতা ২ মেগাওয়াট।",
     "The power is 2 mW.", V_REVIEW_POWER, "mw-case-mismatch"},
    {"ক্ষমতা ৩০ কিলোওয়াট।",
     "The power is 31 kW.", V_REVIEW_POWER, "off-by-one"},
    {"ক্ষমতা ৩০ কিলোওয়াট।",
     "The power is large.", V_REVIEW_POWER, "dropped"},
    {"ক্ষমতা অনেক।",
     "The power is 30 kW.", V_REVIEW_POWER, "added"},
    {"ক্ষমতা ১.৫ কিলোওয়াট।",
     "The power is 1500 watts.",
     V_REVIEW_POWER, "decimal-not-recognised"},
    {"মোটরটা ৫ কিলোওয়াট।",
     "The motor is 5 hp.", V_REVIEW_POWER, "hp-unrecognised"},
    {"বিদ্যুৎ খরচ ১ কিলোওয়াট-ঘণ্টা।",
     "The power is 1 kilowatt.",
     V_REVIEW_POWER, "energy-vs-power"},
    {"ক্ষমতা ০৩ কিলোওয়াট।",
     "The power is 3 kW.", V_REVIEW_MALFORMED, "leading-zero-bn"},
    {"ক্ষমতা ৩ কিলোওয়াট।",
     "The power is 03 kW.", V_REVIEW_MALFORMED, "leading-zero-en"},
    {"ক্ষমতা -৩ কিলোওয়াট।",
     "The power is -3 kW.", V_REVIEW_MALFORMED, "negative-power"},
    {"", "The power is 3 kW.", V_HARD_EMPTY, "empty-bn"},
    {"ক্ষমতা ৩ কিলোওয়াট।", "   ", V_HARD_EMPTY, "blank-en"},
    {NULL, "The power is 3 kW.", V_HARD_EMPTY, "null-bn"},
    {"\xff", "The power is 3 kW.",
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
    if (judge(long_side, "The power is 3 kW.")
            != V_HARD_TOO_LONG) {
        failures++;
        printf("FAIL too-long\n");
    }
    checks++;
    if (judge("১ ওয়াট ২ ওয়াট ৩ ওয়াট ৪ ওয়াট ৫ ওয়াট "
              "৬ ওয়াট ৭ ওয়াট ৮ ওয়াট ৯ ওয়াট",
              "many") != V_HARD_TOO_LONG) {
        failures++;
        printf("FAIL too-many\n");
    }
    /* Exhaustive small conversion sweeps: n kW == n*1000 W (and
     * n*1000+1 W never equals it); n MW == n*1000 kW;
     * n W == n*1000 mW. Fixtures built by snprintf, judged
     * through the same public path. */
    for (int n = 1; n <= 50; n++) {
        char bn[128], en[128], en_bad[128];
        snprintf(bn, sizeof bn, "%d kilowatts", n);
        snprintf(en, sizeof en, "%d watts", n * 1000);
        snprintf(en_bad, sizeof en_bad, "%d watts", n * 1000 + 1);
        checks += 2;
        if (judge(bn, en) != V_OK) {
            failures++;
            printf("FAIL sweep-ok n=%d\n", n);
        }
        if (judge(bn, en_bad) != V_REVIEW_POWER) {
            failures++;
            printf("FAIL sweep-bad n=%d\n", n);
        }
    }
    for (int n = 1; n <= 20; n++) {
        char bn[128], en[128];
        snprintf(bn, sizeof bn, "%d MW", n);
        snprintf(en, sizeof en, "%d kilowatts", n * 1000);
        checks++;
        if (judge(bn, en) != V_OK) {
            failures++;
            printf("FAIL sweep-mw n=%d\n", n);
        }
    }
    for (int n = 1; n <= 20; n++) {
        char bn[128], en[128];
        snprintf(bn, sizeof bn, "%d watts", n);
        snprintf(en, sizeof en, "%d milliwatts", n * 1000);
        checks++;
        if (judge(bn, en) != V_OK) {
            failures++;
            printf("FAIL sweep-mwatt n=%d\n", n);
        }
    }
    printf("data-26 power parity: %d checks, %d failures\n",
           checks, failures);
    if (failures != 0) return 1;
    printf("power-parity-data26-ok\n");
    return 0;
}
