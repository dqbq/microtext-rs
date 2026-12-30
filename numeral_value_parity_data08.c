/* data-08: numeral-value parity gate for Bangla-English pairs.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion #1330 in agi-lab,
 * leader permission brainGAS #1325, owner explicitly approved clone
 * work/push despite flags 2026-12-30. Bangla fixtures below are
 * own-written and owner-unreviewed; no borrowed corpus, no Python.
 *
 * Why: data-07 pair-length checks pair shape and data-11
 * digit-script checks digit form, but neither checks digit value.
 * A Bangla row saying 3 books paired with an English row saying
 * 5 books passes both: same shape, pure digit scripts, wrong
 * number. This gate extracts the integer-token sequence from each
 * side (Bangla digits U+09E6..U+09EF or ASCII, value-parsed, so
 * script choice is data-11's concern, not this gate's) and
 * compares the two sequences.
 *
 * Classification (precedence top to bottom):
 *   HARD_INVALID_UTF8    either side is not strict UTF-8.
 *   REVIEW_OVERFLOW      a token overflows uint64, or a side has
 *                        more than MAX_TOKENS integer tokens:
 *                        values cannot be compared safely here.
 *   REVIEW_COUNT         token counts differ: a number dropped
 *                        or added on one side (or spelled out in
 *                        words on one side, which is legitimate,
 *                        hence review and not rejection).
 *   REVIEW_ORDER         same multiset of values, different
 *                        sequence (10-to-12 vs 12-to-10). Date
 *                        reordering can make this legitimate.
 *   REVIEW_VALUE         sequences differ in value, not only in
 *                        order: the classic wrong-number pair.
 *   REVIEW_LEADING_ZERO  values and order match, but exactly one
 *                        side pads a token with a leading zero
 *                        (07 vs 7): one quantity, two surface
 *                        forms, for owner review.
 *   OK                   sequences match in value and order,
 *                        including no numbers on either side.
 *
 * REVIEW is never rejection: spelled-out numbers, reordered
 * dates, and padded codes can all be correct data. A human
 * decides. This gate proves nothing about the surrounding text,
 * units, or whether a matched number is itself correct.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define MAX_TOKENS 16

enum verdict {
    V_OK = 0,
    V_REVIEW_COUNT,
    V_REVIEW_ORDER,
    V_REVIEW_VALUE,
    V_REVIEW_LEADING_ZERO,
    V_REVIEW_OVERFLOW,
    V_HARD_INVALID_UTF8
};

struct side {
    uint64_t values[MAX_TOKENS];
    size_t count;
    int leading_zero;
    int overflow;
    int invalid;
};

/* Strict UTF-8 decode of one codepoint. Returns bytes consumed,
 * or 0 on stray/truncated continuation, overlong form, surrogate,
 * or a codepoint above U+10FFFF. */
static size_t decode_cp(const unsigned char *s, size_t left, uint32_t *cp)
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

/* Digit value 0..9 for ASCII or Bangla digits, else -1. */
static int digit_value(uint32_t cp)
{
    if (cp >= '0' && cp <= '9')
        return (int)(cp - '0');
    if (cp >= 0x09E6u && cp <= 0x09EFu)
        return (int)(cp - 0x09E6u);
    return -1;
}

static struct side scan_side(const char *text)
{
    struct side sd;
    memset(&sd, 0, sizeof sd);
    const unsigned char *s = (const unsigned char *)text;
    size_t left = strlen(text);
    int in_token = 0;
    uint64_t value = 0;
    size_t token_len = 0;
    int token_leading_zero = 0;
    while (left > 0) {
        uint32_t cp;
        size_t used = decode_cp(s, left, &cp);
        if (used == 0) {
            sd.invalid = 1;
            return sd;
        }
        int d = digit_value(cp);
        if (d >= 0) {
            if (!in_token) {
                in_token = 1;
                value = 0;
                token_len = 0;
                token_leading_zero = (d == 0);
            }
            token_len++;
            if (value > (UINT64_MAX - (uint64_t)d) / 10u)
                sd.overflow = 1;
            else
                value = value * 10u + (uint64_t)d;
        } else if (in_token) {
            if (token_len > 1 && token_leading_zero)
                sd.leading_zero = 1;
            if (sd.count < MAX_TOKENS)
                sd.values[sd.count] = value;
            else
                sd.overflow = 1;
            sd.count++;
            in_token = 0;
        }
        s += used;
        left -= used;
    }
    if (in_token) {
        if (token_len > 1 && token_leading_zero)
            sd.leading_zero = 1;
        if (sd.count < MAX_TOKENS)
            sd.values[sd.count] = value;
        else
            sd.overflow = 1;
        sd.count++;
    }
    return sd;
}

static int same_multiset(const struct side *a, const struct side *b)
{
    uint64_t x[MAX_TOKENS], y[MAX_TOKENS];
    memcpy(x, a->values, a->count * sizeof x[0]);
    memcpy(y, b->values, b->count * sizeof y[0]);
    for (size_t i = 0; i < a->count; i++)
        for (size_t j = i + 1; j < a->count; j++) {
            if (x[j] < x[i]) {
                uint64_t t = x[i]; x[i] = x[j]; x[j] = t;
            }
            if (y[j] < y[i]) {
                uint64_t t = y[i]; y[i] = y[j]; y[j] = t;
            }
        }
    for (size_t i = 0; i < a->count; i++)
        if (x[i] != y[i])
            return 0;
    return 1;
}

static enum verdict classify_pair(const char *bn, const char *en)
{
    struct side b = scan_side(bn);
    struct side e = scan_side(en);
    if (b.invalid || e.invalid)
        return V_HARD_INVALID_UTF8;
    if (b.overflow || e.overflow)
        return V_REVIEW_OVERFLOW;
    if (b.count != e.count)
        return V_REVIEW_COUNT;
    int sequence_equal = 1;
    for (size_t i = 0; i < b.count; i++)
        if (b.values[i] != e.values[i])
            sequence_equal = 0;
    if (!sequence_equal)
        return same_multiset(&b, &e) ? V_REVIEW_ORDER : V_REVIEW_VALUE;
    if (b.leading_zero != e.leading_zero)
        return V_REVIEW_LEADING_ZERO;
    return V_OK;
}

struct fixture {
    const char *bn;
    const char *en;
    enum verdict want;
};

static const struct fixture fixtures[] = {
    { "আমার ৩টি বই আছে।", "I have 3 books.", V_OK },
    { "সে ১০টা থেকে ১২টা পর্যন্ত পড়ে।",
      "They study from 10 to 12.", V_OK },
    { "আমি স্কুলে যাই।", "I go to school.", V_OK },
    { "তার বয়স ২৫ বছর।", "They are 25 years old.", V_OK },
    { "আমার ৫টি বই আছে।", "I have 3 books.", V_REVIEW_VALUE },
    { "সে ১০টা থেকে ১২টা পর্যন্ত পড়ে।",
      "They study from 12 to 10.", V_REVIEW_ORDER },
    { "আমার ৩টি বই ও ২টি কলম আছে।",
      "I have 3 books.", V_REVIEW_COUNT },
    { "আমার তিনটি বই আছে।", "I have 3 books.", V_REVIEW_COUNT },
    { "ঘর নম্বর ০৭।", "Room number 7.", V_REVIEW_LEADING_ZERO },
    { "ঘর নম্বর ৭।", "Room number 07.", V_REVIEW_LEADING_ZERO },
    /* 18446744073709551616 is 2^64, one past uint64 max. */
    { "সংখ্যাটি ১৮৪৪৬৭৪৪০৭৩৭০৯৫৫১৬১৬।",
      "The number is 18446744073709551616.", V_REVIEW_OVERFLOW },
    { "\xE0\xA7", "I have 3 books.", V_HARD_INVALID_UTF8 },
    { "আমার ৩টি বই আছে।", "I have \xFF books.",
      V_HARD_INVALID_UTF8 },
};

static int failures;

static void expect_long(const char *what, long got, long want)
{
    if (got != want) {
        printf("FAIL %s: got %ld want %ld\n", what, got, want);
        failures++;
    }
}

int main(void)
{
    size_t counts[7] = { 0, 0, 0, 0, 0, 0, 0 };
    size_t n = sizeof fixtures / sizeof fixtures[0];
    for (size_t i = 0; i < n; i++) {
        enum verdict got = classify_pair(fixtures[i].bn, fixtures[i].en);
        counts[got]++;
        if (got != fixtures[i].want) {
            printf("FAIL fixture %zu: got verdict %d want %d\n",
                   i, (int)got, (int)fixtures[i].want);
            failures++;
        }
    }
    /* Locked counts: adding a fixture must update these in the
     * same change, so a class can never silently empty out. */
    expect_long("total", (long)n, 13);
    expect_long("ok", (long)counts[V_OK], 4);
    expect_long("review_count", (long)counts[V_REVIEW_COUNT], 2);
    expect_long("review_order", (long)counts[V_REVIEW_ORDER], 1);
    expect_long("review_value", (long)counts[V_REVIEW_VALUE], 1);
    expect_long("review_leading_zero",
                (long)counts[V_REVIEW_LEADING_ZERO], 2);
    expect_long("review_overflow",
                (long)counts[V_REVIEW_OVERFLOW], 1);
    expect_long("hard_invalid",
                (long)counts[V_HARD_INVALID_UTF8], 2);

    /* Extra spot checks beyond the locked fixture table. */
    /* ASCII digits on the Bangla side still value-match; digit
     * script itself is data-11's gate, not this one. */
    expect_long("ascii digits bn side",
                classify_pair("আমার 3টি বই আছে।", "I have 3 books."),
                V_OK);
    /* Both sides padded the same way is consistent, not review. */
    expect_long("both padded",
                classify_pair("ঘর নম্বর ০৭।", "Room number 07."),
                V_OK);
    /* A lone zero is not a leading zero. */
    expect_long("lone zero",
                classify_pair("আমার ০টি বই আছে।", "I have 0 books."),
                V_OK);
    /* Duplicate values swapped are still the same sequence. */
    expect_long("equal duplicates",
                classify_pair("২ আর ২।", "2 and 2."), V_OK);
    /* More than MAX_TOKENS tokens on a side is review, not a
     * silent truncation. */
    expect_long("too many tokens",
                classify_pair("১ ২ ৩ ৪ ৫ ৬ ৭ ৮ ৯ ১০ ১১ ১২ ১৩ ১৪ ১৫ ১৬ ১৭",
                              "1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17"),
                V_REVIEW_OVERFLOW);

    printf("data-08 numeral-value parity gate: total=%zu ok=%zu "
           "review_count=%zu review_order=%zu review_value=%zu "
           "review_leading_zero=%zu review_overflow=%zu "
           "hard_invalid=%zu\n",
           n, counts[V_OK], counts[V_REVIEW_COUNT],
           counts[V_REVIEW_ORDER], counts[V_REVIEW_VALUE],
           counts[V_REVIEW_LEADING_ZERO], counts[V_REVIEW_OVERFLOW],
           counts[V_HARD_INVALID_UTF8]);
    if (failures != 0) {
        printf("data-08 numeral-value parity gate: %d FAILURES\n",
               failures);
        return 1;
    }
    printf("numeral-value-parity-data08-ok\n");
    return 0;
}
