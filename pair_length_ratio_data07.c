/* data-07: Bangla-English pair length-ratio gate for curriculum rows.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion #1297 in agi-lab,
 * leader permission brainGAS #1295, owner explicitly approved clone
 * work/push despite flags 2026-12-30. Bangla fixtures below are
 * own-written and owner-unreviewed; no borrowed corpus, no Python.
 *
 * Why: data-05 validates a single labelled curriculum entry and
 * explicitly does not check translation equivalence between paired
 * rows. A Bangla sentence paired with the wrong English sentence,
 * or with a truncated half of one, passes every single-row gate:
 * each side is well-formed alone. This gate checks the pair as a
 * unit for gross misalignment only, using two cheap signals:
 * non-space codepoint ratio and word-count ratio.
 *
 * Classification (precedence top to bottom):
 *   HARD_INVALID_UTF8   either side is not strict UTF-8.
 *   HARD_EMPTY          either side has no non-space codepoint.
 *   HARD_SCRIPT         Bangla side has no Bengali-block codepoint
 *                       (U+0980..U+09FF), or English side carries a
 *                       Bengali codepoint or has no Latin letter.
 *   REVIEW_CP_RATIO     bn/en non-space codepoints outside
 *                       [0.4, 2.5] -- likely truncated or wrong pair.
 *   REVIEW_WORD_RATIO   bn/en word counts outside [0.5, 2.0] while
 *                       codepoints look aligned.
 *   OK                  everything else.
 *
 * Ratios are compared by integer cross-multiplication, never
 * floating point, so verdicts are identical on every machine.
 * REVIEW is not rejection: a legitimate pair can be lopsided
 * (a one-word Bangla answer to a long English question), so a
 * human decides. This gate proves nothing about grammatical
 * correctness or true translation equivalence; it only catches
 * pairs whose shapes cannot plausibly correspond.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum verdict {
    V_OK = 0,
    V_REVIEW_CP_RATIO,
    V_REVIEW_WORD_RATIO,
    V_HARD_INVALID_UTF8,
    V_HARD_EMPTY,
    V_HARD_SCRIPT
};

struct side_stats {
    long non_space_cp;
    long words;
    int has_bengali;
    int has_latin;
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

static struct side_stats scan_side(const char *text)
{
    struct side_stats st;
    memset(&st, 0, sizeof st);
    const unsigned char *s = (const unsigned char *)text;
    size_t left = strlen(text);
    int in_word = 0;
    while (left > 0) {
        uint32_t cp;
        size_t used = decode_cp(s, left, &cp);
        if (used == 0) {
            st.invalid = 1;
            return st;
        }
        if (cp == ' ' || cp == '\t') {
            in_word = 0;
        } else {
            st.non_space_cp++;
            if (!in_word) {
                st.words++;
                in_word = 1;
            }
            if (cp >= 0x0980u && cp <= 0x09FFu)
                st.has_bengali = 1;
            if ((cp >= 'A' && cp <= 'Z') || (cp >= 'a' && cp <= 'z'))
                st.has_latin = 1;
        }
        s += used;
        left -= used;
    }
    return st;
}

static enum verdict classify_pair(const char *bn, const char *en)
{
    struct side_stats b = scan_side(bn);
    struct side_stats e = scan_side(en);
    if (b.invalid || e.invalid)
        return V_HARD_INVALID_UTF8;
    if (b.non_space_cp == 0 || e.non_space_cp == 0)
        return V_HARD_EMPTY;
    if (!b.has_bengali || e.has_bengali || !e.has_latin)
        return V_HARD_SCRIPT;
    /* bn/en outside [0.4, 2.5]: bn*5 < en*2 or bn*2 > en*5. */
    if (b.non_space_cp * 5 < e.non_space_cp * 2 ||
        b.non_space_cp * 2 > e.non_space_cp * 5)
        return V_REVIEW_CP_RATIO;
    /* bn/en words outside [0.5, 2.0]. */
    if (b.words * 2 < e.words || b.words > e.words * 2)
        return V_REVIEW_WORD_RATIO;
    return V_OK;
}

struct fixture {
    const char *bn;
    const char *en;
    enum verdict want;
};

static const struct fixture fixtures[] = {
    { "আমার বই টেবিলে আছে।", "My book is on the table.", V_OK },
    { "আমি স্কুলে যাই।", "I go to school.", V_OK },
    { "তুমি কেমন আছো?", "How are you?", V_OK },
    { "সে প্রতিদিন সকালে হাঁটে।", "She walks every morning.", V_OK },
    { "আমরা একসাথে পড়ি।", "We study together.", V_OK },
    { "আমি যাই।",
      "I go to the big school near the river every morning "
      "with my friends.",
      V_REVIEW_CP_RATIO },
    { "আমি প্রতিদিন সকালে নদীর পাশের বড় স্কুলে বন্ধুদের সাথে "
      "পড়তে যাই।",
      "I go.", V_REVIEW_CP_RATIO },
    { "আমি যাই তুমি এসো সে হাসে।",
      "Antidisestablishmentarianism.", V_REVIEW_WORD_RATIO },
    { "", "Hello.", V_HARD_EMPTY },
    { "   ", "Hello.", V_HARD_EMPTY },
    { "Ami school e jai.", "I go to school.", V_HARD_SCRIPT },
    { "আমার বই আছে।", "আমার বই আছে।", V_HARD_SCRIPT },
    { "\xE0\xA7", "Hello.", V_HARD_INVALID_UTF8 },
    { "আমার বই আছে।", "Hel\xFFlo.", V_HARD_INVALID_UTF8 },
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
    size_t counts[6] = { 0, 0, 0, 0, 0, 0 };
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
    expect_long("total", (long)n, 14);
    expect_long("ok", (long)counts[V_OK], 5);
    expect_long("review_cp_ratio",
                (long)counts[V_REVIEW_CP_RATIO], 2);
    expect_long("review_word_ratio",
                (long)counts[V_REVIEW_WORD_RATIO], 1);
    expect_long("hard_invalid",
                (long)counts[V_HARD_INVALID_UTF8], 2);
    expect_long("hard_empty", (long)counts[V_HARD_EMPTY], 2);
    expect_long("hard_script", (long)counts[V_HARD_SCRIPT], 2);

    /* Extra spot checks beyond the locked fixture table. */
    expect_long("aligned short pair",
                classify_pair("আমি বই পড়ি।", "I read a book."),
                V_OK);
    expect_long("empty en side",
                classify_pair("আমার বই আছে।", ""), V_HARD_EMPTY);
    expect_long("digits-only en side has no Latin",
                classify_pair("আমার বই আছে।", "12345."),
                V_HARD_SCRIPT);

    printf("data-07 pair-length-ratio gate: total=%zu ok=%zu "
           "review_cp_ratio=%zu review_word_ratio=%zu "
           "hard_invalid=%zu hard_empty=%zu hard_script=%zu\n",
           n, counts[V_OK], counts[V_REVIEW_CP_RATIO],
           counts[V_REVIEW_WORD_RATIO], counts[V_HARD_INVALID_UTF8],
           counts[V_HARD_EMPTY], counts[V_HARD_SCRIPT]);
    if (failures != 0) {
        printf("data-07 pair-length-ratio gate: %d FAILURES\n",
               failures);
        return 1;
    }
    printf("pair-length-ratio-data07-ok\n");
    return 0;
}
