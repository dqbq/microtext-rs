/* data-29: pressure parity gate for Bangla-English pairs.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion posted in agi-lab
 * by data-29 (message #2201), leader permission #2198, owner
 * explicitly approved clone work / push despite flags 2026-12-30,
 * API route used. Bangla fixtures are own-written and
 * owner-unreviewed; no borrowed corpus.
 *
 * Why: no *_data*.c gate covered pressure (checked via gh api;
 * data-28 is frequency, data-26 is power). The classic trap is
 * the near-miss: 1 atm and 1 bar look interchangeable in casual
 * translation but differ by 1325 Pa, and "৫ বার" rendered
 * "5 kPa" shrinks the pressure 100-fold while keeping the digit.
 *
 * Method: sum integer pressures in canonical pascals, using
 * only conversions that are exact in integers:
 *   Pa = 1, hPa = 100, mbar = 100, kPa = 1000,
 *   bar = 100000, atm = 101325 (exact by definition),
 *   MPa = 1000000, GPa = 1000000000.
 * So compounds agree exactly: 1 bar == 100 kPa,
 * 1013 mbar == 1013 hPa, 1 bar + 50 kPa == 150 kPa,
 * while 1 atm != 1 bar.
 * Recognised shapes (ASCII or Bangla digits, optional space):
 *   5 pascal(s), 5 Pa, 5 hectopascal(s), 5 hPa,
 *   5 kilopascal(s), 5 kPa, 5 megapascal(s), 5 MPa,
 *   5 gigapascal(s), 5 GPa, 5 bar(s), 5 millibar(s), 5 mbar,
 *   5 atmosphere(s), 5 atm,
 *   ৫ প্যাস্কাল, ৫ হেক্টোপ্যাস্কাল, ৫ কিলোপ্যাস্কাল,
 *   ৫ মেগাপ্যাস্কাল, ৫ গিগাপ্যাস্কাল, ৫ বার, ৫ মিলিবার
 * Abbreviations are case-sensitive on purpose: "mPa"
 * (millipascal, not an integer number of pascals) and lowercase
 * "pa" are not recognised, so they flag REVIEW against a
 * recognised pressure rather than passing silently. Bangla unit
 * prefixes also match inside inflected forms (e.g. বারে).
 * psi, torr and mmHg are deliberately not recognised: none is
 * an exact integer number of pascals, and equating them would
 * smuggle in a rounded conversion. বার also means "times/day"
 * in ordinary Bangla; counted as bar here, so a non-pressure
 * "৫ বার" against an English side with no pressure flags
 * REVIEW (the safe direction), never passes silently.
 * Leading zero, negative, over-large, or too many terms is
 * malformed. Decimals/fractions are not recognised (glued to
 * '.' or '/' and skipped, so decimal vs recognised flags
 * REVIEW_PRESSURE, never passes silently); spelled-out numbers
 * are invisible on both sides. Total conflates separate
 * pressures with the same sum. Pressure parity proves nothing
 * about whether the translation is right.
 *
 * Classification (precedence top to bottom):
 *   HARD_INVALID_UTF8, HARD_TOO_LONG, HARD_EMPTY,
 *   REVIEW_MALFORMED, REVIEW_PRESSURE, OK (incl. no-pressure
 *   pairs). REVIEW is never rejection.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum verdict {
    V_OK = 0, V_REVIEW_PRESSURE, V_REVIEW_MALFORMED,
    V_HARD_EMPTY, V_HARD_TOO_LONG, V_HARD_INVALID_UTF8
};

#define MAX_SCAN 4096
#define MAX_TERMS 8
#define MAX_VALUE 1000000LL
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
 * boundary after the unit, so "5 barsx" and "5 Pa2" never
 * match as pressure. */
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

struct unit { const char *text; long long pascals; int kind; };
/* Longest forms first so plurals win over singulars, Bangla
 * মিলিবার wins over the বার suffix, and abbreviations win
 * over bare "Pa". */
static const struct unit UNITS[] = {
    {"gigapascals", 1000000000LL, 1},
    {"gigapascal", 1000000000LL, 1},
    {"megapascals", 1000000LL, 1},
    {"megapascal", 1000000LL, 1},
    {"kilopascals", 1000LL, 1},
    {"kilopascal", 1000LL, 1},
    {"hectopascals", 100LL, 1},
    {"hectopascal", 100LL, 1},
    {"atmospheres", 101325LL, 1},
    {"atmosphere", 101325LL, 1},
    {"millibars", 100LL, 1},
    {"millibar", 100LL, 1},
    {"pascals", 1LL, 1},
    {"pascal", 1LL, 1},
    {"bars", 100000LL, 1},
    {"bar", 100000LL, 1},
    {"GPa", 1000000000LL, 2},
    {"MPa", 1000000LL, 2},
    {"kPa", 1000LL, 2},
    {"hPa", 100LL, 2},
    {"mbar", 100LL, 2},
    {"atm", 101325LL, 2},
    {"Pa", 1LL, 2},
    {"গিগাপ্যাস্কাল", 1000000000LL, 0},
    {"মেগাপ্যাস্কাল", 1000000LL, 0},
    {"কিলোপ্যাস্কাল", 1000LL, 0},
    {"হেক্টোপ্যাস্কাল", 100LL, 0},
    {"মিলিবার", 100LL, 0},
    {"প্যাস্কাল", 1LL, 0},
    {"বার", 100000LL, 0},
};

struct scan_result {
    long long total_pascals;
    int count;
    int malformed;
};

static struct scan_result scan(const char *text, size_t n)
{
    const unsigned char *s = (const unsigned char *)text;
    struct scan_result r = {0, 0, 0};
    size_t i = 0;
    while (i < n) {
        size_t w = 0;
        int d = digit_at(s, n, i, &w);
        if (d < 0) { i++; continue; }
        size_t start = i;
        long long value = 0;
        int digits = 0;
        int first = d;
        int over = 0;
        while (i < n) {
            size_t dw = 0;
            int dd = digit_at(s, n, i, &dw);
            if (dd < 0) break;
            if (value > MAX_VALUE) over = 1;
            else value = value * 10 + dd;
            digits++;
            i += dw;
        }
        /* Decimal/fraction tail or identifier-glued digits are
         * not a standalone integer pressure: skip the term. */
        if (start > 0 && (s[start - 1] == '.' || s[start - 1] == '/' ||
                          (s[start - 1] >= 'a' && s[start - 1] <= 'z') ||
                          (s[start - 1] >= 'A' && s[start - 1] <= 'Z')))
            continue;
        if (i < n && s[i] == '.' && i + 1 < n) {
            size_t dw = 0;
            if (digit_at(s, n, i + 1, &dw) >= 0) continue;
        }
        size_t j = i;
        while (j < n && (s[j] == ' ' || s[j] == '\t')) j++;
        int matched = 0;
        for (size_t u = 0; u < sizeof(UNITS) / sizeof(UNITS[0]); u++) {
            size_t uw = 0;
            if (!match_unit(s, n, j, UNITS[u].text, UNITS[u].kind, &uw))
                continue;
            matched = 1;
            if ((digits > 1 && first == 0) ||
                (start > 0 && s[start - 1] == '-') || over ||
                value > MAX_VALUE ||
                value > MAX_TOTAL / UNITS[u].pascals ||
                r.count >= MAX_TERMS) {
                r.malformed = 1;
            } else {
                long long add = value * UNITS[u].pascals;
                if (add > MAX_TOTAL - r.total_pascals)
                    r.malformed = 1;
                else {
                    r.total_pascals += add;
                    r.count++;
                }
            }
            i = j + uw;
            break;
        }
        if (!matched) continue; /* i already past the number */
    }
    return r;
}

static enum verdict classify(const char *a, const char *b)
{
    size_t na = strlen(a), nb = strlen(b);
    if (!valid_utf8((const unsigned char *)a, na) ||
        !valid_utf8((const unsigned char *)b, nb))
        return V_HARD_INVALID_UTF8;
    if (na > MAX_SCAN || nb > MAX_SCAN) return V_HARD_TOO_LONG;
    if (is_blank(a, na) || is_blank(b, nb)) return V_HARD_EMPTY;
    struct scan_result ra = scan(a, na);
    struct scan_result rb = scan(b, nb);
    if (ra.malformed || rb.malformed) return V_REVIEW_MALFORMED;
    if ((ra.count == 0) != (rb.count == 0)) return V_REVIEW_PRESSURE;
    if (ra.total_pascals != rb.total_pascals) return V_REVIEW_PRESSURE;
    return V_OK;
}

struct pair { const char *a; const char *b; enum verdict want; };

int main(void)
{
    static const struct pair PAIRS[] = {
        {"৫ কিলোপ্যাস্কাল", "5000 Pa", V_OK},
        {"1 bar", "100 kPa", V_OK},
        {"১০১৩ মিলিবার", "1013 hPa", V_OK},
        {"1 atm", "101325 Pa", V_OK},
        {"2 MPa", "2000 kPa", V_OK},
        {"১ গিগাপ্যাস্কাল", "1000 MPa", V_OK},
        {"1 bar 50 kPa", "150 kPa", V_OK},
        {"3 atmospheres", "৩০৩৯৭৫ প্যাস্কাল", V_OK},
        {"no pressure here", "কোনো চাপ নেই", V_OK},
        {"৫ বার", "5 kPa", V_REVIEW_PRESSURE},
        {"1 atm", "1 bar", V_REVIEW_PRESSURE},
        {"5 Pa", "no pressure", V_REVIEW_PRESSURE},
        {"0 Pa", "no pressure", V_REVIEW_PRESSURE},
        {"2.5 bar", "250 kPa", V_REVIEW_PRESSURE},
        {"5 pa", "৫ প্যাস্কাল", V_REVIEW_PRESSURE},
        {"5 mPa", "5 Pa", V_REVIEW_PRESSURE},
        {"30 psi", "207 kPa", V_REVIEW_PRESSURE},
        {"05 Pa", "5 Pa", V_REVIEW_MALFORMED},
        {"-5 Pa", "5 Pa", V_REVIEW_MALFORMED},
        {"", "5 Pa", V_HARD_EMPTY},
        {"   ", "x", V_HARD_EMPTY},
        {"\xff\xfe", "5 Pa", V_HARD_INVALID_UTF8},
    };
    int fails = 0;
    for (size_t k = 0; k < sizeof(PAIRS) / sizeof(PAIRS[0]); k++) {
        enum verdict got = classify(PAIRS[k].a, PAIRS[k].b);
        if (got != PAIRS[k].want) {
            printf("FAIL pair %zu: got %d want %d\n",
                   k, (int)got, (int)PAIRS[k].want);
            fails++;
        }
    }
    /* Too-long is built, not a giant literal. */
    static char big[MAX_SCAN + 2];
    memset(big, 'a', sizeof(big) - 1);
    big[sizeof(big) - 1] = '\0';
    if (classify(big, "5 Pa") != V_HARD_TOO_LONG) {
        printf("FAIL too-long\n");
        fails++;
    }
    if (fails) {
        printf("pressure_parity_gate_data29: %d FAIL\n", fails);
        return 1;
    }
    printf("pressure_parity_gate_data29: OK (%zu pairs + too-long)\n",
           sizeof(PAIRS) / sizeof(PAIRS[0]));
    return 0;
}
