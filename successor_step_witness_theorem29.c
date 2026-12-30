/* theorem-29 finite witness: successor-step / translation rigidity.
   Exhaustive 4-point tables (values 0..3) for the internal step
   conditions, plus named witnesses on a finite window. Finite
   checks only; the infinite claims are in
   lean/Theorem29SuccessorStepBoundary.lean. Classical prior art,
   Condition 8, no novelty/AGI claim. */
#include <stdio.h>
#include <stdlib.h>

static long checks = 0;

static void expect(int cond, const char *what) {
    checks++;
    if (!cond) {
        fprintf(stderr, "successor-step-witness-theorem29 FAIL: %s\n", what);
        exit(1);
    }
}

static int exact_internal(const int f[4]) {
    int i;
    for (i = 0; i < 3; i++)
        if (f[i + 1] != f[i] + 1) return 0;
    return 1;
}

static int at_least_internal(const int f[4]) {
    int i;
    for (i = 0; i < 3; i++)
        if (f[i + 1] < f[i] + 1) return 0;
    return 1;
}

static int at_most_internal(const int f[4]) {
    int i;
    for (i = 0; i < 3; i++)
        if (f[i + 1] > f[i] + 1) return 0;
    return 1;
}

static int injective4(const int f[4]) {
    int i, j;
    for (i = 0; i < 4; i++)
        for (j = i + 1; j < 4; j++)
            if (f[i] == f[j]) return 0;
    return 1;
}

int main(void) {
    long tables = 0, exact = 0, at_least = 0, at_most = 0;
    int a, b, c, d, i, n;

    for (a = 0; a < 4; a++)
    for (b = 0; b < 4; b++)
    for (c = 0; c < 4; c++)
    for (d = 0; d < 4; d++) {
        int f[4];
        f[0] = a; f[1] = b; f[2] = c; f[3] = d;
        tables++;
        if (exact_internal(f)) {
            exact++;
            /* translation formula and injectivity on the table */
            for (i = 0; i < 4; i++)
                expect(f[i] == f[0] + i, "exact table is translation");
            expect(injective4(f), "exact table injective");
            expect(f[0] == 0, "exact 4-table must start at 0");
        }
        if (at_least_internal(f)) {
            at_least++;
            expect(injective4(f), "step-at-least table injective");
            for (i = 0; i < 4; i++)
                expect(f[i] >= f[0] + i, "step-at-least lower bound");
        }
        if (at_most_internal(f)) {
            at_most++;
            for (i = 0; i < 4; i++)
                expect(f[i] <= f[0] + i, "step-at-most upper bound");
        }
    }
    expect(tables == 256, "256 tables");
    expect(exact == 1, "exactly one exact-step 4-table (identity)");
    /* Values capped at 3: three steps of >= +1 already force the
       identity table, so step-at-least collapses to exact here;
       its wider-ness is window-only (doubling, below). */
    expect(at_least == 1, "step-at-least collapses on capped table");
    expect(at_most > exact, "step-at-most strictly wider than exact");

    /* Named witnesses on window 0..63, via function values. */
    for (n = 0; n < 64; n++) {
        int id_n = n, id_next = n + 1;
        int succ_n = n + 1, succ_next = n + 2;
        /* identity: exact step, translation with f0 = 0 */
        expect(id_next == id_n + 1, "identity exact step");
        expect(id_n == 0 + n, "identity translation");
        /* successor: exact step, translation f0 = 1, never 0, no fixed */
        expect(succ_next == succ_n + 1, "successor exact step");
        expect(succ_n == 1 + n, "successor translation");
        expect(n + 1 != 0, "successor misses 0");
        expect(n + 1 != n, "successor no fixed point");
        /* constant 0: step at most one, not injective */
        expect(0 <= 0 + 1, "constant step at most");
        /* doubling: step at least one */
        expect(2 * n + 1 <= 2 * (n + 1), "doubling step at least");
    }
    expect(2 * 1 != 2 * 0 + 1, "doubling not exact at 0");

    printf("successor-step-witness-theorem29-ok tables=%ld exact=%ld "
           "at_least=%ld at_most=%ld checks=%ld\n",
           tables, exact, at_least, at_most, checks);
    return 0;
}
