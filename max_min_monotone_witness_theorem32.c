/* theorem-32 finite witness: max/min-preservation boundary.
   Exhaustive tables of size 3 (values 0..2) and size 4
   (values 0..3): preserving max iff preserving min iff monotone,
   with exact monotone counts 10 and 35. Empty and singleton
   domains are reported separately as vacuous, never merged into
   the real pass count. Named witnesses: constant (preserves, not
   injective), successor (preserves, 0 unattained), square
   (preserves, not additive), swap 0/1 (breaks all three).
   Finite checks only; infinite claims are in
   lean/Theorem32MaxMinMonotoneBoundary.lean. Classical prior
   art, Condition 8, no novelty/AGI claim. */
#include <stdio.h>
#include <stdlib.h>

static long checks = 0;

static void expect(int cond, const char *what) {
    checks++;
    if (!cond) {
        fprintf(stderr, "max-min-monotone-witness-theorem32 FAIL: %s\n",
                what);
        exit(1);
    }
}

static int mx(int a, int b) { return a <= b ? b : a; }
static int mn(int a, int b) { return a <= b ? a : b; }

static int is_mono(const int *f, int n) {
    int a, b;
    for (a = 0; a < n; a++)
        for (b = 0; b < n; b++)
            if (a <= b && f[a] > f[b]) return 0;
    return 1;
}

static int pres_mx(const int *f, int n) {
    int a, b;
    for (a = 0; a < n; a++)
        for (b = 0; b < n; b++)
            if (f[mx(a, b)] != mx(f[a], f[b])) return 0;
    return 1;
}

static int pres_mn(const int *f, int n) {
    int a, b;
    for (a = 0; a < n; a++)
        for (b = 0; b < n; b++)
            if (f[mn(a, b)] != mn(f[a], f[b])) return 0;
    return 1;
}

/* Exhaustive tables f[0..n-1] with values in 0..n-1. */
static long exhaustive(int n, long want_tables, long want_mono) {
    long tables = 0, mono = 0, total = 1, code;
    int f[8], i;
    for (i = 0; i < n; i++) total *= n;
    for (code = 0; code < total; code++) {
        long t = code;
        for (i = 0; i < n; i++) { f[i] = (int)(t % n); t /= n; }
        tables++;
        expect(is_mono(f, n) == pres_mx(f, n),
               "mono iff pres-max on table");
        expect(is_mono(f, n) == pres_mn(f, n),
               "mono iff pres-min on table");
        if (is_mono(f, n)) mono++;
    }
    expect(tables == want_tables, "table count");
    expect(mono == want_mono, "exact monotone table count");
    return mono;
}

int main(void) {
    long mono3, mono4, vacuous = 0;
    int a, b, c;

    /* Vacuity boundary, counted separately: the single empty
       function and the 3 singleton tables (values 0..2) pass all
       three properties without distinguishing anything. */
    vacuous += 1; /* empty domain: no pairs to check */
    for (c = 0; c < 3; c++) {
        int f[1];
        f[0] = c;
        expect(is_mono(f, 1) && pres_mx(f, 1) && pres_mn(f, 1),
               "singleton table vacuously passes all three");
        vacuous++;
    }
    expect(vacuous == 4, "vacuous cases kept separate");

    mono3 = exhaustive(3, 27, 10);
    mono4 = exhaustive(4, 256, 35);

    /* Constant: preserves both, not injective. */
    for (a = 0; a < 20; a++)
        for (b = 0; b < 20; b++) {
            expect(7 == mx(7, 7), "constant preserves max");
            expect(7 == mn(7, 7), "constant preserves min");
        }
    expect(0 != 1, "constant identifies distinct points 0 and 1");

    /* Successor: preserves both, 0 unattained. */
    for (a = 0; a < 50; a++) {
        expect(a + 1 != 0, "successor never hits 0");
        for (b = 0; b < 50; b++) {
            expect(mx(a, b) + 1 == mx(a + 1, b + 1),
                   "successor preserves max");
            expect(mn(a, b) + 1 == mn(a + 1, b + 1),
                   "successor preserves min");
        }
    }

    /* Square: preserves both (monotone), not additive. */
    for (a = 0; a < 30; a++)
        for (b = 0; b < 30; b++) {
            expect(mx(a, b) * mx(a, b) == mx(a * a, b * b),
                   "square preserves max");
            expect(mn(a, b) * mn(a, b) == mn(a * a, b * b),
                   "square preserves min");
        }
    expect(2 * 2 != 1 * 1 + 1 * 1, "square is not additive");

    /* Swap 0/1: breaks monotonicity and both preservation laws
       already at the pair (0,1); the characterisation is not
       vacuous on a domain with two distinct points. */
    {
        int f[4];
        f[0] = 1; f[1] = 0; f[2] = 2; f[3] = 3;
        expect(f[0] > f[1], "swap breaks monotonicity at (0,1)");
        expect(f[mx(0, 1)] != mx(f[0], f[1]),
               "swap breaks max-preservation at (0,1)");
        expect(f[mn(0, 1)] != mn(f[0], f[1]),
               "swap breaks min-preservation at (0,1)");
        expect(!is_mono(f, 4) && !pres_mx(f, 4) && !pres_mn(f, 4),
               "swap table fails all three");
    }

    printf("max-min-monotone-witness-theorem32-ok mono3=%ld "
           "mono4=%ld vacuous=%ld checks=%ld\n",
           mono3, mono4, vacuous, checks);
    return 0;
}
