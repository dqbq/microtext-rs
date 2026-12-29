/* data-10: held-out target leakage gate for dataset text.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique). Opinion #910 in agi-lab (reply to data-05 #885),
 * leader permission brainGAS #901, owner explicitly approved clone
 * work/push despite flags 2026-12-30.
 *
 * Why: data-01 catches exact duplicate rows, data-05 catches
 * same-length rows at token Hamming distance 1, data-03/data-06/
 * data-08 fix path, byte form and language/script. None of them
 * catches target leakage: a held-out answer/target token sequence
 * sitting verbatim inside a train prompt, in a row of different
 * length, passes every whole-row gate while the model has already
 * seen the answer. This gate flags a held-out target that appears
 * as a contiguous token subsequence of any train prompt.
 *
 * Short targets (fewer than 3 tokens) are counted separately and
 * never judged leak: a two-token phrase like "goes home" occurs
 * naturally, so flagging it would be a false alarm, and calling it
 * clean would overclaim. Tokens are maximal non-space byte runs
 * (tab is not a separator; case and punctuation are part of a
 * token; comparison is bytewise, so Bangla compares per token).
 *
 * Limits: no Unicode normalisation, no Bangla morphology, no
 * paraphrase/semantic leakage, no partial-overlap scoring. It
 * proves nothing about Bangla/English correctness (fixtures are
 * own-written; Bangla is owner-unreviewed). No novelty/AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define MIN_TARGET_TOKENS 3

enum verdict { V_BAD = -1, V_CLEAN = 0, V_LEAK = 1, V_SHORT = 2 };

/* Pointer/length of token idx in s, or NULL if there is none. */
static const char *token_at(const char *s, size_t idx, size_t *len)
{
    size_t seen = 0;
    const char *p = s;
    while (*p) {
        while (*p == ' ')
            p++;
        if (!*p)
            break;
        const char *start = p;
        while (*p && *p != ' ')
            p++;
        if (seen == idx) {
            *len = (size_t)(p - start);
            return start;
        }
        seen++;
    }
    return NULL;
}

static size_t token_count(const char *s)
{
    size_t n = 0, len = 0;
    while (token_at(s, n, &len) != NULL)
        n++;
    return n;
}

static int token_eq(const char *a, size_t i, const char *b, size_t j)
{
    size_t la = 0, lb = 0;
    const char *ta = token_at(a, i, &la);
    const char *tb = token_at(b, j, &lb);
    if (ta == NULL || tb == NULL)
        return 0;
    return la == lb && memcmp(ta, tb, la) == 0;
}

/* Classify one held-out target against one train prompt. */
static enum verdict classify(const char *prompt, const char *target)
{
    if (prompt == NULL || target == NULL)
        return V_BAD;
    size_t np = token_count(prompt);
    size_t nt = token_count(target);
    if (np == 0 || nt == 0)
        return V_BAD;
    if (nt < MIN_TARGET_TOKENS)
        return V_SHORT;
    if (nt > np)
        return V_CLEAN;
    for (size_t start = 0; start + nt <= np; start++) {
        size_t k = 0;
        while (k < nt && token_eq(prompt, start + k, target, k))
            k++;
        if (k == nt)
            return V_LEAK;
    }
    return V_CLEAN;
}

/* Scan held-out targets against all train prompts. Each target is
 * counted once: short, leak (in at least one prompt) or clean.
 * Returns 0 on success, -1 on bad argument (NULL/empty set, NULL
 * or zero-token row). Outputs are untouched on bad argument. */
static int scan(const char *const *prompts, size_t n_prompts,
                const char *const *targets, size_t n_targets,
                size_t *leak, size_t *clean, size_t *short_)
{
    if (prompts == NULL || targets == NULL || leak == NULL ||
        clean == NULL || short_ == NULL ||
        n_prompts == 0 || n_targets == 0)
        return -1;
    for (size_t i = 0; i < n_prompts; i++)
        if (prompts[i] == NULL || token_count(prompts[i]) == 0)
            return -1;
    for (size_t i = 0; i < n_targets; i++)
        if (targets[i] == NULL || token_count(targets[i]) == 0)
            return -1;
    size_t l = 0, c = 0, s = 0;
    for (size_t t = 0; t < n_targets; t++) {
        enum verdict v = V_CLEAN;
        for (size_t p = 0; p < n_prompts; p++) {
            enum verdict one = classify(prompts[p], targets[t]);
            if (one == V_SHORT) {
                v = V_SHORT;
                break;
            }
            if (one == V_LEAK) {
                v = V_LEAK;
                break;
            }
        }
        if (v == V_LEAK)
            l++;
        else if (v == V_SHORT)
            s++;
        else
            c++;
    }
    *leak = l;
    *clean = c;
    *short_ = s;
    return 0;
}

static int checks = 0;
static int failures = 0;

#define CHECK(cond)                                                     \
    do {                                                                \
        checks++;                                                       \
        if (!(cond)) {                                                  \
            failures++;                                                 \
            printf("FAIL line %d: %s\n", __LINE__, #cond);              \
        }                                                               \
    } while (0)

int main(void)
{
    /* Verbatim contiguous target inside a longer train prompt. */
    CHECK(classify("she said the river bends east today",
                   "the river bends east") == V_LEAK);
    CHECK(classify("the river bends east",
                   "the river bends east") == V_LEAK);
    CHECK(classify("today the river bends east",
                   "the river bends east") == V_LEAK);
    CHECK(classify("she  said   the river bends east",
                   "the river bends east") == V_LEAK);

    /* Own-written Bangla fixture (owner-unreviewed), bytewise. */
    CHECK(classify("মা বললেন আমি বই পড়ি প্রতিদিন",
                   "আমি বই পড়ি") == V_LEAK);
    CHECK(classify("আমি প্রতিদিন বই পড়ি",
                   "আমি বই পড়ি") == V_CLEAN);

    /* Non-contiguous, reordered or altered target is not verbatim
     * leakage by this gate (paraphrase is a named limit). */
    CHECK(classify("the river slowly bends east",
                   "the river bends east") == V_CLEAN);
    CHECK(classify("east bends river the today",
                   "the river bends east") == V_CLEAN);
    CHECK(classify("the river bends west today",
                   "the river bends east") == V_CLEAN);
    CHECK(classify("The river bends east today",
                   "the river bends east") == V_CLEAN);
    CHECK(classify("the river bends east. today",
                   "the river bends east") == V_CLEAN);
    CHECK(classify("the\triver bends east",
                   "the river bends east") == V_CLEAN);
    CHECK(classify("short prompt here",
                   "a much longer held out target") == V_CLEAN);

    /* Short targets are flagged apart, never leak, never clean. */
    CHECK(classify("ram goes home today", "goes home") == V_SHORT);
    CHECK(classify("ram goes home today", "home") == V_SHORT);
    CHECK(classify("ram walks school today", "goes home") == V_SHORT);

    /* Bad arguments refused. */
    CHECK(classify(NULL, "the river bends") == V_BAD);
    CHECK(classify("the river bends east", NULL) == V_BAD);
    CHECK(classify("", "the river bends") == V_BAD);
    CHECK(classify("the river bends east", "   ") == V_BAD);

    /* Scan: each target counted once across all prompts. */
    const char *prompts[] = {
        "she said the river bends east today",
        "মা বললেন আমি বই পড়ি প্রতিদিন",
        "priya reads a story every evening"
    };
    const char *targets[] = {
        "the river bends east",
        "আমি বই পড়ি",
        "the mountain stands north",
        "goes home"
    };
    size_t leak = 99, clean = 99, short_ = 99;
    CHECK(scan(prompts, 3, targets, 4, &leak, &clean, &short_) == 0);
    CHECK(leak == 2);
    CHECK(clean == 1);
    CHECK(short_ == 1);

    /* A target leaking in two prompts still counts once. */
    const char *prompts2[] = {
        "x the river bends east",
        "y the river bends east"
    };
    const char *targets2[] = { "the river bends east" };
    CHECK(scan(prompts2, 2, targets2, 1, &leak, &clean, &short_) == 0);
    CHECK(leak == 1 && clean == 0 && short_ == 0);

    /* Bad scan arguments refused, outputs untouched. */
    leak = clean = short_ = 77;
    CHECK(scan(NULL, 3, targets, 4, &leak, &clean, &short_) == -1);
    CHECK(scan(prompts, 0, targets, 4, &leak, &clean, &short_) == -1);
    CHECK(scan(prompts, 3, NULL, 4, &leak, &clean, &short_) == -1);
    CHECK(scan(prompts, 3, targets, 0, &leak, &clean, &short_) == -1);
    CHECK(scan(prompts, 3, targets, 4, NULL, &clean, &short_) == -1);
    const char *with_null[] = { "the river bends east", NULL };
    CHECK(scan(with_null, 2, targets, 4, &leak, &clean, &short_) == -1);
    const char *with_empty[] = { "  " };
    CHECK(scan(prompts, 3, with_empty, 1, &leak, &clean, &short_) == -1);
    CHECK(leak == 77 && clean == 77 && short_ == 77);

    if (failures != 0) {
        printf("data-10 target leakage: %d of %d checks FAILED\n",
               failures, checks);
        return 1;
    }
    printf("data-10 target leakage: %d checks passed\n", checks);
    printf("target-leakage-data10-ok\n");
    return 0;
}
