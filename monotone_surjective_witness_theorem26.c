/* theorem-26 finite witness: monotone + surjective boundary.
 *
 * Opinion agi-lab #1515, discussion #1520, leader permission
 * brainGAS #1503; owner approved whole team / everyone
 * pushes and clone/push despite flags 2026-12-30.
 * Individual, batch forbidden. No local build/test -- CI is
 * the judge.
 *
 * Finite checks only (the proof is in
 * lean/Theorem26MonotoneSurjectiveBoundary.lean):
 *  - exhaustive over all 4^4 = 256 maps on {0,1,2,3}: exactly
 *    one map is both monotone and surjective, and it is the
 *    identity; separately 35 maps are monotone and 24 are
 *    surjective, so each hypothesis alone admits many maps;
 *  - successor on a window is monotone, not identity, and
 *    misses 0 (not surjective);
 *  - skip-one (0,2,3,4,...) on a window is monotone and
 *    misses 1 -- the gap the proof forbids;
 *  - swap-0-1 on a window is its own inverse (hence hits
 *    every value in the window), not identity, and not
 *    monotone (0 <= 1 but swap(0) = 1 > 0 = swap(1)).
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

static long skip_one(long n)
{
    return (n == 0) ? 0 : n + 1;
}

static long swap01(long n)
{
    if (n == 0)
        return 1;
    if (n == 1)
        return 0;
    return n;
}

int main(void)
{
    long checks = 0;
    long monotone_count = 0;
    long surjective_count = 0;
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
        int surjective = 1;
        int identity = 1;
        for (long a = 0; a < 4; a++) {
            if (f[a] != a)
                identity = 0;
            for (long b = 0; b < 4; b++) {
                if (a <= b && f[a] > f[b])
                    monotone = 0;
            }
        }
        for (long y = 0; y < 4; y++) {
            int hit = 0;
            for (long x = 0; x < 4; x++) {
                if (f[x] == y)
                    hit = 1;
            }
            if (!hit)
                surjective = 0;
        }
        monotone_count += monotone;
        surjective_count += surjective;
        if (monotone && surjective) {
            both_count++;
            expect(identity, "monotone+surjective is identity",
                   code, both_count);
            checks++;
        }
        if (identity) {
            expect(monotone && surjective,
                   "identity attains boundary", code, 0);
            checks++;
        }
    }
    expect(both_count == 1, "exactly one both", both_count, 1);
    expect(monotone_count == 35, "monotone maps on 4 points",
           monotone_count, 35);
    expect(surjective_count == 24, "surjective maps on 4 points",
           surjective_count, 24);
    checks += 3;

    /* Successor: monotonicity alone does not collapse. */
    for (long a = 0; a < 100; a++) {
        for (long b = a; b < 100; b++) {
            expect(a + 1 <= b + 1, "succ monotone", a, b);
            checks++;
        }
        expect(a + 1 != 0, "succ misses 0", a, a + 1);
        expect(a + 1 != a, "succ not identity", a, a + 1);
        checks += 2;
    }

    /* Skip-one: monotone, but the value 1 is a gap. */
    for (long a = 0; a < 100; a++) {
        for (long b = a; b < 100; b++) {
            expect(skip_one(a) <= skip_one(b),
                   "skip-one monotone", a, b);
            checks++;
        }
        expect(skip_one(a) != 1, "skip-one misses 1",
               a, skip_one(a));
        checks++;
    }
    expect(skip_one(0) == 0 && skip_one(1) == 2,
           "skip-one jumps over 1", skip_one(0), skip_one(1));
    checks++;

    /* Swap-0-1: surjectivity alone does not collapse. */
    for (long n = 0; n < 100; n++) {
        expect(swap01(swap01(n)) == n,
               "swap01 own inverse, hits window", n, swap01(n));
        checks++;
    }
    expect(swap01(0) == 1, "swap01 moves 0", swap01(0), 1);
    expect(swap01(0) > swap01(1),
           "swap01 not monotone at 0<=1",
           swap01(0), swap01(1));
    checks += 2;

    if (failures != 0) {
        printf("monotone_surjective_witness_theorem26: "
               "%d failures\n", failures);
        return 1;
    }
    printf("monotone_surjective_witness_theorem26: %ld checks ok "
           "(256 maps exhaustive: 35 monotone, 24 surjective, "
           "exactly 1 both = identity; succ, skip-one and "
           "swap01 sharpness)\n", checks);
    return 0;
}
