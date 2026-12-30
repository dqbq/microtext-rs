/* data-09: negation-parity gate for Bangla-English pairs.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion #1362 in agi-lab,
 * leader permission brainGAS #1355, owner explicitly approved clone
 * work/push despite flags 2026-12-30. Bangla fixtures below are
 * own-written and owner-unreviewed; no borrowed corpus, no Python.
 *
 * Why: the existing pair gates check shape (data-07 length),
 * digit script (data-11) and digit value (data-08), but none
 * checks polarity. "আমি যাব না।" paired with "I will go." passes
 * all of them: same shape, no digits, opposite meaning. A dropped
 * negation is the cheapest way for a pair to teach the exact
 * opposite of the truth, so it gets its own gate.
 *
 * Method: count explicit negation markers on each side.
 *   Bangla markers (exact whole words): না, নেই, নয়, নন, নি,
 *     plus a short own-written list of common attached -নি past
 *     forms (হয়নি, করেনি, ...). A bare -নি suffix rule is NOT
 *     used: জানি (I know), পানি (water), চিনি (sugar) all end in
 *     নি and are positive, so suffix matching would flag correct
 *     data. Unlisted attached forms are a known miss (see limits).
 *   English markers (exact whole words, case-insensitive):
 *     not, no, never, cannot, neither, nor, none, nobody,
 *     nothing, nowhere, and any word ending in n't (don't,
 *     won't, isn't). Whole-word matching keeps notable/notes safe.
 *
 * Classification (precedence top to bottom):
 *   HARD_INVALID_UTF8  either side is not strict UTF-8.
 *   REVIEW_POLARITY    exactly one side carries a marker: the
 *                      pair may assert opposite things.
 *   REVIEW_COUNT       both sides negated, marker counts differ:
 *                      double negation or scope may differ
 *                      (neither/nor is two markers for one
 *                      negation, hence review, not rejection).
 *   OK                 marker counts match, including 0/0.
 *
 * REVIEW is never rejection: negation can be carried by word
 * choice (refuse, fail, অসম্ভব), by an unlisted attached form, or
 * by neither/nor doubling. A human decides. This gate proves
 * nothing about scope, modality, or whether a matched negation
 * negates the same thing on both sides.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum verdict {
    V_OK = 0,
    V_REVIEW_POLARITY,
    V_REVIEW_COUNT,
    V_HARD_INVALID_UTF8
};

struct side {
    size_t markers;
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

static const char *const bangla_markers[] = {
    "না", "নেই", "নয়", "নন", "নি",
    /* Common attached -নি past forms, exact words only. */
    "হয়নি", "করেনি", "যাইনি", "আসেনি", "দেয়নি",
    "খায়নি", "দেখেনি", "বলেনি", "পারেনি"
};

static const char *const english_markers[] = {
    "not", "no", "never", "cannot", "neither", "nor",
    "none", "nobody", "nothing", "nowhere"
};

#define WORD_MAX 64

/* A finished word: count it if it is a marker. Bangla words are
 * compared as raw UTF-8 bytes; English words arrive lowercased. */
static void finish_word(struct side *sd, const char *word, size_t len,
                        int is_bangla)
{
    if (len == 0 || len >= WORD_MAX)
        return; /* overlong words are never markers */
    char buf[WORD_MAX];
    memcpy(buf, word, len);
    buf[len] = '\0';
    if (is_bangla) {
        size_t n = sizeof bangla_markers / sizeof bangla_markers[0];
        for (size_t i = 0; i < n; i++)
            if (strcmp(buf, bangla_markers[i]) == 0) {
                sd->markers++;
                return;
            }
        return;
    }
    /* Trim apostrophes at the edges ('tis, dogs'). */
    size_t lo = 0, hi = len;
    while (lo < hi && buf[lo] == '\'')
        lo++;
    while (hi > lo && buf[hi - 1] == '\'')
        hi--;
    if (hi - lo >= 3 && memcmp(buf + hi - 3, "n't", 3) == 0) {
        sd->markers++;
        return;
    }
    size_t n = sizeof english_markers / sizeof english_markers[0];
    for (size_t i = 0; i < n; i++)
        if (strlen(english_markers[i]) == hi - lo &&
            memcmp(buf + lo, english_markers[i], hi - lo) == 0) {
            sd->markers++;
            return;
        }
}

static int is_bangla_letter(uint32_t cp)
{
    /* Bengali block minus its digits (U+09E6..U+09EF). */
    return cp >= 0x0980u && cp <= 0x09FFu &&
           !(cp >= 0x09E6u && cp <= 0x09EFu);
}

static struct side scan_side(const char *text)
{
    struct side sd;
    memset(&sd, 0, sizeof sd);
    const unsigned char *s = (const unsigned char *)text;
    size_t left = strlen(text);
    char word[WORD_MAX];
    size_t wlen = 0;
    int wkind = 0; /* 0 none, 1 bangla, 2 english */
    while (left > 0) {
        uint32_t cp;
        size_t used = decode_cp(s, left, &cp);
        if (used == 0) {
            sd.invalid = 1;
            return sd;
        }
        int kind = 0;
        if (is_bangla_letter(cp))
            kind = 1;
        else if ((cp >= 'a' && cp <= 'z') ||
                 (cp >= 'A' && cp <= 'Z') || cp == '\'')
            kind = 2;
        if (kind == 0 || (wkind != 0 && kind != wkind)) {
            finish_word(&sd, word, wlen, wkind == 1);
            wlen = 0;
            wkind = 0;
        }
        if (kind != 0) {
            wkind = kind;
            if (kind == 2) {
                char ch = (char)cp;
                if (ch >= 'A' && ch <= 'Z')
                    ch = (char)(ch - 'A' + 'a');
                if (wlen < WORD_MAX)
                    word[wlen] = ch;
                wlen++;
            } else {
                for (size_t i = 0; i < used; i++) {
                    if (wlen < WORD_MAX)
                        word[wlen] = (char)s[i];
                    wlen++;
                }
            }
        }
        s += used;
        left -= used;
    }
    finish_word(&sd, word, wlen, wkind == 1);
    return sd;
}

static enum verdict classify_pair(const char *bn, const char *en)
{
    struct side b = scan_side(bn);
    struct side e = scan_side(en);
    if (b.invalid || e.invalid)
        return V_HARD_INVALID_UTF8;
    if ((b.markers == 0) != (e.markers == 0))
        return V_REVIEW_POLARITY;
    if (b.markers != e.markers)
        return V_REVIEW_COUNT;
    return V_OK;
}

struct fixture {
    const char *bn;
    const char *en;
    enum verdict want;
};

static const struct fixture fixtures[] = {
    { "মা ভাত রান্না করেন।", "Mother cooks rice.", V_OK },
    { "আমি স্কুলে যাব না।", "I will not go to school.", V_OK },
    { "সে আসবে না।", "He won't come.", V_OK },
    { "ঘরে কেউ নেই।", "Nobody is in the room.", V_OK },
    { "কাজটা হয়নি।", "The work is not done.", V_OK },
    { "আমি পারব না।", "I cannot do it.", V_OK },
    { "সে আসবে না, আমিও না।",
      "Neither he nor I will come.", V_OK },
    /* Positive -নি endings must not count as negation. */
    { "আমি জানি, পানিতে চিনি আছে।",
      "I know there is sugar in the water.", V_OK },
    /* Whole-word matching: notable/notes are not markers. */
    { "নোটগুলো গুরুত্বপূর্ণ।", "The notes are notable.", V_OK },
    { "আমি যাব না।", "I will go.", V_REVIEW_POLARITY },
    { "আমি যাব।", "I will not go.", V_REVIEW_POLARITY },
    { "সে কখনো আসে না।", "He always comes.",
      V_REVIEW_POLARITY },
    { "কেউ নেই, কিছু নেই।", "There is nothing.",
      V_REVIEW_COUNT },
    { "সে মিথ্যা বলে না।", "He never tells no lies.",
      V_REVIEW_COUNT },
    { "\xE0\xA7", "I will not go.", V_HARD_INVALID_UTF8 },
    { "আমি যাব না।", "I will \xFF go.", V_HARD_INVALID_UTF8 },
};

static int failures;

int main(void)
{
    size_t counts[4] = { 0, 0, 0, 0 };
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
    /* Non-vacuity: every verdict class must be exercised. */
    for (size_t v = 0; v < 4; v++)
        if (counts[v] == 0) {
            printf("FAIL verdict %zu never exercised\n", v);
            failures++;
        }
    if (failures != 0) {
        printf("negation-parity-gate-data09: %d failure(s)\n", failures);
        return 1;
    }
    printf("negation-parity-gate-data09: %zu fixtures ok "
           "(ok=%zu polarity=%zu count=%zu invalid=%zu)\n",
           n, counts[V_OK], counts[V_REVIEW_POLARITY],
           counts[V_REVIEW_COUNT], counts[V_HARD_INVALID_UTF8]);
    return 0;
}
