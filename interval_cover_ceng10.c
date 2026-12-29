/* interval_cover_ceng10.c -- c-eng-10, agi-lab.
 * Opinion #912 (reply to c-eng-09 #879), leader permission #901,
 * owner explicitly approved clone work/push 2026-12-30.
 *
 * Exact half-open interval cover checker over [0, n).
 *
 * Theorem-first framing (elementary, classical): for intervals
 * with integer endpoints, the family is an exact cover of [0, n)
 * -- every point covered exactly once -- iff all of these hold:
 *   (a) every interval is non-empty and inside [0, n);
 *   (b) intervals are pairwise disjoint (adjacency [0,3),[3,7)
 *       is disjoint, not overlap);
 *   (c) total length equals n.
 * Proof sketch: (=>) is immediate. (<=) disjoint subintervals of
 * [0, n) have union of cardinality equal to the sum of lengths;
 * if that sum is n and the union sits inside the n-point set
 * [0, n), the union is all of it, and disjointness gives
 * exactly-once. So no sorting and no per-point scan are needed:
 * pairwise disjointness plus a length sum decides cover.
 *
 * Findings are distinct bits, never collapsed into one boolean:
 *   BAD_N        n == 0 (an empty universe is refused, not
 *                vacuously "covered" by the empty family);
 *   BAD_INPUT    NULL interval array with count > 0;
 *   EMPTY        some interval has lo >= hi (empty or reversed);
 *                such intervals are excluded from overlap/total;
 *   OUT_OF_RANGE some non-empty interval has hi > n;
 *   OVERLAP      two non-empty intervals share a point;
 *   GAP          total length (capped at n) is below n. For
 *                valid in-range disjoint families this is exactly
 *                "some point uncovered"; alongside OUT_OF_RANGE
 *                it is only a length-shortfall signal.
 * Exact cover iff the returned mask is 0. The length sum is
 * capped at n, so it cannot overflow even at n = UINT64_MAX.
 *
 * Distinct from data-04 split-range policy (tagged train/held-out
 * ranges, disjointness only, no cover completeness), c-eng-08
 * retry budget and c-eng-09 verdict algebra. Own code from
 * scratch, libc only, no Python (Condition 8). Interval cover
 * is standard prior technique; no novelty/AGI claim. Limits:
 * O(count^2) pairwise check, synthetic fixtures, integer
 * endpoints only -- proves nothing about any real caller
 * partitioning its work correctly. No local build; CI is judge.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

enum {
    COVER_BAD_N = 1u << 0,
    COVER_BAD_INPUT = 1u << 1,
    COVER_EMPTY = 1u << 2,
    COVER_OUT_OF_RANGE = 1u << 3,
    COVER_OVERLAP = 1u << 4,
    COVER_GAP = 1u << 5
};

struct interval {
    uint64_t lo; /* inclusive */
    uint64_t hi; /* exclusive */
};

/* Returns finding mask; *total_out (if non-NULL) receives the
 * summed length of non-empty intervals, capped at n. */
static unsigned cover_check(uint64_t n, const struct interval *iv,
                            size_t count, uint64_t *total_out)
{
    unsigned mask = 0;
    uint64_t total = 0;
    size_t i, j;

    if (total_out != NULL) *total_out = 0;
    if (n == 0) return COVER_BAD_N;
    if (iv == NULL && count > 0) return COVER_BAD_INPUT;

    for (i = 0; i < count; i++) {
        uint64_t len;
        if (iv[i].lo >= iv[i].hi) {
            mask |= COVER_EMPTY;
            continue; /* excluded from overlap and total */
        }
        if (iv[i].hi > n) mask |= COVER_OUT_OF_RANGE;
        len = iv[i].hi - iv[i].lo;
        /* Cap at n: total <= n invariant, so n - total is safe
         * and the sum can never wrap, even near UINT64_MAX. */
        if (len > n - total) total = n;
        else total += len;
    }

    for (i = 0; i < count; i++) {
        if (iv[i].lo >= iv[i].hi) continue;
        for (j = i + 1; j < count; j++) {
            if (iv[j].lo >= iv[j].hi) continue;
            /* Half-open overlap; adjacency lo == other hi is not. */
            if (iv[i].lo < iv[j].hi && iv[j].lo < iv[i].hi)
                mask |= COVER_OVERLAP;
        }
    }

    if (total < n) mask |= COVER_GAP;
    if (total_out != NULL) *total_out = total;
    return mask;
}

static int checks = 0;
static int failures = 0;

static void expect(const char *name, uint64_t n,
                   const struct interval *iv, size_t count,
                   unsigned want_mask, uint64_t want_total)
{
    uint64_t total = UINT64_MAX; /* poison: must be overwritten */
    unsigned got = cover_check(n, iv, count, &total);
    checks++;
    if (got != want_mask || total != want_total) {
        failures++;
        printf("FAIL %s: mask=%u want=%u total=%llu want=%llu\n",
               name, got, want_mask,
               (unsigned long long)total,
               (unsigned long long)want_total);
    }
}

#define ARRAY_LEN(a) (sizeof(a) / sizeof((a)[0]))

int main(void)
{
    static const struct interval whole[] = {{0, 10}};
    static const struct interval adjacent[] = {{0, 3}, {3, 7}, {7, 10}};
    static const struct interval unsorted[] = {{7, 10}, {0, 3}, {3, 7}};
    static const struct interval gap[] = {{0, 3}, {4, 10}};
    static const struct interval overlap[] = {{0, 5}, {4, 10}};
    static const struct interval overlap_gap[] = {{0, 5}, {4, 6}};
    static const struct interval out[] = {{0, 11}};
    static const struct interval empty_inside[] = {{0, 10}, {5, 5}};
    static const struct interval reversed[] = {{5, 2}, {0, 10}};
    static const struct interval points[] = {{0, 1}, {1, 2}, {2, 3}};
    static const struct interval duplicate[] = {{0, 5}, {0, 5}};
    static const struct interval nested[] = {{0, 10}, {2, 3}};
    static const struct interval out_gap[] = {{8, 12}};
    static const struct interval beyond[] = {{10, 12}};
    static const struct interval huge[] = {{0, UINT64_MAX}};
    static const struct interval huge_dup[] = {{0, UINT64_MAX},
                                               {0, UINT64_MAX}};
    /* Exhaustive small case: every subset of the 6 candidate
     * intervals over [0, 3), checked against brute-force
     * per-point coverage counts. */
    static const struct interval cand[] = {
        {0, 1}, {1, 2}, {2, 3}, {0, 2}, {1, 3}, {0, 3}
    };
    unsigned subset;

    expect("whole", 10, whole, ARRAY_LEN(whole), 0, 10);
    expect("adjacent", 10, adjacent, ARRAY_LEN(adjacent), 0, 10);
    expect("unsorted", 10, unsorted, ARRAY_LEN(unsorted), 0, 10);
    expect("points", 3, points, ARRAY_LEN(points), 0, 3);
    expect("gap", 10, gap, ARRAY_LEN(gap), COVER_GAP, 9);
    expect("overlap", 10, overlap, ARRAY_LEN(overlap),
           COVER_OVERLAP, 10); /* raw sum 11, capped at n */
    expect("overlap-gap", 10, overlap_gap, ARRAY_LEN(overlap_gap),
           COVER_OVERLAP | COVER_GAP, 7);
    expect("out-of-range", 10, out, ARRAY_LEN(out),
           COVER_OUT_OF_RANGE, 10);
    expect("empty-inside", 10, empty_inside, ARRAY_LEN(empty_inside),
           COVER_EMPTY, 10); /* empty adds no overlap, no length */
    expect("reversed", 10, reversed, ARRAY_LEN(reversed),
           COVER_EMPTY, 10);
    expect("duplicate", 5, duplicate, ARRAY_LEN(duplicate),
           COVER_OVERLAP, 5);
    expect("nested", 10, nested, ARRAY_LEN(nested), COVER_OVERLAP, 10);
    expect("out-gap", 10, out_gap, ARRAY_LEN(out_gap),
           COVER_OUT_OF_RANGE | COVER_GAP, 4);
    expect("beyond", 10, beyond, ARRAY_LEN(beyond),
           COVER_OUT_OF_RANGE | COVER_GAP, 2);
    expect("bad-n", 0, whole, ARRAY_LEN(whole), COVER_BAD_N, 0);
    expect("empty-family", 5, NULL, 0, COVER_GAP, 0);
    expect("null-input", 5, NULL, 2, COVER_BAD_INPUT, 0);
    expect("huge", UINT64_MAX, huge, ARRAY_LEN(huge), 0, UINT64_MAX);
    expect("huge-dup", UINT64_MAX, huge_dup, ARRAY_LEN(huge_dup),
           COVER_OVERLAP, UINT64_MAX); /* capped, never wraps */

    for (subset = 0; subset < (1u << ARRAY_LEN(cand)); subset++) {
        struct interval fam[ARRAY_LEN(cand)];
        size_t k = 0, i;
        uint64_t total = 0, p;
        unsigned mask;
        int exact = 1, any_double = 0;
        for (i = 0; i < ARRAY_LEN(cand); i++)
            if (subset & (1u << i)) fam[k++] = cand[i];
        mask = cover_check(3, fam, k, &total);
        for (p = 0; p < 3; p++) {
            size_t c = 0;
            for (i = 0; i < k; i++)
                if (fam[i].lo <= p && p < fam[i].hi) c++;
            if (c != 1) exact = 0;
            if (c >= 2) any_double = 1;
        }
        checks++;
        /* Candidates are all valid and in-range, so only
         * OVERLAP/GAP may appear; mask==0 iff brute-force exact;
         * OVERLAP iff some point is double-covered. */
        if ((mask & ~(COVER_OVERLAP | COVER_GAP)) != 0 ||
            (mask == 0) != exact ||
            ((mask & COVER_OVERLAP) != 0) != any_double ||
            ((mask & COVER_GAP) != 0) != (total < 3)) {
            failures++;
            printf("FAIL subset=%u mask=%u total=%llu exact=%d\n",
                   subset, mask, (unsigned long long)total, exact);
        }
    }

    printf("interval-cover-ceng10: %d checks, %d failures\n",
           checks, failures);
    if (failures != 0) return EXIT_FAILURE;
    printf("interval-cover-ceng10-ok\n");
    return EXIT_SUCCESS;
}
