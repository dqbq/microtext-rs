/* data-28: frequency parity gate for Bangla-English pairs.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion posted in agi-lab
 * by data-28 (message #2171), leader permission #2164, owner
 * explicitly approved clone work / push despite flags 2026-12-30.
 * Bangla fixtures are own-written and owner-unreviewed; no
 * borrowed corpus.
 *
 * Why: no *_data*.c gate covered frequency (checked via gh api;
 * data-27 is line length, data-26 is power). "৫ মেগাহার্টজ"
 * rendered "5 kHz" keeps the digit plausible while shrinking
 * the frequency 1000-fold, and abbreviation case is load-bearing:
 * MHz (megahertz) vs mHz (millihertz) differ by 10^9.
 *
 * Method: sum integer frequencies in canonical millihertz
 * (mHz = 1, Hz = 1000, kHz = 1000000, MHz = 1000000000,
 * GHz = 1000000000000, THz = 1000000000000000), so conversions
 * and compounds agree exactly in integers: 2 MHz == 2000 kHz,
 * 1 GHz == 1000 MHz, 1 kHz + 500 Hz == 1500 Hz.
 * Recognised shapes (ASCII or Bangla digits, optional space):
 *   5 hertz, 5 Hz, 5 kilohertz, 5 kHz, 5 megahertz, 5 MHz,
 *   5 gigahertz, 5 GHz, 5 terahertz, 5 THz, 5 millihertz, 5 mHz,
 *   ৫ হার্টজ, ৫ কিলোহার্টজ, ৫ মেগাহার্টজ, ৫ গিগাহার্টজ,
 *   ৫ টেরাহার্টজ, ৫ মিলিহার্টজ
 * Abbreviations are case-sensitive on purpose: "mHz" must never
 * read as "MHz", and lowercase "hz" is not recognised, so it
 * flags REVIEW against a recognised frequency rather than
 * passing silently. Bangla unit prefixes also match inside
 * inflected forms (e.g. মেগাহার্টজে).
 * Leading zero, negative, over-large, or too many terms is
 * malformed. Decimals/fractions are not recognised (glued to
 * '.' or '/' and skipped, so decimal vs recognised flags
 * REVIEW_FREQ, never passes silently); spelled-out numbers are
 * invisible on both sides. RPM is not recognised: it is a
 * rotation rate, and silently equating it with Hz would hide
 * the 60x factor. Total conflates separate frequencies with
 * the same sum. Frequency parity proves nothing about whether
 * the translation is right.
 *
 * Classification (precedence top to bottom):
 *   HARD_INVALID_UTF8, HARD_TOO_LONG, HARD_EMPTY,
 *   REVIEW_MALFORMED, REVIEW_FREQ, OK (incl. no-frequency pairs).
 * REVIEW is never rejection.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum verdict {
    V_OK = 0, V_REVIEW_FREQ, V_REVIEW_MALFORMED,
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
 * boundary after the unit, so "5 hertzz" and "5 Hz2" never
 * match as frequency. */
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

struct unit { const char *text; long long millihertz; int kind; };
/* Longest forms first so Bangla কিলোহার্টজ / মেগাহার্টজ /
 * গিগাহার্টজ / টেরাহার্টজ / মিলিহার্টজ win over the হার্টজ
 * suffix, and abbreviations win over bare "Hz". */
static const struct unit UNITS[] = {
    {"terahertz", 1000000000000000LL, 1},
    {"gigahertz", 1000000000000LL, 1},
    {"megahertz", 1000000000LL, 1},
    {"kilohertz", 1000000LL, 1},
    {"millihertz", 1LL, 1},
    {"hertz", 1000LL, 1},
    {"THz", 1000000000000000LL, 2},
    {"GHz", 1000000000000LL, 2},
    {"MHz", 1000000000LL, 2},
    {"kHz", 1000000LL, 2},
    {"mHz", 1LL, 2},
    {"Hz", 1000LL, 2},
    {"টেরাহার্টজ", 1000000000000000LL, 0},
    {"গিগাহার্টজ", 1000000000000LL, 0},
    {"মেগাহার্টজ", 1000000000LL, 0},
    {"কিলোহার্টজ", 1000000LL, 0},
    {"মিলিহার্টজ", 1LL, 0},
    {"হার্টজ", 1000LL, 0},
};

struct scan_result {
    long long total_millihertz;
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
         * not a standalone integer frequency: skip the term. */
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
                value > MAX_TOTAL / UNITS[u].millihertz ||
                r.count >= MAX_TERMS) {
                r.malformed = 1;
            } else {
                long long add = value * UNITS[u].millihertz;
                if (add > MAX_TOTAL - r.total_millihertz)
                    r.malformed = 1;
                else {
                    r.total_millihertz += add;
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
    if ((ra.count == 0) != (rb.count == 0)) return V_REVIEW_FREQ;
    if (ra.total_millihertz != rb.total_millihertz) return V_REVIEW_FREQ;
    return V_OK;
}

struct pair { const char *a; const char *b; enum verdict want; };

int main(void)
{
    static const struct pair PAIRS[] = {
        {"৫ মেগাহার্টজ", "5 MHz", V_OK},
        {"2 MHz", "2000 kHz", V_OK},
        {"১ গিগাহার্টজ", "1000 MHz", V_OK},
        {"500 mHz", "৫০০ মিলিহার্টজ", V_OK},
        {"1 kHz 500 Hz", "1500 Hz", V_OK},
        {"60 Hz", "৬০ হার্টজ", V_OK},
        {"3 THz", "৩ টেরাহার্টজ", V_OK},
        {"no signal here", "কোনো সংকেত নেই", V_OK},
        {"৫ মেগাহার্টজ", "5 kHz", V_REVIEW_FREQ},
        {"5 MHz", "5 mHz", V_REVIEW_FREQ},
        {"5 Hz", "no signal", V_REVIEW_FREQ},
        {"0 Hz", "no signal", V_REVIEW_FREQ},
        {"2.5 MHz", "2500 kHz", V_REVIEW_FREQ},
        {"5 hz", "৫ হার্টজ", V_REVIEW_FREQ},
        {"3000 rpm", "50 Hz", V_REVIEW_FREQ},
        {"05 Hz", "5 Hz", V_REVIEW_MALFORMED},
        {"-5 Hz", "5 Hz", V_REVIEW_MALFORMED},
        {"", "5 Hz", V_HARD_EMPTY},
        {"   ", "x", V_HARD_EMPTY},
        {"\xff\xfe", "5 Hz", V_HARD_INVALID_UTF8},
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
    if (classify(big, "5 Hz") != V_HARD_TOO_LONG) {
        printf("FAIL too-long\n");
        fails++;
    }
    if (fails) {
        printf("frequency_parity_gate_data28: %d FAIL\n", fails);
        return 1;
    }
    printf("frequency_parity_gate_data28: OK (%zu pairs + too-long)\n",
           sizeof(PAIRS) / sizeof(PAIRS[0]));
    return 0;
}
