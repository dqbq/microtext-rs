/* Finite C witness for lean/Lean24FindBoundary.lean
 * (lean-24, opinion agi-lab #1838, leader permission
 * brainGAS #1831).
 *
 * Exhaustive over lists of length <= 4 with entries
 * 0..3 (341 lists) under 6 predicates, plus append
 * pairs of length <= 3 (85 x 85):
 *   - find returns the first passing entry, or -1
 *     (none) exactly when no member passes;
 *   - some-spec: a found value is a member and
 *     passes; none-spec: none implies no member
 *     passes; a passing member forces some;
 *   - append split: find over an append is the
 *     first list's match if any, else the second's;
 *   - first match hides later matches, order
 *     matters, none conflates empty with no-match,
 *     duplicates are invisible.
 * Finite checks only; the Lean file carries the proof.
 * Standard prior technique, Condition 8, no novelty or
 * AGI claim. No local build/test: CI is the judge. */
#include <stdio.h>
#include <stdlib.h>

#define MAXLEN 4
#define MAXVAL 3
#define NPREDS 6

static long checks;

static void fail(const char *what, int a, int b, int c)
{
    fprintf(stderr, "find-witness-lean24 FAIL %s %d %d %d\n",
            what, a, b, c);
    exit(1);
}

static int pred(int which, int x)
{
    switch (which) {
    case 0: return 0;
    case 1: return 1;
    case 2: return x == 0;
    case 3: return x == 2;
    case 4: return (x % 2) == 0;
    default: return x > 1;
    }
}

/* First passing entry, or -1 for none. */
static int find_first(int which, const int *xs, int len)
{
    int i;
    for (i = 0; i < len; i++)
        if (pred(which, xs[i]))
            return xs[i];
    return -1;
}

static int member(int y, const int *xs, int len)
{
    int i;
    for (i = 0; i < len; i++)
        if (xs[i] == y)
            return 1;
    return 0;
}

static void decode(int code, int len, int *xs)
{
    int i;
    for (i = 0; i < len; i++) {
        xs[i] = code % (MAXVAL + 1);
        code /= (MAXVAL + 1);
    }
}

static int pow_int(int base, int exp)
{
    int r = 1;
    while (exp-- > 0)
        r *= base;
    return r;
}

int main(void)
{
    int xs[MAXLEN], ys[MAXLEN], cat[2 * MAXLEN];
    int len, code, total, which, i;
    int len2, code2, total2;

    for (len = 0; len <= MAXLEN; len++) {
        total = pow_int(MAXVAL + 1, len);
        for (code = 0; code < total; code++) {
            decode(code, len, xs);
            for (which = 0; which < NPREDS; which++) {
                int found = find_first(which, xs, len);
                int any_pass = 0;
                for (i = 0; i < len; i++)
                    if (pred(which, xs[i]))
                        any_pass = 1;
                /* Existence iff some; none iff no pass. */
                if ((found >= 0) != any_pass)
                    fail("exists-iff-some", which, len, code);
                checks++;
                if (found >= 0) {
                    /* Some-spec: member and passes, and
                     * it is the FIRST passing entry. */
                    if (!member(found, xs, len))
                        fail("some-member", which, len, code);
                    if (!pred(which, found))
                        fail("some-passes", which, len, code);
                    for (i = 0; i < len && xs[i] != found; i++)
                        if (pred(which, xs[i]))
                            fail("first-wins", which, len, code);
                    checks += 3;
                } else {
                    /* None-spec: no member passes. */
                    for (i = 0; i < len; i++)
                        if (pred(which, xs[i]))
                            fail("none-spec", which, len, code);
                    checks++;
                }
            }
        }
    }

    /* Append split over all short pairs. */
    for (len = 0; len <= 3; len++) {
        total = pow_int(MAXVAL + 1, len);
        for (code = 0; code < total; code++) {
            decode(code, len, xs);
            for (len2 = 0; len2 <= 3; len2++) {
                total2 = pow_int(MAXVAL + 1, len2);
                for (code2 = 0; code2 < total2; code2++) {
                    decode(code2, len2, ys);
                    for (i = 0; i < len; i++)
                        cat[i] = xs[i];
                    for (i = 0; i < len2; i++)
                        cat[len + i] = ys[i];
                    for (which = 0; which < NPREDS; which++) {
                        int first = find_first(which, xs, len);
                        int expect = first >= 0
                            ? first
                            : find_first(which, ys, len2);
                        if (find_first(which, cat, len + len2)
                                != expect)
                            fail("append-split", which, len, len2);
                        checks++;
                    }
                }
            }
        }
    }

    /* Boundary fixtures: order, none conflation,
     * duplicate blindness. Predicate 5 is x > 1. */
    {
        int a[2] = {2, 3}, b[2] = {3, 2};
        int one[1] = {1}, dup[2] = {2, 2}, single[1] = {2};
        if (find_first(5, a, 2) != 2 || find_first(5, b, 2) != 3)
            fail("order-matters", 0, 0, 0);
        if (find_first(1, one, 0) != -1
                || find_first(0, one, 1) != -1)
            fail("none-conflates", 0, 0, 0);
        if (find_first(5, dup, 2) != find_first(5, single, 1))
            fail("count-blind", 0, 0, 0);
        checks += 3;
    }

    printf("find-witness-lean24 OK %ld checks\n", checks);
    return 0;
}
