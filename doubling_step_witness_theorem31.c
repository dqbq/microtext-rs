/* theorem-31 finite witness: doubling-step / geometric
   rigidity. Exhaustive 4-point tables (values 0..15) for the
   internal step conditions, plus named witnesses on finite
   windows. Finite checks only; the infinite claims are in
   lean/Theorem31DoublingStepBoundary.lean. Classical prior
   art, Condition 8, no novelty/AGI claim. */
#include <stdio.h>
#include <stdlib.h>

static long checks = 0;

static void expect(int cond, const char *what) {
    checks++;
    if (!cond) {
        fprintf(stderr, "doubling-step-witness-theorem31 FAIL: %s\n",
                what);
        exit(1);
    }
}

static int exact_internal(const int f[4]) {
    int i;
    for (i = 0; i < 3; i++)
        if (f[i + 1] != 2 * f[i]) return 0;
    return 1;
}

static int at_least_internal(const int f[4]) {
    int i;
    for (i = 0; i < 3; i++)
        if (f[i + 1] < 2 * f[i]) return 0;
    return 1;
}

static int at_most_internal(const int f[4]) {
    int i;
    for (i = 0; i < 3; i++)
        if (f[i + 1] > 2 * f[i]) return 0;
    return 1;
}

static int injective4(const int f[4]) {
    int i, j;
    for (i = 0; i < 4; i++)
        for (j = i + 1; j < 4; j++)
            if (f[i] == f[j]) return 0;
    return 1;
}

static int pow2i(int n) {
    int r = 1;
    while (n-- > 0) r *= 2;
    return r;
}

int main(void) {
    long tables = 0, exact = 0, at_least = 0, at_most = 0;
    long at_least_zero_escape = 0;
    int a, b, c, d, i, n, p;

    for (a = 0; a < 16; a++)
    for (b = 0; b < 16; b++)
    for (c = 0; c < 16; c++)
    for (d = 0; d < 16; d++) {
        int f[4];
        f[0] = a; f[1] = b; f[2] = c; f[3] = d;
        tables++;
        if (exact_internal(f)) {
            exact++;
            /* geometric formula f[i] = 2^i * f[0] on the table;
               cap 15 forces f[0] in {0,1} */
            for (i = 0; i < 4; i++)
                expect(f[i] == pow2i(i) * f[0],
                       "exact table is geometric");
            expect(f[0] == 0 || f[0] == 1,
                   "exact capped table starts 0 or 1");
            if (f[0] == 0)
                for (i = 0; i < 4; i++)
                    expect(f[i] == 0, "zero start collapses");
            if (f[0] >= 1) {
                expect(injective4(f), "positive exact injective");
                for (i = 0; i < 4; i++)
                    expect(f[i] >= pow2i(i),
                           "positive exact dominates pow2");
            }
        }
        if (at_least_internal(f)) {
            at_least++;
            if (f[0] == 0 && (f[1] != 0 || f[2] != 0 || f[3] != 0))
                at_least_zero_escape++;
        }
        if (at_most_internal(f)) {
            at_most++;
            /* at-most-double from zero cannot escape */
            if (f[0] == 0)
                for (i = 0; i < 4; i++)
                    expect(f[i] == 0, "at-most zero stays zero");
        }
    }
    expect(tables == 65536, "65536 tables");
    expect(exact == 2, "exactly two exact capped tables");
    expect(at_least > exact, "at-least strictly wider than exact");
    expect(at_most > exact, "at-most strictly wider than exact");
    expect(at_least_zero_escape > 0,
           "at-least zero escape exists on tables");

    /* Named witnesses on windows. */
    for (n = 0; n < 20; n++) {
        int p2 = pow2i(n);
        expect(n < p2, "pow2 outgrows exponent");
        /* escape witness 2^n - 1: at-least-double step */
        expect(2 * (p2 - 1) <= pow2i(n + 1) - 1,
               "2^n-1 at-least-double step");
        /* positive exact starts a=1..8: formula dominates pow2,
           no fixed point, 2a+1 unattained, no period */
        for (a = 1; a <= 8; a++) {
            expect(p2 * a >= p2, "geometric dominates pow2");
            expect(p2 * a != n, "no fixed point on window");
            expect(p2 * a != 2 * a + 1, "2a+1 unattained");
        }
    }
    expect(pow2i(0) - 1 == 0, "escape starts at zero");
    expect(pow2i(1) - 1 == 1, "escape leaves zero");
    for (p = 1; p <= 20; p++)
        for (a = 1; a <= 8; a++)
            expect(pow2i(p) * a != a, "no positive period");

    /* Tripling: at-least-double, not exact. Constant 1:
       at-most-double, not exact. */
    {
        int p3 = 1;
        for (n = 0; n < 10; n++) {
            expect(2 * p3 <= 3 * p3, "tripling at-least step");
            p3 *= 3;
        }
        expect(3 != 2 * 1, "tripling not exact at 0");
        expect(1 <= 2 * 1, "constant 1 at-most step");
        expect(1 != 2 * 1, "constant 1 not exact");
    }

    printf("doubling-step-witness-theorem31-ok tables=%ld exact=%ld "
           "at_least=%ld at_most=%ld zero_escape=%ld checks=%ld\n",
           tables, exact, at_least, at_most,
           at_least_zero_escape, checks);
    return 0;
}
