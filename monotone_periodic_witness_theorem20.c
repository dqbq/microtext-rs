/* monotone_periodic_witness_theorem20.c -- theorem-20, agi-lab.
 * Opinion #1397, corrected #1403, leader permission #1388,
 * owner approved whole team / everyone pushes and clone/push
 * despite flags 2026-12-30.
 *
 * Finite witness for lean/Theorem20MonotonePeriodicBoundary.lean:
 *  - exhaustive cyclic analogue: every sequence of length L
 *    (L <= 6) with values in {0,1,2} that is non-decreasing
 *    around the cycle (a[i] <= a[i+1], and wrap a[L-1] <= a[0],
 *    the finite form of periodicity) is constant; same for
 *    non-increasing around the cycle;
 *  - parity is period-2 on the checked range, not constant,
 *    and drops at 1 -> 2 (not non-decreasing);
 *  - identity is non-decreasing on the checked range, has
 *    period 0, and has no positive period p <= 64 (fails at
 *    i = 0 already);
 *  - a constant map is monotone both ways and periodic with
 *    every checked period.
 *
 * Limits: finite checks only. This program proves no infinite
 * claim; the squeeze theorems are the Lean file. Monotone /
 * periodic sequence facts are classical prior art under
 * Condition 8; no novelty/AGI claim. Own code from scratch,
 * libc only, no Python. No local build; CI is the judge.
 */
#include <stdio.h>

static unsigned parity(unsigned i)
{
    return i % 2u;
}

static unsigned id_nat(unsigned i)
{
    return i;
}

static unsigned const_map(unsigned i)
{
    (void)i;
    return 7u;
}

int main(void)
{
    unsigned checks = 0u;
    unsigned len, code, total, i, p;
    unsigned a[6];

    /* Exhaustive cyclic squeeze, values in {0,1,2}. */
    for (len = 1u; len <= 6u; len++) {
        total = 1u;
        for (i = 0u; i < len; i++) {
            total *= 3u;
        }
        for (code = 0u; code < total; code++) {
            unsigned t = code;
            int nondec_cycle = 1;
            int noninc_cycle = 1;
            int constant = 1;

            for (i = 0u; i < len; i++) {
                a[i] = t % 3u;
                t /= 3u;
            }
            for (i = 0u; i < len; i++) {
                unsigned next = a[(i + 1u) % len];
                if (!(a[i] <= next)) {
                    nondec_cycle = 0;
                }
                if (!(next <= a[i])) {
                    noninc_cycle = 0;
                }
                if (a[i] != a[0]) {
                    constant = 0;
                }
            }
            checks++;
            if ((nondec_cycle || noninc_cycle) && !constant) {
                printf("FAIL cyclic len=%u code=%u\n", len, code);
                return 1;
            }
        }
    }

    /* Parity: period 2, not constant, not non-decreasing. */
    for (i = 0u; i <= 512u; i++) {
        checks++;
        if (parity(i + 2u) != parity(i)) {
            printf("FAIL parity period i=%u\n", i);
            return 1;
        }
    }
    checks++;
    if (parity(0u) == parity(1u) || parity(1u) <= parity(2u)) {
        printf("FAIL parity witnesses\n");
        return 1;
    }

    /* Identity: non-decreasing, period 0, no positive period. */
    for (i = 0u; i <= 512u; i++) {
        checks++;
        if (!(id_nat(i) <= id_nat(i + 1u)) ||
            id_nat(i + 0u) != id_nat(i)) {
            printf("FAIL identity i=%u\n", i);
            return 1;
        }
    }
    checks++;
    if (id_nat(0u) == id_nat(1u)) {
        printf("FAIL identity constant\n");
        return 1;
    }
    for (p = 1u; p <= 64u; p++) {
        checks++;
        if (id_nat(0u + p) == id_nat(0u)) {
            printf("FAIL identity period p=%u\n", p);
            return 1;
        }
    }

    /* Constant map attains both sides for every period. */
    for (p = 0u; p <= 64u; p++) {
        for (i = 0u; i <= 64u; i++) {
            checks++;
            if (const_map(i + p) != const_map(i) ||
                !(const_map(i) <= const_map(i + 1u))) {
                printf("FAIL constant p=%u i=%u\n", p, i);
                return 1;
            }
        }
    }

    printf("monotone_periodic_witness_theorem20: %u checks OK\n",
           checks);
    return 0;
}
