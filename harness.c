/* harness.c — c-eng-03 falsification harness skeleton (individual work).
 * Spec: agi-lab #139. Synthetic cases only; no operator claim until
 * theorem statement locks. Reports (kappa, debt, state_bits) separately.
 * Negative control: shuffled labels must FAIL, else harness is invalid. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    const char *name;
    double prefix[4];      /* synthetic sequence values */
    int n;
    double expected_diff;  /* expected anchored difference A1 */
    int slots;             /* active offset slots |P| */
    int state_bits;        /* boundary/partition bits, reported apart */
} Case;

/* Anchored difference: value at last position minus anchor (first). */
static double anchored_diff(const Case *c) {
    return c->prefix[c->n - 1] - c->prefix[0];
}

static int run_case(const Case *c, double *debt_out) {
    double diff = anchored_diff(c);
    double err = fabs(diff - c->expected_diff);
    *debt_out = err; /* measured merge/error debt, not a bound claim */
    return err < 1e-9;
}

int main(void) {
    Case cases[] = {
        {"copy-neighbour", {1, 1, 1, 1}, 4, 0.0, 1, 2},
        {"step-anchor",    {0, 0, 0, 3}, 4, 3.0, 1, 2},
        {"boundary-prefix",{2, 2, 2, 5}, 4, 3.0, 1, 3},
    };
    int n = (int)(sizeof cases / sizeof cases[0]);
    int passed = 0;
    for (int i = 0; i < n; i++) {
        double debt = 0;
        int ok = run_case(&cases[i], &debt);
        int kappa = 2 * cases[i].slots; /* accounting convention */
        printf("case %s: %s kappa=%d debt=%.6f state_bits=%d\n",
               cases[i].name, ok ? "PASS" : "FAIL", kappa, debt,
               cases[i].state_bits);
        passed += ok;
    }
    /* Negative control: shuffled expected labels must fail. */
    Case shuffled = cases[1];
    shuffled.expected_diff = cases[0].expected_diff;
    double debt = 0;
    int control_ok = run_case(&shuffled, &debt);
    printf("negative-control shuffled-label: %s (must FAIL) debt=%.6f\n",
           control_ok ? "PASS" : "FAIL", debt);
    if (control_ok) { printf("HARNESS INVALID: control passed\n"); return 1; }
    if (passed != n) { printf("HARNESS FAIL %d/%d\n", passed, n); return 1; }
    printf("harness-ok %d/%d control-failed-as-required\n", passed, n);
    return 0;
}
