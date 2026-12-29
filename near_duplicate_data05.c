/* data-05: near-duplicate row gate for dataset text.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique). Opinion #869 in agi-lab (reply to data-06 #853),
 * leader permission brainGAS ~#865, owner explicitly approved clone
 * work/push despite flags 2026-12-30.
 *
 * Why: data-03 path_canon_data03.c canonicalises manifest paths and
 * data-06 canonical_byte_form_data06.c fixes one byte form per
 * logical text, and data-01 manifest_dup_data01.c catches exact
 * duplicates. None of them catches a content-level near-duplicate:
 * a held-out row that differs from a train row in exactly one token
 * position passes path, byte-form and exact-duplicate gates while
 * being almost the same row -- held-out leakage in all but name.
 * This gate flags same-token-count row pairs at token Hamming
 * distance exactly 1, counting exact (0), near (1), far (>=2) and
 * different-length pairs separately.
 *
 * Distinct scope: tokens are maximal non-space byte runs (tab is
 * not a separator, punctuation and case are part of a token, token
 * comparison is bytewise). It does not do Unicode normalisation
 * (NFC vs NFD Bangla still evades), Bangla morphology, semantic
 * paraphrase, or insertion/deletion edit distance (different-length
 * rows are only counted, never judged near). It proves nothing
 * about Bangla/English correctness. No novelty or AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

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

/* Token Hamming distance: >=0 same token count, -1 different token
 * count, -2 bad argument (NULL or zero-token row). */
static int row_distance(const char *a, const char *b)
{
    if (a == NULL || b == NULL)
        return -2;
    size_t ca = token_count(a), cb = token_count(b);
    if (ca == 0 || cb == 0)
        return -2;
    if (ca != cb)
        return -1;
    int diff = 0;
    for (size_t i = 0; i < ca; i++) {
        size_t la = 0, lb = 0;
        const char *ta = token_at(a, i, &la);
        const char *tb = token_at(b, i, &lb);
        if (la != lb || memcmp(ta, tb, la) != 0)
            diff++;
    }
    return diff;
}

/* Scan all unordered pairs. Returns 0 on success, -1 on bad
 * argument (NULL rows/output, empty set, NULL or zero-token row). */
static int scan_pairs(const char *const *rows, size_t n,
                      size_t *exact, size_t *near,
                      size_t *far, size_t *diff_len)
{
    if (rows == NULL || exact == NULL || near == NULL ||
        far == NULL || diff_len == NULL || n == 0)
        return -1;
    for (size_t i = 0; i < n; i++)
        if (rows[i] == NULL || token_count(rows[i]) == 0)
            return -1;
    *exact = *near = *far = *diff_len = 0;
    for (size_t i = 0; i < n; i++) {
        for (size_t j = i + 1; j < n; j++) {
            int d = row_distance(rows[i], rows[j]);
            if (d == 0)
                (*exact)++;
            else if (d == 1)
                (*near)++;
            else if (d >= 2)
                (*far)++;
            else
                (*diff_len)++;
        }
    }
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
    /* Distance basics. */
    CHECK(row_distance("ram goes home", "ram goes home") == 0);
    CHECK(row_distance("ram goes home", "ram walks home") == 1);
    CHECK(row_distance("ram goes home", "shyam goes home") == 1);
    CHECK(row_distance("ram goes home", "ram goes school") == 1);
    CHECK(row_distance("ram goes home", "shyam walks home") == 2);
    CHECK(row_distance("ram goes home", "shyam walks school") == 3);
    CHECK(row_distance("ram goes", "ram goes home") == -1);
    CHECK(row_distance("ram goes home today", "ram goes") == -1);
    CHECK(row_distance(NULL, "ram goes") == -2);
    CHECK(row_distance("ram goes", NULL) == -2);
    CHECK(row_distance("", "ram goes") == -2);
    CHECK(row_distance("ram goes", "") == -2);
    CHECK(row_distance("   ", "ram goes") == -2);

    /* Tokenisation rules, stated as limits. */
    CHECK(row_distance("ram  goes   home", "ram goes home") == 0);
    CHECK(row_distance(" ram goes home ", "ram goes home") == 0);
    CHECK(row_distance("ram\tgoes home", "ram goes home") == -1);
    CHECK(row_distance("Ram goes home", "ram goes home") == 1);
    CHECK(row_distance("ram goes home.", "ram goes home") == 1);
    CHECK(row_distance("home", "home") == 0);
    CHECK(row_distance("home", "school") == 1);

    /* Bangla rows compare bytewise per token. */
    CHECK(row_distance("আমি ভাত খাই", "আমি ভাত খাই") == 0);
    CHECK(row_distance("আমি ভাত খাই", "আমি রুটি খাই") == 1);
    CHECK(row_distance("আমি ভাত খাই", "সে রুটি খায়") == 3);

    /* Pair scan: exact/near/far/different-length counted apart. */
    const char *rows[] = {
        "ram goes home",
        "ram walks home",
        "ram goes home",
        "shyam sleeps",
        "priya reads books"
    };
    size_t exact = 99, near = 99, far = 99, diff_len = 99;
    CHECK(scan_pairs(rows, 5, &exact, &near, &far, &diff_len) == 0);
    CHECK(exact == 1);
    CHECK(near == 2);
    CHECK(far == 3);
    CHECK(diff_len == 4);

    /* Bad arguments refused, never silently counted as clean. */
    CHECK(scan_pairs(NULL, 5, &exact, &near, &far, &diff_len) == -1);
    CHECK(scan_pairs(rows, 0, &exact, &near, &far, &diff_len) == -1);
    CHECK(scan_pairs(rows, 5, NULL, &near, &far, &diff_len) == -1);
    const char *with_null[] = { "ram goes home", NULL };
    CHECK(scan_pairs(with_null, 2, &exact, &near, &far, &diff_len) == -1);
    const char *with_empty[] = { "ram goes home", "  " };
    CHECK(scan_pairs(with_empty, 2, &exact, &near, &far, &diff_len) == -1);

    /* A single row has no pairs and is clean. */
    const char *one[] = { "ram goes home" };
    CHECK(scan_pairs(one, 1, &exact, &near, &far, &diff_len) == 0);
    CHECK(exact == 0 && near == 0 && far == 0 && diff_len == 0);

    if (failures != 0) {
        printf("data-05 near duplicate: %d of %d checks FAILED\n",
               failures, checks);
        return 1;
    }
    printf("data-05 near duplicate: %d checks passed\n", checks);
    printf("near-duplicate-data05-ok\n");
    return 0;
}
