/* contraction_witness_theorem21.c -- theorem-21, agi-lab.
 * Opinion #1398, corrected #1405, leader permission #1388,
 * owner approved whole team / everyone pushes and clone/push
 * despite flags 2026-12-30.
 *
 * Finite witness for lean/Theorem21ContractionBoundary.lean:
 * exhaustive over all 3^4 tables f : {0,1,2,3} -> {0,1,2} --
 * strict contraction (distinct inputs move strictly closer)
 * holds exactly for the 3 constant tables, and adjacent
 * collapse f(i+1) = f(i) holds for exactly the same tables.
 * Named maps on positions 0..63: constant is strict, identity
 * is non-expansive but not strict, halving is non-expansive
 * but not strict (positions 3,4 stay distance 1 apart),
 * doubling is not even non-expansive.
 *
 * Limits: finite checks only. This program proves no infinite
 * claim; the collapse of every strict contraction Nat -> Nat
 * to a constant, its unique fixed point, and the sharpness
 * facts are the Lean theorems. Contraction / Banach and
 * discrete-metric ideas are classical prior art under
 * Condition 8; no novelty/AGI claim. Own code from scratch,
 * libc only, no Python. No local build; CI is the judge.
 */
#include <stdio.h>
#include <stdlib.h>

static unsigned dist_u(unsigned a, unsigned b)
{
    return a <= b ? b - a : a - b;
}

static int table_strict(const unsigned *f, unsigned n)
{
    unsigned i, j;
    for (i = 0u; i < n; i++)
        for (j = 0u; j < n; j++)
            if (i != j && !(dist_u(f[i], f[j]) < dist_u(i, j)))
                return 0;
    return 1;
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

static int table_adjacent_collapse(const unsigned *f, unsigned n)
{
    unsigned i;
    for (i = 0u; i + 1u < n; i++)
        if (f[i + 1u] != f[i])
            return 0;
    return 1;
}

static int table_constant(const unsigned *f, unsigned n)
{
    unsigned i;
    for (i = 0u; i < n; i++)
        if (f[i] != f[0])
            return 0;
    return 1;
}

int main(void)
{
    unsigned checks = 0u;
    unsigned code, i;
    unsigned strict_count = 0u;

    /* Exhaustive: all 81 tables {0,1,2,3} -> {0,1,2}. */
    for (code = 0u; code < 81u; code++) {
        unsigned f[4];
        unsigned rest = code;
        for (i = 0u; i < 4u; i++) {
            f[i] = rest % 3u;
            rest /= 3u;
        }
        if (table_strict(f, 4u) != table_constant(f, 4u)) {
            fprintf(stderr, "strict != constant at table %u\n", code);
            return EXIT_FAILURE;
        }
        if (table_adjacent_collapse(f, 4u) != table_constant(f, 4u)) {
            fprintf(stderr, "adjacent != constant at table %u\n", code);
            return EXIT_FAILURE;
        }
        strict_count += (unsigned)table_strict(f, 4u);
        checks += 2u;
    }
    if (strict_count != 3u) {
        fprintf(stderr, "expected 3 strict tables, got %u\n",
                strict_count);
        return EXIT_FAILURE;
    }
    checks++;

    /* Named maps on positions 0..63. */
    {
        unsigned constant_f[64], identity_f[64], halving_f[64],
            doubling_f[64];
        for (i = 0u; i < 64u; i++) {
            constant_f[i] = 7u;
            identity_f[i] = i;
            halving_f[i] = i / 2u;
            doubling_f[i] = 2u * i;
        }
        if (!table_strict(constant_f, 64u) ||
            !table_nonexpansive(constant_f, 64u)) {
            fprintf(stderr, "constant map must be strict\n");
            return EXIT_FAILURE;
        }
        if (!table_nonexpansive(identity_f, 64u) ||
            table_strict(identity_f, 64u)) {
            fprintf(stderr, "identity: non-expansive, not strict\n");
            return EXIT_FAILURE;
        }
        if (!table_nonexpansive(halving_f, 64u) ||
            table_strict(halving_f, 64u)) {
            fprintf(stderr, "halving: non-expansive, not strict\n");
            return EXIT_FAILURE;
        }
        if (table_nonexpansive(doubling_f, 64u)) {
            fprintf(stderr, "doubling must expand\n");
            return EXIT_FAILURE;
        }
        checks += 4u;
    }

    printf("contraction_witness_theorem21: %u checks ok "
           "(81 tables exhaustive, 3 strict = constants)\n", checks);
    return EXIT_SUCCESS;
}
