/* data-17: fraction parity gate for Bangla-English pairs.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion agi-lab #1747,
 * leader permission brainGAS #1741, owner explicitly approved
 * clone work / push despite flags 2026-12-30. Bangla fixtures
 * below are own-written and owner-unreviewed; no borrowed
 * corpus. Companion dialogue data:
 * data/fraction-dialogue-v0.1-data17.md (same provenance).
 *
 * Why: data-16 compares ordinals, data-15 clock times, data-14
 * weekdays, data-13 dates and data-08 numeral values, but no pair
 * gate compares fractions. "অর্ধেক" rendered "one quarter", "৩/৪"
 * rendered "two thirds", or a fraction dropped entirely keeps
 * every other gate quiet yet changes the taught quantity.
 *
 * Method: extract fractions from each side, canonicalise each by
 * gcd reduction (২/৪ == অর্ধেক == half), compare as a MULTISET
 * (order may differ with Bangla word order, duplicates may not).
 * Recognised shapes:
 *   1/2  3/4  ১/২  ৩/৪        numeric, ASCII or Bangla digits
 *   half, one third, two thirds, one quarter, three quarters,
 *   one fifth ... nine tenths  English word fractions (table)
 *   অর্ধেক, এক-তৃতীয়াংশ, দুই-তৃতীয়াংশ, এক-চতুর্থাংশ,
 *   তিন-চতুর্থাংশ, এক-পঞ্চমাংশ ... নয়-দশমাংশ
 *                               Bangla word fractions (table,
 *                               own-written, owner-unreviewed)
 * A zero denominator, a leading zero, or an over-long digit run
 * is malformed on either side.
 *
 * Classification (precedence top to bottom):
 *   HARD_INVALID_UTF8   either side is not strict UTF-8.
 *   HARD_TOO_LONG       either side exceeds the bounded scan, or
 *                       carries more fractions than the bound.
 *   HARD_EMPTY          either side is NULL, empty, whitespace.
 *   REVIEW_MALFORMED    a fraction-shaped but wrong token.
 *   REVIEW_FRACTION     canonical fraction multisets differ.
 *   OK                  multisets match, incl. no-fraction pairs.
 *
 * REVIEW is never rejection. Known limits, by design: percent and
 * decimal forms are NOT recognised (a percent side vs a fraction
 * side flags REVIEW_FRACTION, it never passes silently); "half"
 * in "half past three" would count as 1/2, so clock pairs belong
 * to data-15, not here; date shapes like 12/05 read as fractions
 * (identical dates still match each other); colloquial Bangla
 * সিকি / পৌনে / দেড় are not guessed; glued forms ("halfway")
 * do not count. Fraction parity proves nothing about whether the
 * surrounding translation is right.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum verdict {
    V_OK = 0,
    V_REVIEW_FRACTION,
    V_REVIEW_MALFORMED,
    V_HARD_EMPTY,
    V_HARD_TOO_LONG,
    V_HARD_INVALID_UTF8
};

#define MAX_SCAN 4096
#define MAX_FRACS 8

struct frac {
    long num;
    long den;
};

struct phrase {
    const char *text;
    long num;
    long den;
};

/* Longest first within each family so "one half" wins over "half"
 * and "three quarters" over any shorter tail. */
static const struct phrase PHRASES[] = {
    {"three quarters", 3, 4}, {"three fourths", 3, 4},
    {"three fifths", 3, 5},   {"three eighths", 3, 8},
    {"one quarter", 1, 4},    {"one fourth", 1, 4},
    {"two thirds", 2, 3},     {"one third", 1, 3},
    {"one fifth", 1, 5},      {"two fifths", 2, 5},
    {"four fifths", 4, 5},    {"one sixth", 1, 6},
    {"one eighth", 1, 8},     {"one tenth", 1, 10},
    {"nine tenths", 9, 10},   {"one half", 1, 2},
    {"a quarter", 1, 4},      {"a half", 1, 2},
    {"half", 1, 2},
    {"এক-তৃতীয়াংশ", 1, 3},   {"দুই-তৃতীয়াংশ", 2, 3},
    {"এক-চতুর্থাংশ", 1, 4},   {"তিন-চতুর্থাংশ", 3, 4},
    {"এক-পঞ্চমাংশ", 1, 5},    {"দুই-পঞ্চমাংশ", 2, 5},
    {"তিন-পঞ্চমাংশ", 3, 5},   {"চার-পঞ্চমাংশ", 4, 5},
    {"এক-ষষ্ঠাংশ", 1, 6},     {"এক-অষ্টমাংশ", 1, 8},
    {"তিন-অষ্টমাংশ", 3, 8},   {"এক-দশমাংশ", 1, 10},
    {"নয়-দশমাংশ", 9, 10},    {"অর্ধেক", 1, 2},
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

static long gcd_long(long a, long b)
{
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b) { long t = a % b; a = b; b = t; }
    return a ? a : 1;
}

/* Digit value at byte i (ASCII or Bangla digit U+09E6..U+09EF,
 * UTF-8 E0 A7 A6..AF), or -1. *width receives the byte width. */
static int digit_at(const unsigned char *s, size_t n, size_t i,
                    size_t *width)
{
    if (i >= n) return -1;
    if (s[i] >= '0' && s[i] <= '9') { *width = 1; return s[i] - '0'; }
    if (i + 2 < n && s[i] == 0xE0 && s[i + 1] == 0xA7 &&
        s[i + 2] >= 0xA6 && s[i + 2] <= 0xAF) {
        *width = 3;
        return s[i + 2] - 0xA6;
    }
    return -1;
}

static int is_word_byte(unsigned char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9') || c >= 0x80;
}

static int phrase_at(const unsigned char *s, size_t n, size_t i,
                     const struct phrase *p)
{
    size_t m = strlen(p->text);
    if (i + m > n) return 0;
    for (size_t k = 0; k < m; k++) {
        unsigned char a = s[i + k];
        unsigned char b = (unsigned char)p->text[k];
        if (a >= 'A' && a <= 'Z') a = (unsigned char)(a - 'A' + 'a');
        if (a != b) return 0;
    }
    if (i > 0 && is_word_byte(s[i - 1])) return 0;
    if (i + m < n && is_word_byte(s[i + m])) return 0;
    return 1;
}

/* Returns 0 ok, 1 malformed, 2 too many. */
static int extract(const char *text, struct frac *out, size_t *count)
{
    const unsigned char *s = (const unsigned char *)text;
    size_t n = strlen(text);
    size_t i = 0;
    *count = 0;
    while (i < n) {
        size_t w = 0;
        int d = digit_at(s, n, i, &w);
        int matched = 0;
        if (d >= 0 && (i == 0 || !is_word_byte(s[i - 1]))) {
            /* Possible numeric fraction: digits '/' digits. */
            size_t j = i;
            long num = 0, den = 0;
            int num_digits = 0, den_digits = 0;
            int num_lead_zero = (d == 0);
            int den_lead_zero = 0;
            size_t ww = 0;
            int dd;
            while ((dd = digit_at(s, n, j, &ww)) >= 0) {
                if (num_digits < 5) num = num * 10 + dd;
                num_digits++;
                j += ww;
            }
            if (j < n && s[j] == '/') {
                size_t k = j + 1;
                int first = 1;
                while ((dd = digit_at(s, n, k, &ww)) >= 0) {
                    if (first) den_lead_zero = (dd == 0);
                    first = 0;
                    if (den_digits < 5) den = den * 10 + dd;
                    den_digits++;
                    k += ww;
                }
                if (den_digits > 0) {
                    if (den == 0 || num_digits > 4 || den_digits > 4 ||
                        (num_lead_zero && num_digits > 1) ||
                        (den_lead_zero && den_digits > 1) ||
                        (k < n && s[k] == '/'))
                        return 1;
                    if (*count >= MAX_FRACS) return 2;
                    {
                        long g = gcd_long(num, den);
                        out[*count].num = num / g;
                        out[*count].den = den / g;
                        (*count)++;
                    }
                    i = k;
                    matched = 1;
                }
            }
        }
        if (matched) continue;
        for (size_t p = 0; p < sizeof(PHRASES) / sizeof(PHRASES[0]);
             p++) {
            if (phrase_at(s, n, i, &PHRASES[p])) {
                if (*count >= MAX_FRACS) return 2;
                out[*count].num = PHRASES[p].num;
                out[*count].den = PHRASES[p].den;
                (*count)++;
                i += strlen(PHRASES[p].text);
                matched = 1;
                break;
            }
        }
        if (!matched) i++;
    }
    /* Insertion sort by (num, den) for multiset compare. */
    for (size_t a = 1; a < *count; a++) {
        struct frac key = out[a];
        size_t b = a;
        while (b > 0 && (out[b - 1].num > key.num ||
               (out[b - 1].num == key.num &&
                out[b - 1].den > key.den))) {
            out[b] = out[b - 1];
            b--;
        }
        out[b] = key;
    }
    return 0;
}

static int side_state(const char *text, struct frac *out,
                      size_t *count, enum verdict *hard)
{
    size_t n, i;
    int blank = 1;
    if (!text) { *hard = V_HARD_EMPTY; return 0; }
    n = strlen(text);
    if (n > MAX_SCAN) { *hard = V_HARD_TOO_LONG; return 0; }
    if (!valid_utf8((const unsigned char *)text, n)) {
        *hard = V_HARD_INVALID_UTF8;
        return 0;
    }
    for (i = 0; i < n; i++)
        if (text[i] != ' ' && text[i] != '\t' && text[i] != '\n' &&
            text[i] != '\r')
            blank = 0;
    if (blank) { *hard = V_HARD_EMPTY; return 0; }
    {
        int r = extract(text, out, count);
        if (r == 2) { *hard = V_HARD_TOO_LONG; return 0; }
        if (r == 1) { *hard = V_REVIEW_MALFORMED; return 0; }
    }
    return 1;
}

static enum verdict check_pair(const char *bn, const char *en)
{
    struct frac a[MAX_FRACS], b[MAX_FRACS];
    size_t na = 0, nb = 0;
    enum verdict hard = V_OK;
    if (!side_state(bn, a, &na, &hard)) return hard;
    if (!side_state(en, b, &nb, &hard)) return hard;
    if (na != nb) return V_REVIEW_FRACTION;
    for (size_t i = 0; i < na; i++)
        if (a[i].num != b[i].num || a[i].den != b[i].den)
            return V_REVIEW_FRACTION;
    return V_OK;
}

static long checks = 0;
static long failures = 0;

static void expect(const char *bn, const char *en, enum verdict want,
                   const char *label)
{
    enum verdict got = check_pair(bn, en);
    checks++;
    if (got != want) {
        failures++;
        printf("FAIL %s: want %d got %d\n", label, (int)want,
               (int)got);
    }
}

int main(void)
{
    /* The 15 companion dialogue pairs must all pass. */
    expect("অর্ধেক রুটিটা আমার।", "Half of the bread is mine.", V_OK, "d1");
    expect("কেকের এক-চতুর্থাংশ বাকি আছে।",
           "One quarter of the cake remains.", V_OK, "d2");
    expect("সে কাজের ৩/৪ অংশ শেষ করেছে।",
           "He has finished three quarters of the work.", V_OK, "d3");
    expect("দুই-তৃতীয়াংশ ছাত্র এসেছে।",
           "Two thirds of the students have come.", V_OK, "d4");
    expect("আমি বইটার এক-তৃতীয়াংশ পড়েছি।",
           "I have read one third of the book.", V_OK, "d5");
    expect("জমির ১/২ অংশে ধান আছে।", "1/2 of the land has rice.",
           V_OK, "d6");
    expect("পাত্রটা তিন-পঞ্চমাংশ ভরা।",
           "The vessel is three fifths full.", V_OK, "d7");
    expect("দাম এক-দশমাংশ কমেছে।", "The price fell by one tenth.",
           V_OK, "d8");
    expect("নয়-দশমাংশ মানুষ একমত।",
           "Nine tenths of the people agree.", V_OK, "d9");
    expect("সে আয়ের এক-পঞ্চমাংশ সঞ্চয় করে।",
           "He saves one fifth of his income.", V_OK, "d10");
    expect("২/৪ আর অর্ধেক একই কথা।",
           "2/4 and half are the same thing.", V_OK, "d11");
    expect("চিনির এক-অষ্টমাংশ দাও।",
           "Add one eighth of the sugar.", V_OK, "d12");
    expect("পথের তিন-অষ্টমাংশ বাকি।",
           "Three eighths of the road remains.", V_OK, "d13");
    expect("চার-পঞ্চমাংশ কাজ শেষ, এক-পঞ্চমাংশ বাকি।",
           "One fifth remains; four fifths of the work is done.",
           V_OK, "d14-reorder");
    expect("সময়ের এক-ষষ্ঠাংশ গেছে।",
           "One sixth of the time has passed.", V_OK, "d15");

    /* Reduction and form rotation. */
    expect("অর্ধেক", "2/4", V_OK, "reduce-en");
    expect("৬/৮", "three quarters", V_OK, "reduce-bn");
    expect("এক-পঞ্চমাংশ", "20/100", V_OK, "reduce-big");
    expect("Half", "অর্ধেক", V_OK, "case");
    expect("কোনো ভগ্নাংশ নেই।", "No fraction here.", V_OK, "none");
    expect("halfway home", "অর্ধেক পথ", V_REVIEW_FRACTION, "glued");

    /* Mismatches flag REVIEW, never pass silently. */
    expect("অর্ধেক রুটি", "One quarter of the bread",
           V_REVIEW_FRACTION, "wrong-value");
    expect("৩/৪ অংশ", "two thirds", V_REVIEW_FRACTION, "wrong-num");
    expect("অর্ধেক", "the bread", V_REVIEW_FRACTION, "dropped");
    expect("রুটি", "half the bread", V_REVIEW_FRACTION, "added");
    expect("অর্ধেক আর অর্ধেক", "half", V_REVIEW_FRACTION, "dup-count");
    expect("এক-তৃতীয়াংশ", "33 percent", V_REVIEW_FRACTION, "percent");

    /* Malformed shapes. */
    expect("১/০ অংশ", "1/0", V_REVIEW_MALFORMED, "zero-den");
    expect("01/2", "half", V_REVIEW_MALFORMED, "lead-zero");
    expect("1/02", "half", V_REVIEW_MALFORMED, "lead-zero-den");
    expect("1/2/3", "half", V_REVIEW_MALFORMED, "double-slash");
    expect("12345/2", "half", V_REVIEW_MALFORMED, "overlong");

    /* Hard states. */
    expect("", "half", V_HARD_EMPTY, "empty-bn");
    expect("অর্ধেক", "   ", V_HARD_EMPTY, "blank-en");
    expect(NULL, "half", V_HARD_EMPTY, "null");
    expect("\xff\xfe", "half", V_HARD_INVALID_UTF8, "bad-utf8");
    expect("half half half half half half half half half",
           "অর্ধেক", V_HARD_TOO_LONG, "too-many");

    printf("data-17 fraction parity: %ld checks, %ld failures\n",
           checks, failures);
    if (failures) return 1;
    printf("fraction-parity-data17-ok\n");
    return 0;
}
