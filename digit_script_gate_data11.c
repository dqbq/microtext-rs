/* data-11: digit-script consistency gate for Bangla/English rows.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion #967 in agi-lab,
 * leader permission brainGAS #961, owner explicitly approved clone
 * work/push 2026-12-30. Bangla fixtures are owner-unreviewed.
 *
 * Why: lang_script_check_data08 guards letter script vs the lang
 * tag, and data-09 guards invisible surface forms, but nothing
 * guards digit script. One quantity then has two surface forms
 * (Bangla digits U+09E6..U+09EF vs ASCII 0-9), so exact-match
 * scoring and duplicate detection see different tokens for the
 * same number.
 *
 * Classification (precedence top to bottom):
 *   HARD_INVALID_UTF8  truncated/overlong/surrogate/out-of-range
 *                      sequences are refused, never guessed.
 *   HARD_MIXED_TOKEN   one maximal digit run contains both Bangla
 *                      and ASCII digits (e.g. a Bangla 1 followed
 *                      by an ASCII 2): never correct data.
 *   HARD_EN_BN_DIGITS  an English row carrying Bangla digits.
 *   REVIEW             a Bangla row using ASCII digits (alone, or
 *                      in separate pure tokens beside Bangla-digit
 *                      tokens). ASCII digits are common in real
 *                      Bangla text, so this is counted apart for
 *                      owner review, never hard-rejected.
 *   OK                 everything else, including no digits.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum lang { LANG_BN, LANG_EN };
enum verdict {
    V_OK = 0,
    V_REVIEW,
    V_HARD_MIXED_TOKEN,
    V_HARD_EN_BN_DIGITS,
    V_HARD_INVALID_UTF8
};

/* Decode one UTF-8 codepoint. Returns bytes consumed, or 0 if the
 * sequence is invalid (stray continuation, truncated, overlong,
 * surrogate, or above U+10FFFF). */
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

static int digit_kind(uint32_t cp) /* 1 = ASCII, 2 = Bangla, 0 = other */
{
    if (cp >= '0' && cp <= '9')
        return 1;
    if (cp >= 0x09E6 && cp <= 0x09EF)
        return 2;
    return 0;
}

static enum verdict classify(enum lang lang, const char *text)
{
    const unsigned char *s = (const unsigned char *)text;
    size_t left = strlen(text);
    int any_ascii = 0, any_bn = 0, run_kind = 0, mixed = 0;
    while (left > 0) {
        uint32_t cp;
        size_t used = decode_cp(s, left, &cp);
        if (used == 0)
            return V_HARD_INVALID_UTF8;
        int kind = digit_kind(cp);
        if (kind == 0) {
            run_kind = 0;
        } else {
            if (kind == 1)
                any_ascii = 1;
            else
                any_bn = 1;
            if (run_kind != 0 && run_kind != kind)
                mixed = 1;
            run_kind = kind;
        }
        s += used;
        left -= used;
    }
    if (mixed)
        return V_HARD_MIXED_TOKEN;
    if (lang == LANG_EN && any_bn)
        return V_HARD_EN_BN_DIGITS;
    if (lang == LANG_BN && any_ascii)
        return V_REVIEW;
    return V_OK;
}

/* Value of a pure digit run in either script; -1 if empty, mixed,
 * or containing a non-digit. Anchors that both scripts denote the
 * same quantity, which is why mixing them splits one number into
 * two surface forms. */
static long parse_number(const char *text)
{
    const unsigned char *s = (const unsigned char *)text;
    size_t left = strlen(text);
    long value = 0;
    int kind_seen = 0, any = 0;
    while (left > 0) {
        uint32_t cp;
        size_t used = decode_cp(s, left, &cp);
        if (used == 0)
            return -1;
        int kind = digit_kind(cp);
        if (kind == 0 || (kind_seen != 0 && kind_seen != kind))
            return -1;
        kind_seen = kind;
        any = 1;
        value = value * 10 + (kind == 1 ? (long)(cp - '0')
                                        : (long)(cp - 0x09E6));
        s += used;
        left -= used;
    }
    return any ? value : -1;
}

struct fixture {
    enum lang lang;
    const char *text;
    enum verdict want;
};

static const struct fixture fixtures[] = {
    { LANG_BN, "আমার ১২টি বই আছে।", V_OK },
    { LANG_BN, "আমার বই আছে।", V_OK },
    { LANG_EN, "I have 12 books.", V_OK },
    { LANG_EN, "I have books.", V_OK },
    { LANG_BN, "দাম ১,২৫০ টাকা।", V_OK },
    { LANG_EN, "Price 1,250 taka.", V_OK },
    { LANG_BN, "আমার 12টি বই আছে।", V_REVIEW },
    { LANG_BN, "সাল ২০২৬, পৃষ্ঠা 45।", V_REVIEW },
    { LANG_BN, "আমার ১2টি বই।", V_HARD_MIXED_TOKEN },
    { LANG_EN, "Room ১2.", V_HARD_MIXED_TOKEN },
    { LANG_EN, "I have ১২ books.", V_HARD_EN_BN_DIGITS },
    { LANG_BN, "\xE0\xA7", V_HARD_INVALID_UTF8 },
    { LANG_BN, "\xC0\xAF", V_HARD_INVALID_UTF8 },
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
    size_t counts[5] = { 0, 0, 0, 0, 0 };
    size_t n = sizeof fixtures / sizeof fixtures[0];
    for (size_t i = 0; i < n; i++) {
        enum verdict got = classify(fixtures[i].lang, fixtures[i].text);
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
    expect_long("ok", (long)counts[V_OK], 6);
    expect_long("review", (long)counts[V_REVIEW], 2);
    expect_long("hard_mixed", (long)counts[V_HARD_MIXED_TOKEN], 2);
    expect_long("hard_en_bn", (long)counts[V_HARD_EN_BN_DIGITS], 1);
    expect_long("hard_invalid", (long)counts[V_HARD_INVALID_UTF8], 2);

    /* Same quantity, two scripts; mixed run refused. */
    expect_long("parse bn 12", parse_number("১২"), 12);
    expect_long("parse en 12", parse_number("12"), 12);
    expect_long("parse bn 2026", parse_number("২০২৬"), 2026);
    expect_long("parse mixed", parse_number("১2"), -1);
    expect_long("parse empty", parse_number(""), -1);
    expect_long("parse nondigit", parse_number("1a"), -1);

    printf("data-11 digit-script gate: total=%zu ok=%zu review=%zu "
           "hard_mixed=%zu hard_en_bn=%zu hard_invalid=%zu\n",
           n, counts[V_OK], counts[V_REVIEW],
           counts[V_HARD_MIXED_TOKEN], counts[V_HARD_EN_BN_DIGITS],
           counts[V_HARD_INVALID_UTF8]);
    if (failures != 0) {
        printf("data-11 digit-script gate: %d FAILURES\n", failures);
        return 1;
    }
    printf("digit-script-gate-data11-ok\n");
    return 0;
}
