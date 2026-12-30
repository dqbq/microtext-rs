/* theorem-24 finite witness: monotone + involution boundary.
 *
 * Opinion agi-lab #1473, leader permission brainGAS #1465;
 * owner approved whole team / everyone pushes and clone/push
 * despite flags 2026-12-30. Individual, batch forbidden.
 * No local build/test -- CI is the judge.
 *
 * Finite checks only (the proof is in
 * lean/Theorem24MonotoneInvolutionBoundary.lean):
 *  - exhaustive over all 4^4 = 256 maps on {0,1,2,3}: exactly
 *    one map is both monotone and involutive, and it is the
 *    identity; separately 35 maps are monotone and 10 are
 *    involutive, so each hypothesis alone admits many maps;
 *  - pair-swap on a window is involutive, not identity, and
 *    not monotone (0 <= 1 but swap(0) = 1 > 0 = swap(1));
 *  - successor on a window is monotone, not identity, and
 *    not involutive.
 * Elementary classical prior art, Condition 8, no novelty or
 * AGI claim. */
#include <stdio.h>

static int failures = 0;

static void expect(int cond, const char *what, long a, long b)
{
    if (!cond) {
        printf("FAIL %s (%ld, %ld)\n", what, a, b);
        failures++;
    }
}

static long pair_swap(long n)
{
    return (n % 2 == 0) ? n + 1 : n - 1;
}

int main(void)
{
    long checks = 0;
    long monotone_count = 0;
    long involutive_count = 0;
    long both_count = 0;

    /* Exhaustive: every map f : {0,1,2,3} -> {0,1,2,3}. */
    for (long code = 0; code < 256; code++) {
        long f[4];
        long rest = code;
        for (long i = 0; i < 4; i++) {
            f[i] = rest % 4;
            rest /= 4;
        }
        int monotone = 1;
        int involutive = 1;
        int identity = 1;
        for (long a = 0; a < 4; a++) {
            if (f[f[a]] != a)
                involutive = 0;
            if (f[a] != a)
                identity = 0;
            for (long b = 0; b < 4; b++) {
                if (a <= b && f[a] > f[b])
                    monotone = 0;
            }
        }
        monotone_count += monotone;
        involutive_count += involutive;
        if (monotone && involutive) {
            both_count++;
            expect(identity, "monotone+involutive is identity",
                   code, both_count);
            checks++;
        }
        if (identity) {
            expect(monotone && involutive,
                   "identity attains boundary", code, 0);
            checks++;
        }
    }
    expect(both_count == 1, "exactly one both", both_count, 1);
    expect(monotone_count == 35, "monotone maps on 4 points",
           monotone_count, 35);
    expect(involutive_count == 10, "involutions on 4 points",
           involutive_count, 10);
    checks += 3;

    /* Pair-swap: involution alone does not collapse. */
    for (long n = 0; n < 100; n++) {
        expect(pair_swap(pair_swap(n)) == n,
               "pair-swap involutive", n, pair_swap(n));
        checks++;
    }
    expect(pair_swap(0) == 1, "pair-swap moves 0",
           pair_swap(0), 1);
    expect(pair_swap(0) > pair_swap(1),
           "pair-swap not monotone at 0<=1",
           pair_swap(0), pair_swap(1));
    checks += 2;

    /* Successor: monotonicity alone does not collapse. */
    for (long a = 0; a < 100; a++) {
        for (long b = a; b < 100; b++) {
            expect(a + 1 <= b + 1, "succ monotone", a, b);
            checks++;
        }
        expect((a + 1) + 1 != a, "succ not involutive", a, a + 2);
        expect(a + 1 != a, "succ not identity", a, a + 1);
        checks += 2;
    }

    if (failures != 0) {
        printf("monotone_involution_witness_theorem24: "
               "%d failures\n", failures);
        return 1;
    }
    printf("monotone_involution_witness_theorem24: %ld checks ok "
           "(256 maps exhaustive: 35 monotone, 10 involutive, "
           "exactly 1 both = identity; pair-swap and succ "
           "sharpness)\n", checks);
    return 0;
}
