/* theorem-34 finite witness: median-of-three boundary.
   med(a,b,c) = clamp of c into [min(a,b), max(a,b)], checked
   exhaustively against a sorting oracle (middle of the sorted
   triple) on a,b,c in 0..12, plus membership, two-le/two-ge,
   betweenness iff for each coordinate, permutation invariance,
   majority, monotonicity in each argument, and named sharpness
   witnesses (med loses extremes/sum, med is not the mean).
   General statement/proofs: lean/Theorem34MedianThreeBoundary.lean
   and docs/median-three-boundary-theorem34.md.
   Median/clamp is classical prior art, Condition 8, no
   novelty/AGI claim, and no mechanism is proposed here. */
#include <stdio.h>
#include <stdlib.h>

static long checks = 0;

static void expect(int cond, const char *what) {
    checks++;
    if (!cond) {
        fprintf(stderr, "median-three-theorem34 FAIL: %s\n", what);
        exit(1);
    }
}

static int mx(int a, int b) { return a <= b ? b : a; }
static int mn(int a, int b) { return a <= b ? a : b; }

static int med(int a, int b, int c) {
    return mx(mn(a, b), mn(mx(a, b), c));
}

/* Sorting oracle: middle value of the sorted triple. */
static int med_oracle(int a, int b, int c) {
    int x = a, y = b, z = c, t;
    if (x > y) { t = x; x = y; y = t; }
    if (y > z) { t = y; y = z; z = t; }
    if (x > y) { t = x; x = y; y = t; }
    return y;
}

static int between(int x, int lo, int hi) {
    return (lo <= x && x <= hi) || (hi <= x && x <= lo);
}

int main(void) {
    long tuples = 0, eq_a = 0, eq_b = 0, eq_c = 0;
    int a, b, c;

    for (a = 0; a <= 12; a++)
    for (b = 0; b <= 12; b++)
    for (c = 0; c <= 12; c++) {
        int m = med(a, b, c);
        tuples++;
        expect(m == med_oracle(a, b, c), "med = sorted middle");
        expect(m == a || m == b || m == c, "med is one of three");
        if (m == a) eq_a++;
        if (m == b) eq_b++;
        if (m == c) eq_c++;
        /* At least two <= med and at least two >= med. */
        expect((a <= m && b <= m) || (a <= m && c <= m) ||
               (b <= m && c <= m), "two le med");
        expect((m <= a && m <= b) || (m <= a && m <= c) ||
               (m <= b && m <= c), "two med le");
        /* Betweenness iff, each coordinate. */
        expect((m == a) == between(a, b, c), "med=a iff a between");
        expect((m == b) == between(b, a, c), "med=b iff b between");
        expect((m == c) == between(c, a, b), "med=c iff c between");
        /* Permutation invariance: all six orders. */
        expect(med(b, a, c) == m && med(a, c, b) == m &&
               med(b, c, a) == m && med(c, a, b) == m &&
               med(c, b, a) == m, "permutation invariant");
        /* Majority / idempotence shapes at this triple. */
        expect(med(a, a, b) == a && med(a, b, a) == a &&
               med(a, b, b) == b, "majority");
        /* Monotone in each argument: one step up never drops. */
        expect(med(a + 1, b, c) >= m, "mono left");
        expect(med(a, b + 1, c) >= m, "mono middle");
        expect(med(a, b, c + 1) >= m, "mono right");
        /* Bounds against threefold min/max. */
        expect(mn(mn(a, b), c) <= m && m <= mx(mx(a, b), c),
               "between min-all and max-all");
    }

    expect(tuples == 2197L, "13^3 tuples");
    expect(eq_a > 0 && eq_b > 0 && eq_c > 0,
           "each coordinate can be the median");
    expect(eq_a + eq_b + eq_c >= tuples,
           "median membership counted with overlap");

    /* Sharpness: same median, different extremes and sum. */
    expect(med(0, 5, 9) == 5 && med(4, 5, 6) == 5,
           "same median witness");
    expect(0 + 5 + 9 != 4 + 5 + 6, "sum not determined by med");
    /* Median is not the mean. */
    expect(med(0, 0, 10) == 0 && (0 + 0 + 10) / 3 == 3,
           "med is not mean");
    /* Non-vacuity: every position can supply the middle. */
    expect(med(0, 2, 1) == 1 && med(2, 0, 1) == 1 &&
           med(2, 1, 0) == 1, "middle from each position");
    /* Extremes alone do not move the median past the middle. */
    expect(med(0, 5, 100) == 5 && med(0, 5, 6) == 5,
           "far extreme ignored");

    printf("median-three-theorem34-ok tuples=%ld eq_a=%ld "
           "eq_b=%ld eq_c=%ld checks=%ld\n",
           tuples, eq_a, eq_b, eq_c, checks);
    return 0;
}
