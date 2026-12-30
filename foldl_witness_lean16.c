/* foldl_witness_lean16.c -- lean-16, agi-lab.
 * Opinion #1429, leader permission #1426, owner approved
 * whole team / everyone pushes and clone/push despite
 * flags 2026-12-30.
 *
 * Finite witness for lean/Lean16FoldlBoundary.lean:
 * exhaustive over all arrays of length <= 5 over
 * {0,1,2,3} -- the iterative accumulator fold with (+)
 * from starting accumulators 0, 1, 7 equals acc + sum,
 * and the digit-step fold (acc * 10 + x) splits at every
 * split point: folding the whole array equals resuming
 * from the intermediate accumulator on the remainder.
 * Named witnesses: [1,2], [2,1], [3] all fold (+) to 3
 * (collapse), the digit step separates [1,2]=12 from
 * [2,1]=21, and (+) vs "add one, ignore entry" agree on
 * the empty array yet differ on [0].
 *
 * Limits: finite checks only. This program proves no
 * infinite claim; the generalised accumulator invariant,
 * append split, collapse and empty-input facts for all
 * lists are the Lean theorems. Folding / accumulation is
 * a standard prior technique under Condition 8; no
 * novelty/AGI claim. Own code from scratch, libc only,
 * no Python. No local build; CI is the judge.
 */
#include <stdio.h>
#include <stdlib.h>

typedef unsigned (*step_fn)(unsigned acc, unsigned x);

static unsigned step_add(unsigned acc, unsigned x)
{
    return acc + x;
}

static unsigned step_digit(unsigned acc, unsigned x)
{
    return acc * 10u + x;
}

static unsigned step_inc(unsigned acc, unsigned x)
{
    (void)x;
    return acc + 1u;
}

/* Own left fold over xs[0..n), accumulator threaded
 * left to right -- the C mirror of lean16Foldl. */
static unsigned foldl(step_fn f, unsigned acc,
                      const unsigned *xs, unsigned n)
{
    unsigned i;
    for (i = 0u; i < n; i++)
        acc = f(acc, xs[i]);
    return acc;
}

static unsigned sum_xs(const unsigned *xs, unsigned n)
{
    unsigned i, s = 0u;
    for (i = 0u; i < n; i++)
        s += xs[i];
    return s;
}

static void fail(const char *what)
{
    fprintf(stderr, "foldl-witness-lean16 FAIL: %s\n", what);
    exit(1);
}

int main(void)
{
    static const unsigned accs[] = {0u, 1u, 7u};
    unsigned xs[5];
    unsigned len, code, total, i, a, split;
    unsigned checked = 0u;

    /* Exhaustive: every array length <= 5 over {0,1,2,3}. */
    for (len = 0u; len <= 5u; len++) {
        total = 1u;
        for (i = 0u; i < len; i++)
            total *= 4u;
        for (code = 0u; code < total; code++) {
            unsigned c = code;
            for (i = 0u; i < len; i++) {
                xs[i] = c % 4u;
                c /= 4u;
            }
            for (a = 0u; a < 3u; a++) {
                if (foldl(step_add, accs[a], xs, len) !=
                    accs[a] + sum_xs(xs, len))
                    fail("accumulator invariant");
            }
            /* Append split at every split point, digit
             * step (order-sensitive, so a wrong resume
             * accumulator would show). */
            for (split = 0u; split <= len; split++) {
                unsigned whole =
                    foldl(step_digit, 0u, xs, len);
                unsigned resumed = foldl(
                    step_digit,
                    foldl(step_digit, 0u, xs, split),
                    xs + split, len - split);
                if (whole != resumed)
                    fail("append split");
            }
            checked++;
        }
    }

    /* Collapse under (+): count/order/entries lost. */
    {
        static const unsigned a12[] = {1u, 2u};
        static const unsigned a21[] = {2u, 1u};
        static const unsigned a3[] = {3u};
        static const unsigned a0[] = {0u};
        if (foldl(step_add, 0u, a12, 2u) != 3u ||
            foldl(step_add, 0u, a21, 2u) != 3u ||
            foldl(step_add, 0u, a3, 1u) != 3u)
            fail("collapse witnesses");
        /* Digit step separates what (+) collapsed. */
        if (foldl(step_digit, 0u, a12, 2u) != 12u ||
            foldl(step_digit, 0u, a21, 2u) != 21u)
            fail("digit separation");
        /* Empty certifies nothing about the step. */
        for (a = 0u; a < 3u; a++) {
            if (foldl(step_add, accs[a], a0, 0u) !=
                foldl(step_inc, accs[a], a0, 0u))
                fail("empty agreement");
        }
        if (foldl(step_add, 0u, a0, 1u) ==
            foldl(step_inc, 0u, a0, 1u))
            fail("empty-input steps must differ on [0]");
    }

    printf("foldl-witness-lean16-ok arrays=%u\n", checked);
    return 0;
}
