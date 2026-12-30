/* interval_touching_witness_theorem28.c -- theorem-28,
 * agi-lab. Opinion #1549, discussion #1555, leader permission
 * brainGAS #1540, owner approved whole team / everyone
 * pushes and clone/push despite flags 2026-12-30.
 *
 * Finite witness for
 * lean/Theorem28IntervalTouchingBoundary.lean, exhaustive
 * over small endpoints 0..8:
 *   - general criterion: for a <= b and d <= c, [a,b] and
 *     [d,c] have a common point iff d <= b and a <= c;
 *   - touching: for a <= b <= c, [a,b] and [b,c] share
 *     exactly one point, namely b;
 *   - one step past: [a,b] and [b+1,c] share no point;
 *   - one step of overlap: for a <= b and b+1 <= c,
 *     [a,b+1] and [b,c] share at least the two distinct
 *     points b and b+1;
 *   - half-open contrast: [a,b) and [b,c) share no point,
 *     and for b < c the seam b is in [b,c) and [a,b] but
 *     not in [a,b).
 *
 * Limits: finite checks only. This program proves no
 * infinite claim; the iff, uniqueness and threshold
 * statements over all of Nat are the Lean theorems.
 * Classical prior art under Condition 8; no novelty/AGI
 * claim. Own code from scratch, libc only, no Python. No
 * local build; CI is the judge.
 */
#include <stdio.h>
#include <stdlib.h>

#define N 9u

static int in_closed(unsigned a, unsigned b, unsigned x)
{
    return a <= x && x <= b;
}

static int in_half_open(unsigned a, unsigned b, unsigned x)
{
    return a <= x && x < b;
}

/* Common points of [a,b] and [d,c] inside 0..N-1. The
 * intervals used here lie inside that range, so no common
 * point can hide outside it. */
static unsigned common_closed(unsigned a, unsigned b,
                              unsigned d, unsigned c,
                              unsigned *only)
{
    unsigned x, count = 0u;
    for (x = 0u; x < N; x++) {
        if (in_closed(a, b, x) && in_closed(d, c, x)) {
            count++;
            *only = x;
        }
    }
    return count;
}

static unsigned common_half_open(unsigned a, unsigned b,
                                 unsigned d, unsigned c)
{
    unsigned x, count = 0u;
    for (x = 0u; x < N; x++) {
        if (in_half_open(a, b, x) && in_half_open(d, c, x))
            count++;
    }
    return count;
}

int main(void)
{
    unsigned a, b, c, d, only = 0u;
    unsigned checks = 0u, touching = 0u, criterion = 0u;

    /* General criterion, exhaustive over a <= b, d <= c. */
    for (a = 0u; a < N; a++)
        for (b = a; b < N; b++)
            for (d = 0u; d < N; d++)
                for (c = d; c < N; c++) {
                    unsigned meet =
                        common_closed(a, b, d, c, &only) > 0u;
                    unsigned predicted = (d <= b && a <= c);
                    checks++;
                    criterion++;
                    if (meet != predicted) {
                        fprintf(stderr,
                                "meet criterion wrong "
                                "a=%u b=%u d=%u c=%u\n",
                                a, b, d, c);
                        return EXIT_FAILURE;
                    }
                }

    /* Touching, one-past, overlap and half-open seam. */
    for (a = 0u; a < N; a++)
        for (b = a; b < N; b++)
            for (c = b; c < N; c++) {
                unsigned count =
                    common_closed(a, b, b, c, &only);
                checks++;
                touching++;
                if (count != 1u || only != b) {
                    fprintf(stderr,
                            "touching must share exactly "
                            "b: a=%u b=%u c=%u count=%u\n",
                            a, b, c, count);
                    return EXIT_FAILURE;
                }
                if (b + 1u < N) {
                    checks++;
                    if (common_closed(a, b, b + 1u, c,
                                      &only) != 0u) {
                        fprintf(stderr,
                                "one-past must be disjoint "
                                "a=%u b=%u c=%u\n", a, b, c);
                        return EXIT_FAILURE;
                    }
                }
                if (b + 1u <= c) {
                    checks++;
                    if (common_closed(a, b + 1u, b, c,
                                      &only) < 2u ||
                        !in_closed(a, b + 1u, b) ||
                        !in_closed(b, c, b) ||
                        !in_closed(a, b + 1u, b + 1u) ||
                        !in_closed(b, c, b + 1u)) {
                        fprintf(stderr,
                                "overlap must share b and "
                                "b+1: a=%u b=%u c=%u\n",
                                a, b, c);
                        return EXIT_FAILURE;
                    }
                }
                checks++;
                if (common_half_open(a, b, b, c) != 0u) {
                    fprintf(stderr,
                            "half-open touching must be "
                            "disjoint a=%u b=%u c=%u\n",
                            a, b, c);
                    return EXIT_FAILURE;
                }
                if (b < c) {
                    checks++;
                    if (!in_half_open(b, c, b) ||
                        in_half_open(a, b, b) ||
                        !in_closed(a, b, b)) {
                        fprintf(stderr,
                                "seam ownership wrong "
                                "a=%u b=%u c=%u\n", a, b, c);
                        return EXIT_FAILURE;
                    }
                }
            }

    printf("interval-touching-witness-theorem28-ok "
           "criterion=%u touching=%u checks=%u\n",
           criterion, touching, checks);
    return EXIT_SUCCESS;
}
