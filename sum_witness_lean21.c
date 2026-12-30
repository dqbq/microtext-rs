/* Finite C witness for lean/Lean21SumBoundary.lean
 * (lean-21, opinion agi-lab #1721, leader permission
 * brainGAS #1702).
 *
 * Exhaustive over lists of length <= 4 with entries
 * 0..3 (341 lists), plus replicate/bound sweeps:
 *   - sum (append xs ys) == sum xs + sum ys;
 *   - sum (replicate n x) == n * x, zero replicates
 *     to zero;
 *   - every member <= sum, positive member forces
 *     positive sum;
 *   - sum == 0 iff every member is 0;
 *   - all members <= b implies sum <= len * b.
 * Finite checks only; the Lean file carries the proof.
 * Standard prior technique, Condition 8, no novelty or
 * AGI claim. No local build/test: CI is the judge. */
#include <stdio.h>
#include <stdlib.h>

#define MAXLEN 4
#define MAXVAL 3

static int checks;

static void fail(const char *what, int a, int b, int c, int d)
{
    fprintf(stderr, "sum-witness-lean21 FAIL %s %d %d %d %d\n",
            what, a, b, c, d);
    exit(1);
}

static int sum_of(const int *xs, int len)
{
    int i, total = 0;
    for (i = 0; i < len; i++)
        total += xs[i];
    return total;
}

static int member(int y, const int *xs, int len)
{
    int i;
    for (i = 0; i < len; i++)
        if (xs[i] == y)
            return 1;
    return 0;
}

/* Decode code in base (MAXVAL+1) into xs[0..len). */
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
    int i, r = 1;
    for (i = 0; i < exp; i++)
        r *= base;
    return r;
}

int main(void)
{
    int xs[MAXLEN], ys[MAXLEN], cat[2 * MAXLEN];
    int len, code, len2, code2, i, y, b, n, x, lists = 0;

    for (len = 0; len <= MAXLEN; len++) {
        for (code = 0; code < pow_int(MAXVAL + 1, len); code++) {
            int total, all_zero = 1;
            decode(code, len, xs);
            lists++;
            total = sum_of(xs, len);

            for (i = 0; i < len; i++) {
                if (xs[i] != 0)
                    all_zero = 0;
                checks++;
                if (xs[i] > total)
                    fail("member-le-sum", len, code, i, total);
                checks++;
                if (xs[i] > 0 && total <= 0)
                    fail("positive-member", len, code, i, total);
            }
            checks++;
            if ((total == 0) != all_zero)
                fail("zero-iff", len, code, total, all_zero);

            for (y = 0; y <= MAXVAL + 1; y++) {
                checks++;
                if (member(y, xs, len) && y > total)
                    fail("member-bound", len, code, y, total);
            }

            for (b = 0; b <= MAXVAL + 1; b++) {
                int bounded = 1;
                for (i = 0; i < len; i++)
                    if (xs[i] > b)
                        bounded = 0;
                checks++;
                if (bounded && total > len * b)
                    fail("len-mul-bound", len, code, b, total);
            }

            /* Append against every shorter second list. */
            for (len2 = 0; len2 <= MAXLEN - 1; len2++) {
                for (code2 = 0;
                     code2 < pow_int(MAXVAL + 1, len2); code2++) {
                    int cat_len = len + len2;
                    decode(code2, len2, ys);
                    for (i = 0; i < len; i++)
                        cat[i] = xs[i];
                    for (i = 0; i < len2; i++)
                        cat[len + i] = ys[i];
                    checks++;
                    if (sum_of(cat, cat_len) !=
                        total + sum_of(ys, len2))
                        fail("sum-append", len, code, len2, code2);
                }
            }
        }
    }

    for (n = 0; n <= 6; n++) {
        for (x = 0; x <= 5; x++) {
            int rep[6], total;
            for (i = 0; i < n; i++)
                rep[i] = x;
            total = sum_of(rep, n);
            checks++;
            if (total != n * x)
                fail("sum-replicate", n, x, total, n * x);
            checks++;
            if (x == 0 && total != 0)
                fail("sum-replicate-zero", n, x, total, 0);
        }
    }

    printf("sum-witness-lean21-ok lists=%d maxlen=%d "
           "maxval=%d checks=%d\n",
           lists, MAXLEN, MAXVAL, checks);
    return 0;
}
