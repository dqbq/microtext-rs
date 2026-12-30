/* Finite C witness for lean/Lean20RangeBoundary.lean
 * (lean-20, opinion agi-lab #1593, leader permission
 * brainGAS #1586).
 *
 * Exhaustive over starts 0..4 and counts 0..6:
 *   - length (from k n) == n;
 *   - from k n empty iff n == 0;
 *   - y member of from k n iff k <= y < k + n,
 *     endpoint k + n never a member;
 *   - split from k (m + n) ==
 *     append (from k m) (from (k + m) n);
 *   - start recoverable at positive count, zero
 *     collapse from 0 0 == from 1 0;
 *   - range m == range n iff m == n.
 * Finite checks only; the Lean file carries the proof.
 * Standard prior technique, Condition 8, no novelty or
 * AGI claim. No local build/test: CI is the judge. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXK 4
#define MAXN 6
#define CAP 32

static int checks;

static void fail(const char *what, int a, int b, int c, int d)
{
    fprintf(stderr, "range-witness-lean20 FAIL %s %d %d %d %d\n",
            what, a, b, c, d);
    exit(1);
}

static int from(int k, int n, int *out)
{
    int i;
    for (i = 0; i < n; i++)
        out[i] = k + i;
    return n;
}

static int list_eq(const int *a, int la, const int *b, int lb)
{
    int i;
    if (la != lb)
        return 0;
    for (i = 0; i < la; i++)
        if (a[i] != b[i])
            return 0;
    return 1;
}

static int member(int y, const int *xs, int len)
{
    int i;
    for (i = 0; i < len; i++)
        if (xs[i] == y)
            return 1;
    return 0;
}

int main(void)
{
    int a[CAP], b[CAP], cat[CAP];
    int k, j, m, n, y;

    for (k = 0; k <= MAXK; k++) {
        for (n = 0; n <= MAXN; n++) {
            int la = from(k, n, a);
            checks++;
            if (la != n)
                fail("length", k, n, la, 0);
            checks++;
            if ((la == 0) != (n == 0))
                fail("empty-iff", k, n, la, 0);
            for (y = 0; y <= MAXK + MAXN + 1; y++) {
                int want = (k <= y && y < k + n);
                checks++;
                if (member(y, a, la) != want)
                    fail("member", k, n, y, want);
            }
            checks++;
            if (member(k + n, a, la))
                fail("endpoint", k, n, k + n, 0);
            if (n > 0) {
                checks++;
                if (!member(k, a, la))
                    fail("start", k, n, k, 0);
            }
        }
    }

    for (k = 0; k <= MAXK; k++) {
        for (m = 0; m <= MAXN; m++) {
            for (n = 0; n <= MAXN; n++) {
                int la = from(k, m, a);
                int lb = from(k + m, n, b);
                int lc;
                memcpy(cat, a, (size_t)la * sizeof(int));
                memcpy(cat + la, b, (size_t)lb * sizeof(int));
                lc = from(k, m + n, b);
                checks++;
                if (!list_eq(cat, la + lb, b, lc))
                    fail("split", k, m, n, 0);
            }
        }
    }

    for (k = 0; k <= MAXK; k++) {
        for (j = 0; j <= MAXK; j++) {
            for (n = 0; n <= MAXN; n++) {
                int la = from(k, n, a);
                int lb = from(j, n, b);
                int want = (n == 0 || k == j);
                checks++;
                if (list_eq(a, la, b, lb) != want)
                    fail("start-recover", k, j, n, want);
            }
        }
    }

    for (m = 0; m <= MAXN; m++) {
        for (n = 0; n <= MAXN; n++) {
            int la = from(0, m, a);
            int lb = from(0, n, b);
            checks++;
            if (list_eq(a, la, b, lb) != (m == n))
                fail("range-eq", m, n, la, lb);
        }
    }

    /* Zero collapse, named explicitly. */
    {
        int la = from(0, 0, a);
        int lb = from(1, 0, b);
        checks++;
        if (!list_eq(a, la, b, lb))
            fail("zero-collapse", 0, 0, 1, 0);
    }

    printf("range-witness-lean20-ok starts=0..%d counts=0..%d "
           "checks=%d\n", MAXK, MAXN, checks);
    return 0;
}
