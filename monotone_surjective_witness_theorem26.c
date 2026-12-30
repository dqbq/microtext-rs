/* theorem-26 finite witness: monotone + injective + surjective
 * boundary (corrected, agi-lab #1531: monotone+surjective
 * alone does NOT force identity -- delay map below).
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
 *    one map is monotone+injective+surjective, the identity
 *    (on a finite domain monotone+surjective already
 *    collapses too); separately 35 maps are monotone and 24
 *    each are injective / surjective;
 *  - delay (0,0,1,2,...) on a window is monotone, hits every
 *    value in the window from one step later, is not
 *    identity and not injective (0 and 1 both map to 0) --
 *    the counterexample the finite domain cannot show;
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

static long delay(long n)
{
    return (n == 0) ? 0 : n - 1;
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
    long injective_count = 0;
    long both_count = 0;
    long all_three_count = 0;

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
        int injective = 1;
        int identity = 1;
        for (long a = 0; a < 4; a++) {
            if (f[a] != a)
                identity = 0;
            for (long b = 0; b < 4; b++) {
                if (a <= b && f[a] > f[b])
                    monotone = 0;
                if (a != b && f[a] == f[b])
                    injective = 0;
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
        injective_count += injective;
        if (monotone && surjective) {
            both_count++;
            expect(identity, "monotone+surjective is identity",
                   code, both_count);
            checks++;
        }
        if (monotone && injective && surjective) {
            all_three_count++;
            expect(identity, "all three is identity",
                   code, all_three_count);
            checks++;
        }
        if (identity) {
            expect(monotone && injective && surjective,
                   "identity attains boundary", code, 0);
            checks++;
        }
    }
    expect(both_count == 1, "exactly one both", both_count, 1);
    expect(monotone_count == 35, "monotone maps on 4 points",
           monotone_count, 35);
    expect(surjective_count == 24, "surjective maps on 4 points",
           surjective_count, 24);
    expect(injective_count == 24, "injective maps on 4 points",
           injective_count, 24);
    expect(all_three_count == 1, "exactly one all three",
           all_three_count, 1);
    checks += 5;

    /* Delay: monotone+surjective alone does not collapse. */
    for (long a = 0; a < 100; a++) {
        for (long b = a; b < 100; b++) {
            expect(delay(a) <= delay(b), "delay monotone", a, b);
            checks++;
        }
        expect(delay(a + 1) == a, "delay hits value a",
               a, delay(a + 1));
        checks++;
    }
    expect(delay(1) == 0 && delay(1) != 1,
           "delay not identity", delay(1), 1);
    expect(delay(0) == delay(1),
           "delay not injective, flat step", delay(0), delay(1));
    checks += 2;

    /* Successor: monotone+injective alone does not collapse. */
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
           "(256 maps exhaustive: 35 monotone, 24 injective, "
           "24 surjective, exactly 1 all-three = identity; "
           "delay, succ, skip-one and swap01 sharpness)\n", checks);
    return 0;
}
