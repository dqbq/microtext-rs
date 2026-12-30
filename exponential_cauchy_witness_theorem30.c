/* theorem-30 finite witness: exponential Cauchy boundary.
   Exhaustive 4-point tables (values 0..4) for the internal
   equations f[a+b] = f[a]*f[b] with a+b < 4, plus named
   witnesses on a finite window. Finite checks only; the
   infinite classification (zero map or pure power) is in
   lean/Theorem30ExponentialCauchyBoundary.lean. Classical
   prior art, Condition 8, no novelty/AGI claim. */
#include <stdio.h>
#include <stdlib.h>

static long checks = 0;

static void expect(int cond, const char *what) {
    checks++;
    if (!cond) {
        fprintf(stderr,
                "exponential-cauchy-witness-theorem30 FAIL: %s\n",
                what);
        exit(1);
    }
}

static long powr_int(long a, int n) {
    long r = 1;
    int i;
    for (i = 0; i < n; i++) r *= a;
    return r;
}

static int exp_internal(const int f[4]) {
    int a, b;
    for (a = 0; a < 4; a++)
        for (b = 0; b + a < 4; b++)
            if (f[a + b] != f[a] * f[b]) return 0;
    return 1;
}

int main(void) {
    long tables = 0, exp_tables = 0, zero_tables = 0,
         power_tables = 0;
    int v0, v1, v2, v3, i, a, x, y;

    for (v0 = 0; v0 < 5; v0++)
    for (v1 = 0; v1 < 5; v1++)
    for (v2 = 0; v2 < 5; v2++)
    for (v3 = 0; v3 < 5; v3++) {
        int f[4];
        int is_zero = 1, is_power = 1;
        f[0] = v0; f[1] = v1; f[2] = v2; f[3] = v3;
        tables++;
        if (!exp_internal(f)) continue;
        exp_tables++;
        /* f[0] is forced to 0 or 1 already on the table */
        expect(f[0] == 0 || f[0] == 1, "table f0 in {0,1}");
        for (i = 0; i < 4; i++) {
            if (f[i] != 0) is_zero = 0;
            if (f[i] != powr_int(f[1], i)) is_power = 0;
        }
        /* classification on the table: zero or power prefix */
        expect(is_zero || is_power,
               "exp table is zero or power prefix");
        if (is_zero) zero_tables++;
        if (is_power && !is_zero) power_tables++;
    }
    expect(tables == 625, "625 tables");
    /* Values capped at 4: only zero, constant-1 (a=1) and
       1,0,0,0 (a=0) survive; a=2 would need f[3]=8. */
    expect(exp_tables == 3, "exactly three exp 4-tables");
    expect(zero_tables == 1, "one zero table");
    expect(power_tables == 2, "two nonzero power tables");

    /* Named witnesses on window 0..10: pure powers satisfy
       the law wherever both sides are computed. */
    for (a = 0; a <= 3; a++)
        for (x = 0; x <= 10; x++)
            for (y = 0; x + y <= 10; y++)
                expect(powr_int(a, x + y) ==
                       powr_int(a, x) * powr_int(a, y),
                       "power add law on window");
    /* a = 0 power is 1,0,0,... distinct from zero map */
    expect(powr_int(0, 0) == 1, "0^0 branch value 1");
    expect(powr_int(0, 1) == 0, "0^1 value 0");
    expect(powr_int(0, 5) == 0, "0^5 value 0");
    /* constant-1 is the a = 1 power */
    for (i = 0; i <= 10; i++)
        expect(powr_int(1, i) == 1, "1^n constant");
    /* identity is not exponential: 2 != 1*1 at (1,1) */
    expect(1 + 1 != 1 * 1, "identity fails at (1,1)");
    /* doubling is not exponential: f(1)=2, f(1)*f(0)=0 */
    expect(2 * 1 != (2 * 1) * (2 * 0), "doubling fails at (1,0)");
    /* scaled power 3*2^n is not exponential: f(0)=3 */
    expect(3 * powr_int(2, 0) !=
           (3 * powr_int(2, 0)) * (3 * powr_int(2, 0)),
           "scaled power fails at (0,0)");

    printf("exponential-cauchy-witness-theorem30-ok tables=%ld "
           "exp=%ld zero=%ld power=%ld checks=%ld\n",
           tables, exp_tables, zero_tables, power_tables, checks);
    return 0;
}
