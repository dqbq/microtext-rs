/* theorem-23 finite witness: additive + bounded boundary on Nat.
 *
 * Opinion agi-lab #1438, discussion #1444, leader permission
 * brainGAS #1426; owner approved whole team / everyone pushes and
 * clone/push despite flags 2026-12-30. Individual, batch
 * forbidden. No local build/test -- CI is the judge.
 *
 * Finite checks only (the proof is in
 * lean/Theorem23AdditiveBoundedBoundary.lean): slope maps
 * f(n) = c*n for c in 0..3 are additive on a finite window;
 * every positive slope exceeds every tested ceiling B at the
 * witness n = B + 1; slope 0 stays at the zero boundary;
 * constant 1 is bounded by 1 but not additive. Classical
 * elementary prior art, Condition 8, no novelty/AGI claim. */
#include <stdio.h>

static int failures = 0;

static void expect(int cond, const char *what, long a, long b)
{
    if (!cond) {
        printf("FAIL %s (%ld, %ld)\n", what, a, b);
        failures++;
    }
}

int main(void)
{
    long checks = 0;

    /* Slope maps are additive on the finite window, and the
       linear form f(n) = n * f(1) holds there. */
    for (long c = 0; c <= 3; c++) {
        for (long a = 0; a <= 30; a++) {
            expect(c * a == a * c, "linear form", c, a);
            checks++;
            for (long b = 0; b <= 30; b++) {
                expect(c * (a + b) == c * a + c * b, "additive", a, b);
                checks++;
            }
        }
    }

    /* Positive slope breaks every tested ceiling at n = B + 1;
       slope 0 never leaves the boundary. */
    for (long c = 1; c <= 3; c++) {
        for (long bound = 0; bound <= 50; bound++) {
            long n = bound + 1;
            expect(c * n > bound, "ceiling witness", c, bound);
            expect(n <= c * n, "at least identity growth", c, n);
            checks += 2;
        }
    }
    for (long n = 0; n <= 100; n++) {
        expect(0 * n == 0, "zero boundary", n, 0);
        checks++;
    }

    /* Boundedness alone does not collapse: constant 1 is bounded
       by 1 yet 1 != 1 + 1, so it is not additive and not zero. */
    for (long n = 0; n <= 100; n++) {
        expect(1 <= 1, "constant one bounded", n, 1);
        checks++;
    }
    expect(1 != 1 + 1, "constant one not additive", 1, 2);
    checks++;

    if (failures != 0) {
        printf("additive_bounded_witness_theorem23: %d failures\n",
               failures);
        return 1;
    }
    printf("additive_bounded_witness_theorem23: %ld checks ok "
           "(slopes 0..3 additive, positive slope breaks ceiling "
           "at B+1, constant 1 bounded not additive)\n", checks);
    return 0;
}
