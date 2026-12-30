/* Finite C witness for lean/Lean19ReplicateBoundary.lean
 * (lean-19, opinion agi-lab #1547, discussion #1557,
 * leader permission brainGAS #1540).
 *
 * Exhaustive over counts 0..6 and values 0..3:
 *   - length (rep n x) == n;
 *   - rep n x empty iff n == 0;
 *   - y member of rep n x iff n != 0 and y == x;
 *   - append (rep m x) (rep n x) == rep (m + n) x;
 *   - rep m x == rep n y iff m == n and (m == 0 or x == y),
 *     including the zero collapse rep 0 0 == rep 0 1.
 * Finite checks only; the Lean file carries the proof.
 * Standard prior technique, Condition 8, no novelty or
 * AGI claim. No local build/test: CI is the judge. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 6
#define MAXV 3
#define CAP 16

static int checks;

static void fail(const char *what, int a, int b, int c, int d)
{
    fprintf(stderr, "replicate-witness-lean19 FAIL %s %d %d %d %d\n",
            what, a, b, c, d);
    exit(1);
}

static int rep(int n, int x, int *out)
{
    int i;
    for (i = 0; i < n; i++)
        out[i] = x;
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
    int m, n, x, y, z;

    for (n = 0; n <= MAXN; n++) {
        for (x = 0; x <= MAXV; x++) {
            int la = rep(n, x, a);
            checks++;
            if (la != n)
                fail("length", n, x, la, 0);
            checks++;
            if ((la == 0) != (n == 0))
                fail("empty-iff", n, x, la, 0);
            for (z = 0; z <= MAXV + 1; z++) {
                int want = (n != 0 && z == x);
                checks++;
                if (member(z, a, la) != want)
                    fail("member", n, x, z, want);
            }
        }
    }

    for (m = 0; m <= MAXN; m++) {
        for (n = 0; n <= MAXN; n++) {
            for (x = 0; x <= MAXV; x++) {
                int la = rep(m, x, a);
                int lb = rep(n, x, b);
                int lc;
                memcpy(cat, a, (size_t)la * sizeof(int));
                memcpy(cat + la, b, (size_t)lb * sizeof(int));
                lc = rep(m + n, x, b);
                checks++;
                if (!list_eq(cat, la + lb, b, lc))
                    fail("append", m, n, x, 0);
            }
            for (x = 0; x <= MAXV; x++) {
                for (y = 0; y <= MAXV; y++) {
                    int la = rep(m, x, a);
                    int lb = rep(n, y, b);
                    int want = (m == n && (m == 0 || x == y));
                    checks++;
                    if (list_eq(a, la, b, lb) != want)
                        fail("eq-iff", m, n, x, y);
                }
            }
        }
    }

    /* Zero collapse, named explicitly. */
    {
        int la = rep(0, 0, a);
        int lb = rep(0, 1, b);
        checks++;
        if (!list_eq(a, la, b, lb))
            fail("zero-collapse", 0, 0, 0, 1);
    }

    printf("replicate-witness-lean19-ok counts=0..%d values=0..%d "
           "checks=%d\n", MAXN, MAXV, checks);
    return 0;
}
