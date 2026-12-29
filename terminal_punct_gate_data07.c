/* data-07: sentence-terminal punctuation gate for Bangla/English rows.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion #998 in agi-lab,
 * leader permission brainGAS #992, owner explicitly approved clone
 * work/push 2026-12-30. Bangla fixtures are owner-unreviewed.
 *
 * Why: data-11 guards digit script, data-08 letter script, data-09
 * invisible surface forms, data-06 canonical bytes. Nothing guards
 * how a sentence ends. The same Bangla sentence closed with the
 * danda (U+0964) in one row and an ASCII period in another is two
 * surface forms for one sentence, so exact-match scoring and
 * duplicate detection split it -- the digit-script problem at the
 * sentence boundary.
 *
 * Classification (precedence top to bottom):
 *   HARD_INVALID_UTF8    truncated/overlong/surrogate/out-of-range
 *                        sequences are refused, never guessed.
 *   HARD_MIXED_TERMINAL  a danda directly beside ASCII terminal
 *                        punctuation (. ! ?), either order.
 *   HARD_EN_DANDA        an English row carrying a danda anywhere.
 *   HARD_DOUBLE_DANDA    two dandas directly adjacent.
 *   REVIEW_BN_PERIOD     a Bangla row whose terminal punctuation
 *                        is an ASCII period. Common in real Bangla
 *                        text, so counted apart for owner review,
 *                        never hard-rejected (same call as data-11
 *                        on ASCII digits in Bangla rows).
 *   REVIEW_NO_TERMINAL   no terminal punctuation at the end (a
 *                        fragment or heading may be legitimate).
 *   OK                   everything else. ! and ? are shared by
 *                        both languages; internal decimal points
 *                        and multi-sentence internal dandas are OK.
 *
 * The terminal mark is read past trailing spaces/tabs and closing
 * quotes/brackets, so a quoted sentence still shows its ending.
 * This gate says nothing about whether the Bangla or English text
 * itself is correct, and nothing about abbreviation periods
 * mid-row; those stay with owner review.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define DANDA 0x0964u

enum lang { LANG_BN, LANG_EN };
enum verdict {
    V_OK = 0,
    V_REVIEW_BN_PERIOD,
    V_REVIEW_NO_TERMINAL,
    V_HARD_MIXED_TERMINAL,
    V_HARD_EN_DANDA,
    V_HARD_DOUBLE_DANDA,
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

static int is_ascii_terminal(uint32_t cp)
{
    return cp == '.' || cp == '!' || cp == '?';
}

static int is_closer(uint32_t cp)
{
    return cp == '"' || cp == '\'' || cp == ')' || cp == ']' ||
           cp == '}' || cp == 0x2019u || cp == 0x201Du;
}

static enum verdict classify(enum lang lang, const char *text)
{
    const unsigned char *s = (const unsigned char *)text;
    size_t left = strlen(text);
    uint32_t prev = 0, last_meaningful = 0;
    int have_prev = 0, any_danda = 0, mixed = 0, double_danda = 0;
    while (left > 0) {
        uint32_t cp;
        size_t used = decode_cp(s, left, &cp);
        if (used == 0)
            return V_HARD_INVALID_UTF8;
        if (cp == DANDA)
            any_danda = 1;
        if (have_prev) {
            if ((prev == DANDA && is_ascii_terminal(cp)) ||
                (is_ascii_terminal(prev) && cp == DANDA))
                mixed = 1;
            if (prev == DANDA && cp == DANDA)
                double_danda = 1;
        }
        if (cp != ' ' && cp != '\t' && !is_closer(cp))
            last_meaningful = cp;
        prev = cp;
        have_prev = 1;
        s += used;
        left -= used;
    }
    if (mixed)
        return V_HARD_MIXED_TERMINAL;
    if (lang == LANG_EN && any_danda)
        return V_HARD_EN_DANDA;
    if (double_danda)
        return V_HARD_DOUBLE_DANDA;
    if (last_meaningful != DANDA && !is_ascii_terminal(last_meaningful))
        return V_REVIEW_NO_TERMINAL;
    if (lang == LANG_BN && last_meaningful == '.')
        return V_REVIEW_BN_PERIOD;
    return V_OK;
}

struct fixture {
    enum lang lang;
    const char *text;
    enum verdict want;
};

static const struct fixture fixtures[] = {
    { LANG_BN, "আমার বই আছে।", V_OK },
    { LANG_BN, "তুমি কেমন আছো?", V_OK },
    { LANG_BN, "বাহ! খুব ভালো।", V_OK },
    { LANG_BN, "আমি যাই। তুমি এসো।", V_OK },
    { LANG_EN, "I have a book.", V_OK },
    { LANG_EN, "Price is 1.5 taka.", V_OK },
    { LANG_EN, "Really?!", V_OK },
    { LANG_EN, "\"Stop.\"", V_OK },
    { LANG_BN, "আমার বই আছে.", V_REVIEW_BN_PERIOD },
    { LANG_BN, "আমার বই আছে", V_REVIEW_NO_TERMINAL },
    { LANG_EN, "I have a book", V_REVIEW_NO_TERMINAL },
    { LANG_EN, "", V_REVIEW_NO_TERMINAL },
    { LANG_EN, "I have a book।", V_HARD_EN_DANDA },
    { LANG_BN, "আমার বই আছে।.", V_HARD_MIXED_TERMINAL },
    { LANG_EN, "Stop.।", V_HARD_MIXED_TERMINAL },
    { LANG_BN, "আমার বই আছে।।", V_HARD_DOUBLE_DANDA },
    { LANG_BN, "\xE0\xA7", V_HARD_INVALID_UTF8 },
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
    expect_long("total", (long)n, 17);
    expect_long("ok", (long)counts[V_OK], 8);
    expect_long("review_bn_period", (long)counts[V_REVIEW_BN_PERIOD], 1);
    expect_long("review_no_terminal",
                (long)counts[V_REVIEW_NO_TERMINAL], 3);
    expect_long("hard_mixed", (long)counts[V_HARD_MIXED_TERMINAL], 2);
    expect_long("hard_en_danda", (long)counts[V_HARD_EN_DANDA], 1);
    expect_long("hard_double", (long)counts[V_HARD_DOUBLE_DANDA], 1);
    expect_long("hard_invalid", (long)counts[V_HARD_INVALID_UTF8], 1);

    /* Terminal read past closers, ellipsis, trailing space. */
    expect_long("bn bracket closer",
                classify(LANG_BN, "(আমার বই।)"), V_OK);
    expect_long("en ellipsis", classify(LANG_EN, "Wait..."), V_OK);
    expect_long("bn trailing space",
                classify(LANG_BN, "আমার বই। "), V_OK);
    expect_long("bn quoted period stays review",
                classify(LANG_BN, "\"আমার বই.\""), V_REVIEW_BN_PERIOD);

    printf("data-07 terminal-punct gate: total=%zu ok=%zu "
           "review_bn_period=%zu review_no_terminal=%zu "
           "hard_mixed=%zu hard_en_danda=%zu hard_double=%zu "
           "hard_invalid=%zu\n",
           n, counts[V_OK], counts[V_REVIEW_BN_PERIOD],
           counts[V_REVIEW_NO_TERMINAL], counts[V_HARD_MIXED_TERMINAL],
           counts[V_HARD_EN_DANDA], counts[V_HARD_DOUBLE_DANDA],
           counts[V_HARD_INVALID_UTF8]);
    if (failures != 0) {
        printf("data-07 terminal-punct gate: %d FAILURES\n", failures);
        return 1;
    }
    printf("terminal-punct-gate-data07-ok\n");
    return 0;
}
