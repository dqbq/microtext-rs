/* antitone_witness_theorem18.c -- theorem-18, agi-lab.
 * Opinion #1365, refined #1371, leader permission #1355,
 * owner approved whole team / everyone pushes and clone/push
 * despite flags 2026-12-30.
 *
 * Finite witness for lean/Theorem18AntitoneBoundary.lean:
 * truncated reversal rev_seg(N, i) = N - i for i <= N, else 0,
 * is strictly decreasing on its segment, attains
 * rev_seg(N, i) + i = N there (the sharp finite bound), and
 * flattens at 0 past N; drop_one (1 at 0, 0 elsewhere) is
 * non-increasing on the checked range, not blind, and not
 * strictly decreasing (drop_one(1) = drop_one(2)).
 *
 * Limits: finite checks only (N <= 128, positions <= 256).
 * This program proves no infinite claim; the impossibility of
 * a globally strictly decreasing Nat -> Nat map and the
 * bounded / non-injective / non-surjective facts for
 * non-increasing maps are the Lean theorems. Antitone maps
 * are classical prior art under Condition 8; no novelty/AGI
 * claim. Own code from scratch, libc only, no Python.
 * No local build; CI is the judge.
 */
#include <stdio.h>

static unsigned rev_seg(unsigned n, unsigned i)
{
    return i <= n ? n - i : 0u;
}

static unsigned drop_one(unsigned i)
{
    return i == 0u ? 1u : 0u;
}

int main(void)
{
    unsigned checks = 0u;
    unsigned n, i, j;

    for (n = 0u; n <= 128u; n++) {
        for (i = 0u; i <= n; i++) {
            checks++;
            if (rev_seg(n, i) + i != n) {
                printf("FAIL sharp n=%u i=%u\n", n, i);
                return 1;
            }
            for (j = i + 1u; j <= n; j++) {
                checks++;
                if (!(rev_seg(n, j) < rev_seg(n, i))) {
                    printf("FAIL strict n=%u i=%u j=%u\n", n, i, j);
                    return 1;
                }
            }
        }
        checks++;
        if (rev_seg(n, n + 1u) != 0u || rev_seg(n, n + 2u) != 0u) {
            printf("FAIL flatten n=%u\n", n);
            return 1;
        }
    }

    checks++;
    if (drop_one(0u) != 1u || drop_one(1u) != 0u ||
        drop_one(1u) != drop_one(2u)) {
        printf("FAIL drop_one values\n");
        return 1;
    }
    for (i = 0u; i <= 256u; i++) {
        for (j = i; j <= 256u; j++) {
            checks++;
            if (!(drop_one(j) <= drop_one(i))) {
                printf("FAIL noninc i=%u j=%u\n", i, j);
                return 1;
            }
        }
    }

    printf("antitone_witness_theorem18: %u checks OK\n", checks);
    return 0;
}
