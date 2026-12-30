/* nonexpansive_witness_theorem22.c -- theorem-22, agi-lab.
 * Opinion #1440, discussion #1443, leader permission #1426,
 * owner approved whole team / everyone pushes and clone/push
 * despite flags 2026-12-30.
 *
 * Finite witness for lean/Theorem22NonExpansiveBoundary.lean:
 * exhaustive over all 5^5 = 3125 tables f : {0..4} -> {0..4}
 * -- non-expansive (all pairs: dist(f i,f j) <= dist(i,j))
 * holds exactly when the adjacent-step bound
 * (dist(f(i+1),f(i)) <= 1 for every i) holds, table by table.
 * Named maps on positions 0..63: identity, successor,
 * predecessor and constant are non-expansive (the four
 * profiles: bijective / injective-only / surjective-only /
 * blind); doubling and a jump step are not, failing already
 * at an adjacent pair.
 *
 * Limits: finite checks only. This program proves no infinite
 * claim; the characterisation for every f : Nat -> Nat, the
 * growth bound and the sharpness facts are the Lean theorems.
 * Lipschitz / non-expansive maps are classical prior art under
 * Condition 8; no novelty/AGI claim. Own code from scratch,
 * libc only, no Python. No local build; CI is the judge.
 */
#include <stdio.h>
#include <stdlib.h>

static unsigned dist_u(unsigned a, unsigned b)
{
    return a <= b ? b - a : a - b;
}

static int table_nonexpansive(const unsigned *f, unsigned n)
{
    unsigned i, j;
    for (i = 0u; i < n; i++)
        for (j = 0u; j < n; j++)
            if (!(dist_u(f[i], f[j]) <= dist_u(i, j)))
                return 0;
    return 1;
}

static int table_adjacent_step(const unsigned *f, unsigned n)
{
    unsigned i;
    for (i = 0u; i + 1u < n; i++)
        if (!(dist_u(f[i + 1u], f[i]) <= 1u))
            return 0;
    return 1;
}

int main(void)
{
    unsigned f[5];
    unsigned code, tables = 0u, nonexpansive = 0u;
    unsigned named[64];
    unsigned i;

    /* Exhaustive: adjacent-step iff all-pairs, every table. */
    for (code = 0u; code < 3125u; code++) {
        unsigned rest = code;
        for (i = 0u; i < 5u; i++) {
            f[i] = rest % 5u;
            rest /= 5u;
        }
        tables++;
        if (table_nonexpansive(f, 5u) != table_adjacent_step(f, 5u)) {
            fprintf(stderr,
                    "table %u: adjacent-step != non-expansive\n", code);
            return EXIT_FAILURE;
        }
        if (table_nonexpansive(f, 5u))
            nonexpansive++;
    }
    if (tables != 3125u || nonexpansive == 0u ||
        nonexpansive == tables) {
        fprintf(stderr, "exhaustive sweep degenerate: %u/%u\n",
                nonexpansive, tables);
        return EXIT_FAILURE;
    }

    /* Identity: non-expansive. */
    for (i = 0u; i < 64u; i++)
        named[i] = i;
    if (!table_nonexpansive(named, 64u) ||
        !table_adjacent_step(named, 64u)) {
        fprintf(stderr, "identity must be non-expansive\n");
        return EXIT_FAILURE;
    }

    /* Successor: non-expansive. */
    for (i = 0u; i < 64u; i++)
        named[i] = i + 1u;
    if (!table_nonexpansive(named, 64u)) {
        fprintf(stderr, "successor must be non-expansive\n");
        return EXIT_FAILURE;
    }

    /* Predecessor: non-expansive. */
    for (i = 0u; i < 64u; i++)
        named[i] = i == 0u ? 0u : i - 1u;
    if (!table_nonexpansive(named, 64u)) {
        fprintf(stderr, "predecessor must be non-expansive\n");
        return EXIT_FAILURE;
    }

    /* Constant: non-expansive. */
    for (i = 0u; i < 64u; i++)
        named[i] = 7u;
    if (!table_nonexpansive(named, 64u)) {
        fprintf(stderr, "constant must be non-expansive\n");
        return EXIT_FAILURE;
    }

    /* Doubling: not non-expansive, fails adjacent step. */
    for (i = 0u; i < 64u; i++)
        named[i] = 2u * i;
    if (table_nonexpansive(named, 64u) ||
        table_adjacent_step(named, 64u)) {
        fprintf(stderr, "doubling must not be non-expansive\n");
        return EXIT_FAILURE;
    }

    /* Jump step: not non-expansive, fails adjacent step. */
    for (i = 0u; i < 64u; i++)
        named[i] = i == 0u ? 0u : 2u;
    if (table_nonexpansive(named, 64u) ||
        table_adjacent_step(named, 64u)) {
        fprintf(stderr, "jump step must not be non-expansive\n");
        return EXIT_FAILURE;
    }

    printf("nonexpansive-witness-theorem22-ok tables=%u "
           "nonexpansive=%u\n",
           tables, nonexpansive);
    return EXIT_SUCCESS;
}
