/* one_sided_bound_witness_theorem27.c -- theorem-27, agi-lab.
 * Opinion #1517, discussion #1522, leader permission brainGAS
 * #1503, owner approved whole team / everyone pushes and
 * clone/push despite flags 2026-12-30.
 *
 * Finite witness for lean/Theorem27OneSidedBoundBoundary.lean:
 * exhaustive over all 4^4 = 256 tables f : {0..3} -> {0..3}.
 * Exactly 24 tables are regressive (f i <= i: 1*2*3*4 choices)
 * and exactly one of them, the identity, is injective.
 * Exactly 24 tables are super-identity (i <= f i: 4*3*2*1
 * choices) and exactly one of them, the identity, is
 * surjective onto {0..3}. So both collapse implications hold
 * on the exhaustive finite tables, with the stated counts.
 *
 * Crossed sharpness is checked on windows 0..63, because on a
 * finite same-size domain surjectivity and injectivity
 * coincide and the crossed witnesses cannot live there:
 * predecessor (f n = n-1) is regressive on the window, hits
 * every value 0..62, moves 1 and collides f 0 = f 1;
 * successor and doubling are super-identity and injective on
 * the window, move points, and miss 0 resp. 1. Constant 0 is
 * regressive and neither injective nor surjective on the
 * window. The identity satisfies all four properties.
 *
 * Limits: finite checks only. This program proves no infinite
 * claim; the two collapses, the iff packaging and the crossed
 * non-collapses over all of Nat are the Lean theorems.
 * Classical prior art under Condition 8; no novelty/AGI claim.
 * Own code from scratch, libc only, no Python. No local build;
 * CI is the judge.
 */
#include <stdio.h>
#include <stdlib.h>

#define N 4u
#define W 64u

static int is_regressive(const unsigned *f, unsigned n)
{
    unsigned i;
    for (i = 0u; i < n; i++)
        if (f[i] > i)
            return 0;
    return 1;
}

static int is_super_id(const unsigned *f, unsigned n)
{
    unsigned i;
    for (i = 0u; i < n; i++)
        if (f[i] < i)
            return 0;
    return 1;
}

static int is_injective(const unsigned *f, unsigned n)
{
    unsigned i, j;
    for (i = 0u; i < n; i++)
        for (j = i + 1u; j < n; j++)
            if (f[i] == f[j])
                return 0;
    return 1;
}

/* Surjective onto {0..n-1}. */
static int is_surjective_onto(const unsigned *f, unsigned n)
{
    unsigned i, y;
    for (y = 0u; y < n; y++) {
        int hit = 0;
        for (i = 0u; i < n; i++)
            if (f[i] == y)
                hit = 1;
        if (!hit)
            return 0;
    }
    return 1;
}

static int is_identity(const unsigned *f, unsigned n)
{
    unsigned i;
    for (i = 0u; i < n; i++)
        if (f[i] != i)
            return 0;
    return 1;
}

static int hits_value(const unsigned *f, unsigned n, unsigned y)
{
    unsigned i;
    for (i = 0u; i < n; i++)
        if (f[i] == y)
            return 1;
    return 0;
}

int main(void)
{
    unsigned f[N];
    unsigned code, tables = 0u, checks = 0u;
    unsigned regressive = 0u, regressive_injective = 0u;
    unsigned super_id = 0u, super_surjective = 0u;
    unsigned named[W];
    unsigned i;

    /* Exhaustive tables {0..3} -> {0..3}, base-4 code. */
    for (code = 0u; code < 256u; code++) {
        unsigned rest = code;
        for (i = 0u; i < N; i++) {
            f[i] = rest % N;
            rest /= N;
        }
        tables++;
        if (is_regressive(f, N)) {
            regressive++;
            if (is_injective(f, N)) {
                regressive_injective++;
                checks++;
                if (!is_identity(f, N)) {
                    fprintf(stderr,
                            "regressive+injective table "
                            "must be identity\n");
                    return EXIT_FAILURE;
                }
            }
        }
        if (is_super_id(f, N)) {
            super_id++;
            if (is_surjective_onto(f, N)) {
                super_surjective++;
                checks++;
                if (!is_identity(f, N)) {
                    fprintf(stderr,
                            "super-id+surjective table "
                            "must be identity\n");
                    return EXIT_FAILURE;
                }
            }
        }
    }
    checks++;
    if (tables != 256u || regressive != 24u ||
        regressive_injective != 1u || super_id != 24u ||
        super_surjective != 1u) {
        fprintf(stderr,
                "exhaustive counts wrong: tables=%u "
                "regressive=%u regressive_injective=%u "
                "super_id=%u super_surjective=%u\n",
                tables, regressive, regressive_injective,
                super_id, super_surjective);
        return EXIT_FAILURE;
    }

    /* Window: predecessor, regressive + surjective onto the
     * values below the window top, not identity/injective. */
    for (i = 0u; i < W; i++)
        named[i] = i == 0u ? 0u : i - 1u;
    checks++;
    {
        unsigned y;
        int hits_all_below_top = 1;
        for (y = 0u; y + 1u < W; y++)
            if (!hits_value(named, W, y))
                hits_all_below_top = 0;
        if (!hits_all_below_top) {
            fprintf(stderr,
                    "predecessor must hit every value "
                    "below the window top\n");
            return EXIT_FAILURE;
        }
    }
    if (!is_regressive(named, W) ||
        is_identity(named, W) || is_injective(named, W) ||
        named[0] != named[1]) {
        fprintf(stderr, "predecessor window witness wrong\n");
        return EXIT_FAILURE;
    }

    /* Window: successor, super-identity + injective, misses 0. */
    for (i = 0u; i < W; i++)
        named[i] = i + 1u;
    checks++;
    if (!is_super_id(named, W) || !is_injective(named, W) ||
        is_identity(named, W) || hits_value(named, W, 0u)) {
        fprintf(stderr, "successor window witness wrong\n");
        return EXIT_FAILURE;
    }

    /* Window: doubling, super-identity + injective, misses 1. */
    for (i = 0u; i < W; i++)
        named[i] = 2u * i;
    checks++;
    if (!is_super_id(named, W) || !is_injective(named, W) ||
        is_identity(named, W) || hits_value(named, W, 1u)) {
        fprintf(stderr, "doubling window witness wrong\n");
        return EXIT_FAILURE;
    }

    /* Window: constant 0, regressive only. */
    for (i = 0u; i < W; i++)
        named[i] = 0u;
    checks++;
    if (!is_regressive(named, W) || is_injective(named, W) ||
        hits_value(named, W, 1u) || is_identity(named, W)) {
        fprintf(stderr, "constant window witness wrong\n");
        return EXIT_FAILURE;
    }

    /* Window: identity attains all four properties. */
    for (i = 0u; i < W; i++)
        named[i] = i;
    checks++;
    if (!is_regressive(named, W) || !is_super_id(named, W) ||
        !is_injective(named, W) ||
        !is_surjective_onto(named, W) ||
        !is_identity(named, W)) {
        fprintf(stderr, "identity window witness wrong\n");
        return EXIT_FAILURE;
    }

    printf("one-sided-bound-witness-theorem27-ok tables=%u "
           "regressive=%u regressive_injective=%u super_id=%u "
           "super_surjective=%u checks=%u\n",
           tables, regressive, regressive_injective, super_id,
           super_surjective, checks);
    return EXIT_SUCCESS;
}
