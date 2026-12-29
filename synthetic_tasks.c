/* c-eng-09 synthetic tasks: deterministic integer cases for the
 * anchored-difference constancy property (see harness.c, c-eng-03).
 * Each case states its expected verdict upfront; a case whose result
 * differs from expectation fails the run. kappa/debt/state-bits are
 * reported separately, never merged. Synthetic only: this proves
 * case-table logic, no model/operator/AGI claim. */
#include <stdio.h>
#include <stdlib.h>

#define N 8
typedef struct {
    const char *name;
    int x[N];        /* input sequence */
    int y[N];        /* target sequence */
    int offset;      /* anchored offset under test */
    int expect_const;/* 1 = anchored difference must be constant */
    int kappa;       /* 2*|P| accounting, reported only */
} Case;

/* anchored difference d[t] = y[t] - x[t-offset], t >= offset.
 * Returns 1 if constant over all valid t, debt = sum |d[t]-d[offset]|. */
static int check(const Case *c, long *debt) {
    int d0 = c->y[c->offset] - c->x[0];
    long sum = 0;
    int constant = 1;
    for (int t = c->offset; t < N; t++) {
        int d = c->y[t] - c->x[t - c->offset];
        if (d != d0) constant = 0;
        sum += labs((long)d - d0);
    }
    *debt = sum;
    return constant;
}

int main(void) {
    /* x fixed: 1 2 4 7 11 16 22 29 (differences grow, so a second
     * active offset cannot hide as a constant). */
    static const Case cases[] = {
        /* single active offset 1, y = x[t-1] + 5: constant 5 */
        {"single-offset-1", {1,2,4,7,11,16,22,29}, {0,6,7,9,12,16,21,27}, 1, 1, 2},
        /* single active offset 3, y = x[t-3] - 2: constant -2 */
        {"single-offset-3", {1,2,4,7,11,16,22,29}, {0,0,0,-1,0,2,5,9}, 3, 1, 2},
        /* two active offsets, y = x[t-1] + x[t-2]: not constant at 1 */
        {"two-offsets", {1,2,4,7,11,16,22,29}, {0,0,3,6,11,18,27,38}, 1, 0, 4},
        /* shuffled labels: y permuted, must not be constant */
        {"shuffled-control", {1,2,4,7,11,16,22,29}, {9,12,6,21,7,27,16,0}, 1, 0, 2},
        /* inactive/zero target (lean-05 boundary A=0): y=0, d=-x[t-1]
         * varies, so constancy must be rejected, not silently pass */
        {"zero-target", {1,2,4,7,11,16,22,29}, {0,0,0,0,0,0,0,0}, 1, 0, 0},
        /* relation not object (data-02): y = 2*x[t-1], difference
         * equals x[t-1], varies: scaling is not an anchored constant */
        {"scaled-relation", {1,2,4,7,11,16,22,29}, {0,2,4,8,14,22,32,44}, 1, 0, 2},
        /* position-marker escape (theorem-06): y = x[t-1] + t, the
         * marker t leaks position, difference = t varies: detected */
        {"position-marker", {1,2,4,7,11,16,22,29}, {0,2,4,7,11,16,22,29}, 1, 0, 2},
    };
    int fails = 0;
    for (size_t i = 0; i < sizeof cases / sizeof cases[0]; i++) {
        long debt;
        int constant = check(&cases[i], &debt);
        int ok = constant == cases[i].expect_const;
        if (!ok) fails++;
        printf("%s constant=%d expect=%d kappa=%d debt=%ld state_bits=%d %s\n",
               cases[i].name, constant, cases[i].expect_const,
               cases[i].kappa, debt, cases[i].offset + 1,
               ok ? "ok" : "MISMATCH");
    }
    if (fails) { printf("synthetic-tasks FAIL %d\n", fails); return 1; }
    printf("synthetic-tasks-ok\n");
    return 0;
}
