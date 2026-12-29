/* data-07: permutation-duplicate row gate for dataset text.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique). Opinion #904 in agi-lab (reply to data-05 #885),
 * leader permission brainGAS #901, owner explicitly approved clone
 * work/push 2026-12-30.
 *
 * Why: data-01 catches exact duplicates, data-05 near_duplicate
 * catches token Hamming distance exactly 1, data-08 lang-script
 * catches tag/script mismatch, data-06 fixes byte form, data-03
 * canonicalises paths, c-eng-01 overlap_multiset counts whole-line
 * multiplicity. None catches a held-out row that is the same tokens
 * permuted: word order shuffled in >=2 positions passes all of
 * those while carrying almost no new combination. This gate flags
 * same-token-multiset rows whose order differs, counting exact
 * pairs apart.
 *
 * Distinct scope: tokens are maximal non-space byte runs (tab is
 * not a separator, case and punctuation are part of a token, token
 * comparison is bytewise, so Bangla tokens compare as bytes). It
 * does not do Unicode normalisation, Bangla morphology, semantic
 * paraphrase, or subset/superset leakage (different token counts
 * are DISTINCT, never flagged). It proves nothing about Bangla or
 * English correctness; Bangla fixtures are owner-unreviewed.
 * No novelty or AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define MAX_TOKENS 64

enum pair_class {
    PAIR_INVALID = -1,
    PAIR_DISTINCT = 0,
    PAIR_EXACT = 1,
    PAIR_PERMUTED = 2
};

struct token {
    const char *ptr;
    size_t len;
};

/* Split s into space-separated tokens. Returns token count, or -1
 * for NULL, zero tokens, or more than MAX_TOKENS tokens. */
static int tokenise(const char *s, struct token *out)
{
    int n = 0;
    const char *p = s;
    if (!s)
        return -1;
    while (*p) {
        while (*p == ' ')
            p++;
        if (!*p)
            break;
        if (n >= MAX_TOKENS)
            return -1;
        out[n].ptr = p;
        while (*p && *p != ' ')
            p++;
        out[n].len = (size_t)(p - out[n].ptr);
        n++;
    }
    return n > 0 ? n : -1;
}

static int token_equal(struct token a, struct token b)
{
    return a.len == b.len && memcmp(a.ptr, b.ptr, a.len) == 0;
}

static int count_in(const struct token *toks, int n, struct token t)
{
    int c = 0;
    for (int i = 0; i < n; i++)
        if (token_equal(toks[i], t))
            c++;
    return c;
}

static enum pair_class classify_pair(const char *a, const char *b)
{
    struct token ta[MAX_TOKENS], tb[MAX_TOKENS];
    int na = tokenise(a, ta);
    int nb = tokenise(b, tb);
    if (na < 0 || nb < 0)
        return PAIR_INVALID;
    if (na != nb)
        return PAIR_DISTINCT;
    int same_order = 1;
    for (int i = 0; i < na; i++)
        if (!token_equal(ta[i], tb[i]))
            same_order = 0;
    if (same_order)
        return PAIR_EXACT;
    for (int i = 0; i < na; i++)
        if (count_in(ta, na, ta[i]) != count_in(tb, nb, ta[i]))
            return PAIR_DISTINCT;
    return PAIR_PERMUTED;
}

struct scan_counts {
    int exact, permuted, distinct, invalid;
};

/* Classify every unordered pair among rows[0..n). Returns 0, or -1
 * for NULL rows / n < 2. */
static int scan_rows(const char *const *rows, int n,
                     struct scan_counts *out)
{
    if (!rows || !out || n < 2)
        return -1;
    out->exact = out->permuted = out->distinct = out->invalid = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            switch (classify_pair(rows[i], rows[j])) {
            case PAIR_EXACT:    out->exact++;    break;
            case PAIR_PERMUTED: out->permuted++; break;
            case PAIR_DISTINCT: out->distinct++; break;
            default:            out->invalid++;  break;
            }
    return 0;
}

static int checks = 0, failures = 0;

static void expect_pair(const char *a, const char *b,
                        enum pair_class want, const char *label)
{
    checks++;
    enum pair_class got = classify_pair(a, b);
    if (got != want) {
        failures++;
        printf("FAIL %s: got %d want %d\n", label, (int)got, (int)want);
    }
}

int main(void)
{
    /* Own-written fixtures. Bangla rows owner-unreviewed. */
    expect_pair("the cat sleeps", "the cat sleeps", PAIR_EXACT, "en-exact");
    expect_pair("the cat sleeps", "sleeps the cat", PAIR_PERMUTED, "en-perm");
    expect_pair("the cat sleeps", "cat sleeps the", PAIR_PERMUTED, "en-perm2");
    expect_pair("the cat sleeps", "the dog sleeps", PAIR_DISTINCT, "en-word");
    expect_pair("the cat", "the cat sleeps", PAIR_DISTINCT, "subset");
    expect_pair("the cat sleeps now", "the cat", PAIR_DISTINCT, "superset");
    expect_pair("ha ha na", "na ha ha", PAIR_PERMUTED, "repeat-perm");
    expect_pair("ha ha na", "ha na na", PAIR_DISTINCT, "repeat-count");
    expect_pair("ha ha na", "ha ha na", PAIR_EXACT, "repeat-exact");
    expect_pair("Cat sleeps", "cat sleeps", PAIR_DISTINCT, "case");
    expect_pair("cat, sleeps", "sleeps cat,", PAIR_PERMUTED, "punct-perm");
    expect_pair("cat, sleeps", "sleeps cat", PAIR_DISTINCT, "punct-diff");
    expect_pair("one", "one", PAIR_EXACT, "single-exact");
    expect_pair("one", "two", PAIR_DISTINCT, "single-diff");
    expect_pair("  the   cat  ", "cat the", PAIR_PERMUTED, "space-runs");
    expect_pair("the\tcat sleeps", "sleeps the\tcat", PAIR_PERMUTED,
                "tab-in-token");
    expect_pair("the\tcat", "cat the", PAIR_DISTINCT, "tab-not-sep");
    /* Bangla, own-written, owner-unreviewed: "ami boi pori". */
    expect_pair("আমি বই পড়ি", "আমি বই পড়ি", PAIR_EXACT, "bn-exact");
    expect_pair("আমি বই পড়ি", "বই আমি পড়ি", PAIR_PERMUTED, "bn-perm");
    expect_pair("আমি বই পড়ি", "পড়ি বই আমি", PAIR_PERMUTED, "bn-perm2");
    expect_pair("আমি বই পড়ি", "আমি ভাত খাই", PAIR_DISTINCT, "bn-word");
    expect_pair("মা ভাত রান্না করেন", "ভাত মা করেন রান্না", PAIR_PERMUTED,
                "bn-perm4");
    /* Invalid inputs refused, never silently distinct. */
    expect_pair(NULL, "the cat", PAIR_INVALID, "null-a");
    expect_pair("the cat", NULL, PAIR_INVALID, "null-b");
    expect_pair("", "the cat", PAIR_INVALID, "empty");
    expect_pair("   ", "the cat", PAIR_INVALID, "spaces-only");

    /* Scan: 4 rows -> 6 pairs: 1 exact, 2 permuted, 3 distinct. */
    const char *rows[] = {
        "the cat sleeps",
        "sleeps cat the",
        "the cat sleeps",
        "a bird flies far"
    };
    struct scan_counts sc;
    checks++;
    if (scan_rows(rows, 4, &sc) != 0 || sc.exact != 1 ||
        sc.permuted != 2 || sc.distinct != 3 || sc.invalid != 0) {
        failures++;
        printf("FAIL scan: exact=%d permuted=%d distinct=%d invalid=%d\n",
               sc.exact, sc.permuted, sc.distinct, sc.invalid);
    }
    checks++;
    if (scan_rows(NULL, 4, &sc) != -1 || scan_rows(rows, 1, &sc) != -1) {
        failures++;
        printf("FAIL scan-refusal\n");
    }

    printf("data-07 permutation-duplicate gate: %d checks, %d failures\n",
           checks, failures);
    if (failures == 0)
        printf("permutation-duplicate-data07-ok\n");
    return failures == 0 ? 0 : 1;
}
