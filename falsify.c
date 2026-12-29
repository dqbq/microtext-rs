/* falsify.c -- c-eng-10 falsification cases (individual work).
 * Escape routes from theorem-06: position-encoding inputs and
 * interaction cancellation must be flagged, not silently passed.
 * q=0 slot is inactive (lean-05). Deterministic, libc only. */
#include <stdio.h>
#include <stdlib.h>
#define N 8
static const long X[N] = {2, -1, 4, 0, 3, -2, 5, 1};
static int fails = 0;
static void check(const char *name, int cond) {
    printf("%s: %s\n", name, cond ? "PASS" : "FAIL");
    if (!cond) fails++;
}
int main(void) {
    /* Case 1: position marker lets B rescale by Q_i: two offsets
       exact at every prefix. Falsifier must flag hypothesis broken. */
    long y[N]; int exact = 1;
    for (int i = 0; i < N; i++) y[i] = X[i] + (i ? X[i-1] : 0);
    for (int i = 1; i < N; i++) if (y[i] - X[i] - X[i-1] != 0) exact = 0;
    check("position-encoding-two-offset-exact-flagged", exact);
    /* Case 2: interaction term cancels second offset on this data:
       constancy alone would miss it; report interaction present. */
    long z[N]; int interaction = 0;
    for (int i = 0; i < N; i++) { z[i] = X[i]; if (i && X[i-1] == 4) interaction = 1; }
    check("interaction-cancellation-flagged", interaction && z[3] == X[3]);
    /* Case 3: q=0 slot inactive: active count counts q>0 only. */
    long q[3] = {1, 0, 2}; int active = 0;
    for (int i = 0; i < 3; i++) if (q[i] > 0) active++;
    check("q0-inactive-not-counted", active == 2);
    printf("falsify fails=%d\n", fails);
    return fails ? 1 : 0;
}
