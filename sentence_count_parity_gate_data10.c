/* data-10: sentence-count parity gate for Bangla-English pairs.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion #1402 in agi-lab
 * (reply to data-09 negation-parity), leader permission brainGAS
 * #1388, owner explicitly approved whole team / everyone pushes /
 * clone work despite flags 2026-12-30. Bangla fixtures below are
 * own-written and owner-unreviewed; no borrowed corpus, no Python.
 *
 * Why: the existing pair gates check length ratio (data-07), digit
 * script and digit value (data-11/data-08) and polarity (data-09),
 * but none checks that both sides carry the same number of
 * sentences. A dropped second sentence, or two Bangla sentences
 * merged into one English sentence, passes all of them while
 * teaching wrong sentence alignment -- the pair no longer says the
 * same amount of things, and held-out scoring against it is
 * measuring a different text.
 *
 * Method: count sentence-terminal clusters on each side.
 *   Terminals: danda U+0964, double danda U+0965, '.', '?', '!'.
 *   A run of adjacent terminals ("?!", "...", "।।" written as two
 *   dandas) is ONE cluster, so emphasis and ellipsis do not
 *   inflate the count.
 *   A '.' with a digit immediately before and after it (ASCII
 *   0-9 or Bangla U+09E6..U+09EF) is a decimal point, never a
 *   terminal: "3.5" and the Bangla-digit form are one quantity,
 *   not two sentences.
 *
 * Classification (precedence top to bottom):
 *   HARD_INVALID_UTF8  either side is not strict UTF-8.
 *   HARD_EMPTY         either side is NULL, empty, or whitespace
 *                      only: there is no pair to judge.
 *   REVIEW_COUNT       terminal-cluster counts differ.
 *   OK                 counts match, including 0/0 fragments
 *                      (a phrase pair is legitimate data).
 *
 * REVIEW is never rejection. Known limits, by design: an
 * abbreviation ("Mr.", "e.g.") counts as a terminal and will flag
 * a correct pair for human review (witness fixture below); a
 * terminal inside quotation marks counts the same as one outside;
 * a sentence with no terminal mark at all is invisible to this
 * gate, so a dropped unterminated sentence is a known miss. Count
 * parity proves nothing about translation correctness, word order,
 * or whether matched sentences mean the same thing.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum verdict {
    V_OK = 0,
    V_REVIEW_COUNT,
    V_HARD_INVALID_UTF8,
    V_HARD_EMPTY
};

struct side {
    size_t sentences;
    int invalid;
    int empty;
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

static int is_digit_cp(uint32_t cp)
{
    return (cp >= '0' && cp <= '9') ||
           (cp >= 0x09E6 && cp <= 0x09EF); /* Bangla digits */
}

static int is_terminal_cp(uint32_t cp)
{
    return cp == '.' || cp == '?' || cp == '!' ||
           cp == 0x0964 || /* danda */
           cp == 0x0965;   /* double danda */
}

static struct side scan_side(const char *text)
{
    struct side sd;
    sd.sentences = 0;
    sd.invalid = 0;
    sd.empty = 1;
    if (text == NULL)
        return sd;
    const unsigned char *s = (const unsigned char *)text;
    size_t left = strlen(text);
    uint32_t prev = 0;
    int have_prev = 0;
    int in_cluster = 0;
    while (left > 0) {
        uint32_t cp = 0;
        size_t used = decode_cp(s, left, &cp);
        if (used == 0) {
            sd.invalid = 1;
            return sd;
        }
        if (cp != ' ' && cp != '\t' && cp != '\n' && cp != '\r')
            sd.empty = 0;
        int terminal = is_terminal_cp(cp);
        if (terminal && cp == '.' && have_prev && is_digit_cp(prev)) {
            /* Decimal point only if a digit follows immediately. */
            uint32_t next = 0;
            if (left > used &&
                decode_cp(s + used, left - used, &next) != 0 &&
                is_digit_cp(next))
                terminal = 0;
        }
        if (terminal) {
            if (!in_cluster)
                sd.sentences++;
            in_cluster = 1;
        } else {
            in_cluster = 0;
        }
        prev = cp;
        have_prev = 1;
        s += used;
        left -= used;
    }
    return sd;
}

static enum verdict classify_pair(const char *bn, const char *en)
{
    struct side b = scan_side(bn);
    struct side e = scan_side(en);
    if (b.invalid || e.invalid)
        return V_HARD_INVALID_UTF8;
    if (b.empty || e.empty)
        return V_HARD_EMPTY;
    if (b.sentences != e.sentences)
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
    { "সে এল। সে বসল।", "He came. He sat.", V_OK },
    { "তুমি কোথায় যাও?", "Where are you going?", V_OK },
    /* Dropped / merged sentence: review, never silent pass. */
    { "সে এল। সে বসল।", "He came and sat.", V_REVIEW_COUNT },
    { "সে এল।", "He came. He sat down.", V_REVIEW_COUNT },
    /* Decimal points are not terminals, either digit script. */
    { "দাম ৩.৫ টাকা।", "The price is 3.5 taka.", V_OK },
    /* Ellipsis and ?! are one cluster each. */
    { "সে ভাবল... তারপর গেল!", "He thought... then left!", V_OK },
    { "সত্যি?!", "Really?!", V_OK },
    /* Fragment pairs are legitimate: 0/0 passes, 0/1 reviews. */
    { "লাল বই", "red book", V_OK },
    { "লাল বই", "It is a red book.", V_REVIEW_COUNT },
    /* Known-limit witness: abbreviation flags for human review. */
    { "তিনি শিক্ষক।", "He is Mr. Rahman.", V_REVIEW_COUNT },
    { "\xE0\xA7", "He came.", V_HARD_INVALID_UTF8 },
    { "সে এল।", "He \xFF came.", V_HARD_INVALID_UTF8 },
    { "", "He came.", V_HARD_EMPTY },
    { "সে এল।", "   ", V_HARD_EMPTY },
    { NULL, "He came.", V_HARD_EMPTY },
};

static int failures;

static void expect_count(const char *text, size_t want)
{
    struct side sd = scan_side(text);
    if (sd.invalid || sd.sentences != want) {
        printf("FAIL count: got %zu (invalid=%d) want %zu\n",
               sd.sentences, sd.invalid, want);
        failures++;
    }
}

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
    /* Exact-count witnesses, not just parity. */
    expect_count("এক। দুই? তিন!", 3);
    expect_count("Wait... really?! Yes.", 3);
    expect_count("3.5 and ৩.৫", 0);
    /* Non-vacuity: every verdict class must be exercised. */
    for (size_t v = 0; v < 4; v++)
        if (counts[v] == 0) {
            printf("FAIL verdict %zu never exercised\n", v);
            failures++;
        }
    if (failures != 0) {
        printf("sentence-count-parity-gate-data10: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("sentence-count-parity-gate-data10: %zu fixtures ok "
           "(ok=%zu review=%zu invalid=%zu empty=%zu)\n",
           n, counts[V_OK], counts[V_REVIEW_COUNT],
           counts[V_HARD_INVALID_UTF8], counts[V_HARD_EMPTY]);
    return 0;
}
