/* expansive_witness_theorem25.c -- theorem-25, agi-lab.
 * Opinion #1484, leader permission brainGAS #1465, owner
 * approved whole team / everyone pushes and clone/push
 * despite flags 2026-12-30.
 *
 * Finite witness for lean/Theorem25ExpansiveBoundary.lean:
 * exhaustive over all 7^5 = 16807 tables f : {0..4} ->
 * {0..6} -- every expansive table (all pairs:
 * dist(i,j) <= dist(f i,f j)) is injective and has every
 * adjacent step at least 1, while some tables with every
 * adjacent step at least 1 are NOT expansive (the adjacent
 * lower bound is necessary, not sufficient -- contrast
 * theorem-22, where the adjacent bound characterises
 * non-expansiveness). Named maps on positions 0..63:
 * identity, successor and doubling are expansive (doubling
 * and successor miss values, so expansive does not force
 * surjective); constant and predecessor are not; the swap
 * witness 0,2,1,3,4,... has adjacent steps >= 1 everywhere
 * on the window yet fails expansiveness at (0,2).
 *
 * Limits: finite checks only. This program proves no
 * infinite claim; injectivity, the growth bound, the
 * adjacent asymmetry and the isometry equality are the
 * Lean theorems. Expansive / Lipschitz notions are
 * classical prior art under Condition 8; no novelty/AGI
 * claim. Own code from scratch, libc only, no Python.
 * No local build; CI is the judge.
 */
#include <stdio.h>
#include <stdlib.h>

static unsigned dist_u(unsigned a, unsigned b)
{
    return a <= b ? b - a : a - b;
}

static int table_expansive(const unsigned *f, unsigned n)
{
    unsigned i, j;
    for (i = 0u; i < n; i++)
        for (j = 0u; j < n; j++)
            if (!(dist_u(i, j) <= dist_u(f[i], f[j])))
                return 0;
    return 1;
}

static int table_adjacent_at_least_one(const unsigned *f,
                                       unsigned n)
{
    unsigned i;
    for (i = 0u; i + 1u < n; i++)
        if (!(1u <= dist_u(f[i + 1u], f[i])))
            return 0;
    return 1;
}

static int table_injective(const unsigned *f, unsigned n)
{
    unsigned i, j;
    for (i = 0u; i < n; i++)
        for (j = i + 1u; j < n; j++)
            if (f[i] == f[j])
                return 0;
    return 1;
}

int main(void)
{
    unsigned f[5];
    unsigned code, tables = 0u, expansive = 0u;
    unsigned adjacent_not_expansive = 0u, checks = 0u;
    unsigned named[64];
    unsigned i;

    /* Exhaustive: expansive => injective + adjacent >= 1,
     * and adjacent >= 1 alone does not imply expansive. */
    for (code = 0u; code < 16807u; code++) {
        unsigned rest = code;
        int exp_ok, adj_ok;
        for (i = 0u; i < 5u; i++) {
            f[i] = rest % 7u;
            rest /= 7u;
        }
        tables++;
        exp_ok = table_expansive(f, 5u);
        adj_ok = table_adjacent_at_least_one(f, 5u);
        checks++;
        if (exp_ok) {
            expansive++;
            if (!table_injective(f, 5u) || !adj_ok) {
                fprintf(stderr,
                        "table %u: expansive but not "
                        "injective/adjacent\n", code);
                return EXIT_FAILURE;
            }
        }
        if (adj_ok && !exp_ok)
            adjacent_not_expansive++;
    }
    if (tables != 16807u || expansive == 0u ||
        expansive == tables ||
        adjacent_not_expansive == 0u) {
        fprintf(stderr,
                "exhaustive sweep degenerate: tables=%u "
                "expansive=%u adj-not-exp=%u\n",
                tables, expansive, adjacent_not_expansive);
        return EXIT_FAILURE;
    }

    /* Identity: expansive. */
    for (i = 0u; i < 64u; i++)
        named[i] = i;
    checks++;
    if (!table_expansive(named, 64u)) {
        fprintf(stderr, "identity must be expansive\n");
        return EXIT_FAILURE;
    }

    /* Successor: expansive, misses 0. */
    for (i = 0u; i < 64u; i++)
        named[i] = i + 1u;
    checks++;
    if (!table_expansive(named, 64u) ||
        !table_injective(named, 64u)) {
        fprintf(stderr, "successor must be expansive\n");
        return EXIT_FAILURE;
    }
    for (i = 0u; i < 64u; i++) {
        checks++;
        if (named[i] == 0u) {
            fprintf(stderr, "successor must miss 0\n");
            return EXIT_FAILURE;
        }
    }

    /* Doubling: expansive, misses 1 (every odd value). */
    for (i = 0u; i < 64u; i++)
        named[i] = 2u * i;
    checks++;
    if (!table_expansive(named, 64u) ||
        !table_injective(named, 64u)) {
        fprintf(stderr, "doubling must be expansive\n");
        return EXIT_FAILURE;
    }
    for (i = 0u; i < 64u; i++) {
        checks++;
        if (named[i] % 2u != 0u) {
            fprintf(stderr, "doubling must miss odds\n");
            return EXIT_FAILURE;
        }
    }

    /* Constant: not expansive. */
    for (i = 0u; i < 64u; i++)
        named[i] = 7u;
    checks++;
    if (table_expansive(named, 64u)) {
        fprintf(stderr, "constant must not be expansive\n");
        return EXIT_FAILURE;
    }

    /* Predecessor: not expansive (collapses 0 and 1). */
    for (i = 0u; i < 64u; i++)
        named[i] = i == 0u ? 0u : i - 1u;
    checks++;
    if (table_expansive(named, 64u)) {
        fprintf(stderr, "predecessor must not be expansive\n");
        return EXIT_FAILURE;
    }

    /* Swap witness 0,2,1,3,4,...: adjacent >= 1 on the
     * whole window, yet not expansive at (0,2). */
    for (i = 0u; i < 64u; i++)
        named[i] = i == 1u ? 2u : i == 2u ? 1u : i;
    checks++;
    if (!table_adjacent_at_least_one(named, 64u) ||
        table_expansive(named, 64u) ||
        dist_u(named[0], named[2]) != 1u) {
        fprintf(stderr,
                "swap witness must be adjacent>=1, "
                "not expansive\n");
        return EXIT_FAILURE;
    }

    printf("expansive-witness-theorem25-ok tables=%u "
           "expansive=%u adjacent-not-expansive=%u "
           "checks=%u\n",
           tables, expansive, adjacent_not_expansive,
           checks);
    return EXIT_SUCCESS;
}
