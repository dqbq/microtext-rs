/* harness.c -- c-eng-03 falsification harness (individual work).
 *
 * Spec: agi-lab #138/#139, negative-control rule from c-eng-02 #116.
 * Owner #151 asked for real code, not spec only; this is that code.
 *
 * What it checks, on synthetic sequences with known construction:
 *   Anchored difference at offset k:  d[t] = y[t] - x[t - k].
 *   If exactly one offset is active (y[t] = x[t - k] + c), every d[t]
 *   equals the same constant c. If a second offset also contributes,
 *   d[t] varies and constancy must be reported as violated.
 *
 * Cases:
 *   (a) single active offset (k=1 and k=3): constancy must PASS.
 *   (b) two active offsets: constancy must be DETECTED as violated.
 *   (c) shuffled-label negative control: constancy must FAIL. If the
 *       control passes, the harness itself is INVALID and exits nonzero
 *       -- a control that cannot fail proves nothing.
 *
 * Reporting: (kappa, debt, state_bits) are printed as three separate
 * numbers, never merged into one score, so a good kappa cannot hide
 * debt. kappa = 2*|P| (accounting convention: two anchored reads per
 * active offset slot). debt = max |d[t] - d[first]|, the measured
 * deviation from constancy (0 exactly when constant). state_bits is
 * the per-case boundary/partition bit count, reported apart.
 *
 * Deterministic: fixed integer data in this file, exact integer
 * arithmetic, no RNG, no input files, libc only. Exit status is
 * nonzero if any check fails. Synthetic only: this proves the
 * harness logic, it makes no model or operator claim.
 */
#include <stdio.h>
#include <stdlib.h>

#define N 12

/* Fixed synthetic source sequence (deterministic, in code). */
static const long X[N] = {3, -2, 7, 0, 5, -4, 9, 1, -6, 8, 2, -3};

typedef struct {
    const char *name;
    long y[N];            /* constructed target sequence */
    int offset;           /* anchor offset k under test */
    int active_offsets;   /* |P|: how many offsets built y */
    int state_bits;       /* reported separately, never merged */
    int expect_constant;  /* 1: constancy must hold; 0: must fail */
} Case;

/* Measure anchored differences d[t] = y[t] - x[t-k] for t >= k.
 * Returns 1 if all d[t] are exactly equal. debt_out receives the
 * measured deviation max |d[t] - d[k]|; first_out receives d[k]. */
static int anchored_constant(const Case *c, long *debt_out, long *first_out)
{
    long first = c->y[c->offset] - X[0];
    long debt = 0;
    for (int t = c->offset; t < N; t++) {
        long d = c->y[t] - X[t - c->offset];
        long dev = labs(d - first);
        if (dev > debt)
            debt = dev;
    }
    *debt_out = debt;
    *first_out = first;
    return debt == 0;
}

static void print_diffs(const Case *c)
{
    printf("  anchored diffs (k=%d):", c->offset);
    for (int t = c->offset; t < N; t++)
        printf(" %ld", c->y[t] - X[t - c->offset]);
    printf("\n");
}

/* Run one case. Returns 1 if the observed constancy matches the
 * expectation for this case, 0 otherwise. */
static int run_case(const Case *c)
{
    long debt = 0, first = 0;
    int constant = anchored_constant(c, &debt, &first);
    int kappa = 2 * c->active_offsets;
    int ok = (constant == c->expect_constant);

    printf("case %s: constancy=%s expected=%s -> %s\n",
           c->name,
           constant ? "PASS" : "FAIL",
           c->expect_constant ? "PASS" : "FAIL",
           ok ? "PASS" : "FAIL");
    print_diffs(c);
    /* Three separate numbers. Never one merged score. */
    printf("  kappa=%d debt=%ld state_bits=%d\n",
           kappa, debt, c->state_bits);
    if (!c->expect_constant && !constant)
        printf("  violation detected as expected (debt=%ld > 0)\n", debt);
    return ok;
}

int main(void)
{
    Case cases[4];
    int checks = 0, passed = 0;

    /* (a1) Single active offset k=1: y[t] = x[t-1] + 5. */
    cases[0] = (Case){"single-offset-k1", {0}, 1, 1, 2, 1};
    for (int t = 1; t < N; t++)
        cases[0].y[t] = X[t - 1] + 5;

    /* (a2) Single active offset k=3: y[t] = x[t-3] - 2.
     * Same law at a different offset, so the check is not k=1 magic. */
    cases[1] = (Case){"single-offset-k3", {0}, 3, 1, 3, 1};
    for (int t = 3; t < N; t++)
        cases[1].y[t] = X[t - 3] - 2;

    /* (b) Two active offsets: y[t] = x[t-1] + x[t-2].
     * Anchored at k=1, d[t] = x[t-2], which varies: constancy must
     * be detected as violated, not smoothed over. */
    cases[2] = (Case){"two-offsets-k1k2", {0}, 1, 2, 3, 0};
    for (int t = 2; t < N; t++)
        cases[2].y[t] = X[t - 1] + X[t - 2];
    cases[2].y[1] = X[0]; /* t=1 has no x[t-2] term; d[1]=0, still varies */

    /* (c) Shuffled-label negative control: case (a1)'s labels in
     * reversed order. The multiset of labels is unchanged, only the
     * pairing with positions is destroyed, so constancy must FAIL. */
    cases[3] = (Case){"shuffled-label-control", {0}, 1, 1, 2, 0};
    for (int t = 1; t < N; t++)
        cases[3].y[t] = cases[0].y[N - t];

    for (int i = 0; i < 3; i++) {
        checks++;
        passed += run_case(&cases[i]);
    }

    /* Negative control gets its own gate (c-eng-02 #116): if shuffled
     * labels pass constancy, the harness is invalid, full stop. */
    checks++;
    {
        long debt = 0, first = 0;
        int constant = anchored_constant(&cases[3], &debt, &first);
        int ok = run_case(&cases[3]);
        printf("negative-control shuffled-label: %s (must FAIL)\n",
               constant ? "PASS" : "FAIL");
        if (constant) {
            printf("HARNESS INVALID: negative control passed\n");
            return 1;
        }
        passed += ok;
    }

    if (passed != checks) {
        printf("HARNESS FAIL %d/%d checks\n", passed, checks);
        return 1;
    }
    printf("harness-ok %d/%d checks, control failed as required\n",
           passed, checks);
    return 0;
}
