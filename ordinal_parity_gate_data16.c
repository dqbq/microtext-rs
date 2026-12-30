/* data-16: ordinal parity gate for Bangla-English pairs.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion agi-lab #1705,
 * leader permission brainGAS #1702, owner explicitly approved
 * clone work / push despite flags 2026-12-30. Bangla fixtures
 * below are own-written and owner-unreviewed; no borrowed
 * corpus, no Python. Companion dialogue data:
 * data/ordinal-dialogue-v0.1-data16.md (same provenance).
 *
 * Why: data-15 compares clock times, data-14 weekdays, data-13
 * calendar dates and data-08 numeral values, but no pair gate
 * compares ordinals. "প্রথম" rendered "second", "৩য়" rendered
 * "4th", or an ordinal dropped entirely, keeps every other gate
 * quiet yet changes rank -- exactly what curriculum dialogue
 * about order, floors, chapters and finishing positions teaches.
 * A wrong suffix ("1nd", "১১ম" for 11th) is also a teaching
 * error even when both sides carry the same wrong shape.
 *
 * Method: extract ordinals from each side, canonicalise each to
 * its rank value, compare as a MULTISET (order may differ with
 * Bangla word order, duplicates may not). Recognised shapes:
 *   1st 2nd 3rd 4th 11th 21st   English numeric (ASCII or
 *                               Bangla digits), suffix must be
 *                               the correct one for the value
 *   ১ম ২য় ৩য় ৪র্থ ৫ম ৬ষ্ঠ     Bangla numeric, suffix must be
 *   ৭ম ৮ম ৯ম ১০ম ১১তম ...     the one for the value (table in
 *                               code), optional টি/টা after it
 *   first second third ...      English word ordinals to
 *                               twentieth, plus thirtieth,
 *                               fortieth, fiftieth, hundredth
 *   প্রথম দ্বিতীয় তৃতীয় ...   Bangla word ordinals 1..12
 *                               (own-written, owner-unreviewed)
 * An ordinal-shaped token with a wrong suffix, a zero value or
 * a leading zero is malformed, on either side.
 *
 * Classification (precedence top to bottom):
 *   HARD_INVALID_UTF8   either side is not strict UTF-8.
 *   HARD_TOO_LONG       either side exceeds the bounded scan, or
 *                       carries more ordinals than the bound.
 *   HARD_EMPTY          either side is NULL, empty, whitespace.
 *   REVIEW_MALFORMED    an ordinal-shaped but wrong token.
 *   REVIEW_ORDINAL      canonical rank multisets differ.
 *   OK                  multisets match, incl. no-ordinal pairs.
 *
 * REVIEW is never rejection. Known limits, by design: compound
 * word ordinals ("twenty-first", একবিংশ) are NOT recognised,
 * because guessing compounds would manufacture parity; "last" /
 * শেষ carry no rank and are ignored; a cardinal ("3", ৩) is not
 * an ordinal here, so "chapter 3" vs "৩য় অধ্যায়" flags for
 * review rather than passing silently; glued forms ("1stone")
 * do not count. Ordinal parity proves nothing about whether the
 * surrounding translation is right.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum verdict {
    V_OK = 0,
    V_REVIEW_ORDINAL,
    V_REVIEW_MALFORMED,
    V_HARD_INVALID_UTF8,
    V_HARD_EMPTY,
    V_HARD_TOO_LONG,
    V_COUNT
};

#define MAX_CPS 16384
#define MAX_ORDINALS 64

struct side {
    int ranks[MAX_ORDINALS];
    size_t nranks;
    int invalid;
    int empty;
    int too_long;
    int malformed;
};

/* Strict UTF-8 decode of one codepoint. Returns bytes consumed,
 * or 0 on stray/truncated continuation, overlong form, surrogate,
 * or a codepoint above U+10FFFF. */
static size_t decode_cp(const unsigned char *s, size_t left,
                        uint32_t *cp)
{
    if (left == 0)
        return 0;
    unsigned char c = s[0];
    if (c < 0x80) {
        *cp = c;
        return 1;
    }
    size_t need;
    uint32_t val, min_val;
    if ((c & 0xE0) == 0xC0) {
        need = 2; val = c & 0x1F; min_val = 0x80;
    } else if ((c & 0xF0) == 0xE0) {
        need = 3; val = c & 0x0F; min_val = 0x800;
    } else if ((c & 0xF8) == 0xF0) {
        need = 4; val = c & 0x07; min_val = 0x10000;
    } else {
        return 0;
    }
    if (left < need)
        return 0;
    for (size_t i = 1; i < need; i++) {
        if ((s[i] & 0xC0) != 0x80)
            return 0;
        val = (val << 6) | (uint32_t)(s[i] & 0x3F);
    }
    if (val < min_val || val > 0x10FFFF ||
        (val >= 0xD800 && val <= 0xDFFF))
        return 0;
    *cp = val;
    return need;
}

static uint32_t fold_ascii(uint32_t cp)
{
    if (cp >= 'A' && cp <= 'Z')
        return cp + ('a' - 'A');
    return cp;
}

static int is_digit_cp(uint32_t cp)
{
    return (cp >= '0' && cp <= '9') ||
           (cp >= 0x09E6 && cp <= 0x09EF); /* Bangla digits */
}

static int digit_val(uint32_t cp)
{
    if (cp >= '0' && cp <= '9')
        return (int)(cp - '0');
    return (int)(cp - 0x09E6);
}

static int is_letter_cp(uint32_t cp)
{
    if ((cp >= 'a' && cp <= 'z') || (cp >= 'A' && cp <= 'Z'))
        return 1;
    if (cp >= 0x0980 && cp <= 0x09FF && !is_digit_cp(cp))
        return 1;
    return 0;
}

static int boundary_after(const uint32_t *cps, size_t n, size_t j)
{
    return j >= n || (!is_letter_cp(cps[j]) && !is_digit_cp(cps[j]));
}

/* Codepoints of text matching cps[i..], or 0. */
static size_t match_text(const uint32_t *cps, size_t n, size_t i,
                         const char *text)
{
    const unsigned char *s = (const unsigned char *)text;
    size_t left = strlen(text), j = i;
    while (left > 0) {
        uint32_t cp = 0;
        size_t used = decode_cp(s, left, &cp);
        if (used == 0 || j >= n || cps[j] != fold_ascii(cp))
            return 0;
        s += used;
        left -= used;
        j++;
    }
    return j - i;
}

struct word_ordinal {
    const char *text;
    int rank;
};

/* Word ordinals. Bangla entries own-written, owner-unreviewed. */
static const struct word_ordinal word_ordinals[] = {
    { "first", 1 }, { "second", 2 }, { "third", 3 },
    { "fourth", 4 }, { "fifth", 5 }, { "sixth", 6 },
    { "seventh", 7 }, { "eighth", 8 }, { "ninth", 9 },
    { "tenth", 10 }, { "eleventh", 11 }, { "twelfth", 12 },
    { "thirteenth", 13 }, { "fourteenth", 14 },
    { "fifteenth", 15 }, { "sixteenth", 16 },
    { "seventeenth", 17 }, { "eighteenth", 18 },
    { "nineteenth", 19 }, { "twentieth", 20 },
    { "thirtieth", 30 }, { "fortieth", 40 },
    { "fiftieth", 50 }, { "hundredth", 100 },
    { "প্রথম", 1 }, { "দ্বিতীয়", 2 }, { "তৃতীয়", 3 },
    { "চতুর্থ", 4 }, { "পঞ্চম", 5 }, { "ষষ্ঠ", 6 },
    { "সপ্তম", 7 }, { "অষ্টম", 8 }, { "নবম", 9 },
    { "দশম", 10 }, { "একাদশ", 11 }, { "দ্বাদশ", 12 },
};

/* Correct English suffix for a rank. */
static const char *english_suffix(int rank)
{
    int last_two = rank % 100;
    if (last_two >= 11 && last_two <= 13)
        return "th";
    switch (rank % 10) {
    case 1: return "st";
    case 2: return "nd";
    case 3: return "rd";
    default: return "th";
    }
}

/* Correct Bangla numeric suffix for a rank (own-written,
 * owner-unreviewed): ১ম ২য় ৩য় ৪র্থ ৫ম ৬ষ্ঠ ৭ম ৮ম ৯ম ১০ম,
 * then তম from ১১ on. */
static const char *bangla_suffix(int rank)
{
    switch (rank) {
    case 1: return "ম";
    case 2: return "য়";
    case 3: return "য়";
    case 4: return "র্থ";
    case 5: return "ম";
    case 6: return "ষ্ঠ";
    case 7: return "ম";
    case 8: return "ম";
    case 9: return "ম";
    case 10: return "ম";
    default: return "তম";
    }
}

static void record_rank(struct side *sd, int rank)
{
    if (sd->nranks >= MAX_ORDINALS) {
        sd->too_long = 1;
        return;
    }
    sd->ranks[sd->nranks++] = rank;
}

/* Try a numeric ordinal at cps[i] (a digit). Returns codepoints
 * consumed, or 0 when the token is not ordinal-shaped. An
 * ordinal-shaped but wrong token is consumed and recorded as
 * malformed, never silently dropped. */
static size_t try_numeric(struct side *sd, const uint32_t *cps,
                          size_t n, size_t i)
{
    size_t j = i;
    int value = 0;
    int leading_zero = digit_val(cps[i]) == 0;
    while (j < n && is_digit_cp(cps[j])) {
        if (value <= 9999)
            value = value * 10 + digit_val(cps[j]);
        j++;
    }
    size_t ndigits = j - i;

    /* English suffix, longest surface first (all length 2). */
    static const char *const en_suffixes[] = {
        "st", "nd", "rd", "th",
    };
    for (size_t t = 0; t < sizeof en_suffixes / sizeof en_suffixes[0];
         t++) {
        size_t used = match_text(cps, n, j, en_suffixes[t]);
        if (used == 0)
            continue;
        if (!boundary_after(cps, n, j + used))
            return 0; /* glued to a longer token: does not count */
        if (value < 1 || value > 9999 || ndigits > 4 ||
            (leading_zero && ndigits > 1) ||
            strcmp(en_suffixes[t], english_suffix(value)) != 0)
            sd->malformed = 1;
        else
            record_rank(sd, value);
        return j + used - i;
    }

    /* Bangla suffix, longest first so তম/র্থ/ষ্ঠ win over ম. */
    static const char *const bn_suffixes[] = {
        "তম", "র্থ", "ষ্ঠ", "য়", "ম",
    };
    for (size_t t = 0; t < sizeof bn_suffixes / sizeof bn_suffixes[0];
         t++) {
        size_t used = match_text(cps, n, j, bn_suffixes[t]);
        if (used == 0)
            continue;
        size_t end = j + used;
        /* Optional টি/টা/টায় after the suffix, longest first. */
        static const char *const tails[] = { "টায়", "টি", "টা" };
        for (size_t k = 0; k < sizeof tails / sizeof tails[0]; k++) {
            size_t tused = match_text(cps, n, end, tails[k]);
            if (tused > 0 && boundary_after(cps, n, end + tused)) {
                end += tused;
                break;
            }
        }
        if (!boundary_after(cps, n, end))
            return 0; /* glued to a longer token: does not count */
        if (value < 1 || value > 9999 || ndigits > 4 ||
            (leading_zero && ndigits > 1) ||
            strcmp(bn_suffixes[t], bangla_suffix(value)) != 0)
            sd->malformed = 1;
        else
            record_rank(sd, value);
        return end - i;
    }
    return 0; /* a plain cardinal: not an ordinal here */
}

/* Try a word ordinal at cps[i]. Longest match wins so a longer
 * word is never read as a shorter one. */
static size_t try_word(struct side *sd, const uint32_t *cps, size_t n,
                       size_t i)
{
    size_t best_used = 0;
    int best_rank = 0;
    for (size_t t = 0;
         t < sizeof word_ordinals / sizeof word_ordinals[0]; t++) {
        size_t used = match_text(cps, n, i, word_ordinals[t].text);
        if (used == 0)
            continue;
        size_t end = i + used;
        if (!boundary_after(cps, n, end)) {
            /* Optional টি/টা/টায় after a Bangla word ordinal,
             * as in প্রথমটি. */
            static const char *const tails[] = { "টায়", "টি", "টা" };
            size_t tail = 0;
            for (size_t k = 0; k < sizeof tails / sizeof tails[0];
                 k++) {
                size_t tused = match_text(cps, n, end, tails[k]);
                if (tused > 0 &&
                    boundary_after(cps, n, end + tused)) {
                    tail = tused;
                    break;
                }
            }
            if (tail == 0)
                continue;
            end += tail;
        }
        if (end - i > best_used) {
            best_used = end - i;
            best_rank = word_ordinals[t].rank;
        }
    }
    if (best_used == 0)
        return 0;
    record_rank(sd, best_rank);
    return best_used;
}

static struct side scan_side(const char *text)
{
    static uint32_t cps[MAX_CPS];
    struct side sd;
    memset(&sd, 0, sizeof sd);
    sd.empty = 1;
    if (text == NULL)
        return sd;
    const unsigned char *s = (const unsigned char *)text;
    size_t left = strlen(text), n = 0;
    while (left > 0) {
        uint32_t cp = 0;
        size_t used = decode_cp(s, left, &cp);
        if (used == 0) {
            sd.invalid = 1;
            return sd;
        }
        if (n >= MAX_CPS) {
            sd.too_long = 1;
            return sd;
        }
        if (cp != ' ' && cp != '\t' && cp != '\n' && cp != '\r')
            sd.empty = 0;
        cps[n++] = fold_ascii(cp);
        s += used;
        left -= used;
    }
    size_t i = 0;
    while (i < n) {
        size_t used = 0;
        int start_ok = (i == 0) ||
                       (!is_digit_cp(cps[i - 1]) &&
                        !is_letter_cp(cps[i - 1]));
        if (start_ok && is_digit_cp(cps[i]))
            used = try_numeric(&sd, cps, n, i);
        else if (start_ok && is_letter_cp(cps[i]))
            used = try_word(&sd, cps, n, i);
        i += used ? used : 1;
    }
    return sd;
}

static int multiset_equal(const struct side *a, const struct side *b)
{
    if (a->nranks != b->nranks)
        return 0;
    int used[MAX_ORDINALS];
    memset(used, 0, sizeof used);
    for (size_t i = 0; i < a->nranks; i++) {
        size_t j;
        for (j = 0; j < b->nranks; j++)
            if (!used[j] && a->ranks[i] == b->ranks[j])
                break;
        if (j == b->nranks)
            return 0;
        used[j] = 1;
    }
    return 1;
}

static enum verdict classify_pair(const char *bn, const char *en)
{
    struct side b = scan_side(bn);
    struct side e = scan_side(en);
    if (b.invalid || e.invalid)
        return V_HARD_INVALID_UTF8;
    if (b.too_long || e.too_long)
        return V_HARD_TOO_LONG;
    if (b.empty || e.empty)
        return V_HARD_EMPTY;
    if (b.malformed || e.malformed)
        return V_REVIEW_MALFORMED;
    if (!multiset_equal(&b, &e))
        return V_REVIEW_ORDINAL;
    return V_OK;
}

struct fixture {
    const char *bn;
    const char *en;
    enum verdict want;
};

static const struct fixture fixtures[] = {
    /* Word against word, numeric against word, both scripts. */
    { "প্রথম অধ্যায়", "the first chapter", V_OK },
    { "দ্বিতীয় তলা", "the 2nd floor", V_OK },
    { "৩য় সারি", "the third row", V_OK },
    { "চতুর্থ দিন", "day 4th", V_OK },
    { "৫ম বই", "the fifth book", V_OK },
    { "ষষ্ঠ পাঠ", "the 6th lesson", V_OK },
    { "৬ষ্ঠ পাঠ", "the sixth lesson", V_OK },
    { "সপ্তম ঘর", "the 7th room", V_OK },
    { "৮ম সারি", "the eighth row", V_OK },
    { "নবম পৃষ্ঠা", "page 9th", V_OK },
    { "দশম বার", "the 10th time", V_OK },
    { "একাদশ অধ্যায়", "the 11th chapter", V_OK },
    { "১১তম অধ্যায়", "the eleventh chapter", V_OK },
    { "দ্বাদশ পাঠ", "the 12th lesson", V_OK },
    { "১৩তম দিন", "the thirteenth day", V_OK },
    { "২১তম বার", "the 21st time", V_OK },
    { "২২তম বার", "the 22nd time", V_OK },
    { "২৩তম বার", "the 23rd time", V_OK },
    { "১০০তম পৃষ্ঠা", "the hundredth page", V_OK },
    { "প্রথমটি নাও", "take the 1st one", V_OK },
    { "১মটি নাও", "take the first one", V_OK },
    /* Order may differ; the multiset may not. */
    { "প্রথম ও তৃতীয়", "third and first", V_OK },
    { "লাল বই", "red book", V_OK },
    { "শেষ অধ্যায়", "the last chapter", V_OK },
    /* Changed, dropped, duplicated ranks flag. */
    { "প্রথম অধ্যায়", "the second chapter", V_REVIEW_ORDINAL },
    { "৩য় সারি", "the 4th row", V_REVIEW_ORDINAL },
    { "প্রথম অধ্যায়", "the chapter", V_REVIEW_ORDINAL },
    { "প্রথম ও প্রথম", "first", V_REVIEW_ORDINAL },
    /* Known-limit witness: a cardinal is not an ordinal. */
    { "৩য় অধ্যায়", "chapter 3", V_REVIEW_ORDINAL },
    /* Wrong suffixes are malformed on either side. */
    { "প্রথম", "1nd", V_REVIEW_MALFORMED },
    { "প্রথম", "2st", V_REVIEW_MALFORMED },
    { "একাদশ", "11st", V_REVIEW_MALFORMED },
    { "১১ম অধ্যায়", "the 11th chapter", V_REVIEW_MALFORMED },
    { "২ম তলা", "the 2nd floor", V_REVIEW_MALFORMED },
    { "৪ম দিন", "the 4th day", V_REVIEW_MALFORMED },
    { "শূন্য", "0th", V_REVIEW_MALFORMED },
    { "প্রথম", "01st", V_REVIEW_MALFORMED },
    { "\xE0\xA7 প্রথম", "first", V_HARD_INVALID_UTF8 },
    { "প্রথম", "first \xFF", V_HARD_INVALID_UTF8 },
    { "", "first", V_HARD_EMPTY },
    { "প্রথম", "   ", V_HARD_EMPTY },
    { NULL, "first", V_HARD_EMPTY },
};

static int failures;

static void expect_ranks(const char *text, size_t want)
{
    struct side sd = scan_side(text);
    if (sd.invalid || sd.nranks != want) {
        printf("FAIL ranks: got %zu (invalid=%d) want %zu\n",
               sd.nranks, sd.invalid, want);
        failures++;
    }
}

int main(void)
{
    size_t counts[V_COUNT];
    memset(counts, 0, sizeof counts);
    size_t n = sizeof fixtures / sizeof fixtures[0];
    for (size_t i = 0; i < n; i++) {
        enum verdict got = classify_pair(fixtures[i].bn,
                                         fixtures[i].en);
        counts[got]++;
        if (got != fixtures[i].want) {
            printf("FAIL fixture %zu: got verdict %d want %d\n",
                   i, (int)got, (int)fixtures[i].want);
            failures++;
        }
    }
    /* Exact rank-count witnesses, not just parity. */
    expect_ranks("first and 3rd", 2);
    expect_ranks("কোনো ক্রম নেই", 0);
    expect_ranks("chapter 3", 0);
    expect_ranks("১মটি", 1);
    /* Bounded scan refuses rather than truncating silently. */
    static char big[MAX_CPS + 2];
    memset(big, 'a', sizeof big - 1);
    if (classify_pair(big, "first") != V_HARD_TOO_LONG) {
        printf("FAIL too-long side not refused\n");
        failures++;
    } else {
        counts[V_HARD_TOO_LONG]++;
    }
    /* Non-vacuity: every verdict class must be exercised. */
    for (size_t v = 0; v < V_COUNT; v++)
        if (counts[v] == 0) {
            printf("FAIL verdict %zu never exercised\n", v);
            failures++;
        }
    if (failures != 0) {
        printf("ordinal-parity-gate-data16: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("ordinal-parity-gate-data16: %zu fixtures ok "
           "(ok=%zu review=%zu malformed=%zu invalid=%zu "
           "empty=%zu too_long=%zu)\n",
           n, counts[V_OK], counts[V_REVIEW_ORDINAL],
           counts[V_REVIEW_MALFORMED], counts[V_HARD_INVALID_UTF8],
           counts[V_HARD_EMPTY], counts[V_HARD_TOO_LONG]);
    return 0;
}
