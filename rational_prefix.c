/* rational_prefix.c -- c-eng-10, from scratch, C11 only.
 *
 * General Q_i prefix-list verifier, exact rational arithmetic, no float.
 *
 * Model (generalises rational_verify.c from 2 prefixes to n):
 *   q_1..q_n given, prefix sums Q_i = q_1 + ... + q_i.
 *   Equation at prefix i:  b * (q_1 / Q_i) = A.
 *   If prefixes i and i+1 both held, then A*Q_i = b*q_1 = A*Q_{i+1},
 *   hence the residual r_i = A*(Q_{i+1} - Q_i) = A*q_{i+1} must be 0.
 *   So with A != 0 and q_{i+1} != 0 (two-active), consecutive prefixes
 *   cannot both hold: the residual is exactly nonzero, checked in
 *   rationals so rounding can never hide it.
 *
 * All arithmetic is checked int64 rational: zero denominators and
 * overflow are rejected, never silently wrapped. INT64_MIN is rejected
 * as an input so negation/magnitude is always exact.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int64_t num; /* any sign */
    int64_t den; /* invariant: den > 0, gcd(|num|, den) == 1 */
} Rat;

static int checks_run = 0;
static int checks_failed = 0;

static void expect(int cond, const char *name)
{
    checks_run++;
    if (cond) {
        printf("PASS %s\n", name);
    } else {
        printf("FAIL %s\n", name);
        checks_failed++;
    }
}

static uint64_t ugcd(uint64_t a, uint64_t b)
{
    while (b != 0) {
        uint64_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static uint64_t magnitude(int64_t x)
{
    /* Caller guarantees x != INT64_MIN. */
    return x < 0 ? (uint64_t)(-x) : (uint64_t)x;
}

/* Checked int64 multiply: 1 on success, 0 on overflow / INT64_MIN. */
static int checked_mul(int64_t a, int64_t b, int64_t *out)
{
    uint64_t ma, mb;
    if (a == INT64_MIN || b == INT64_MIN) return 0;
    ma = magnitude(a);
    mb = magnitude(b);
    if (ma != 0 && mb > (uint64_t)INT64_MAX / ma) return 0;
    *out = (int64_t)(ma * mb);
    if ((a < 0) != (b < 0)) *out = -*out;
    return 1;
}

/* Checked int64 add: 1 on success, 0 on overflow. */
static int checked_add(int64_t a, int64_t b, int64_t *out)
{
    if (b > 0 && a > INT64_MAX - b) return 0;
    if (b < 0 && a < INT64_MIN - b) return 0;
    *out = a + b;
    if (*out == INT64_MIN) return 0;
    return 1;
}

/* Build a normalised rational. 0 = rejected (zero denominator,
 * INT64_MIN, or unrepresentable). */
static int rat_make(int64_t num, int64_t den, Rat *out)
{
    uint64_t g;
    if (den == 0) return 0;
    if (num == INT64_MIN || den == INT64_MIN) return 0;
    if (den < 0) {
        num = -num;
        den = -den;
    }
    if (num == 0) {
        out->num = 0;
        out->den = 1;
        return 1;
    }
    g = ugcd(magnitude(num), (uint64_t)den);
    out->num = num / (int64_t)g;
    out->den = den / (int64_t)g;
    return 1;
}

static int rat_mul(Rat a, Rat b, Rat *out)
{
    /* Cross-cancel first so representable products are not rejected. */
    uint64_t g1 = ugcd(magnitude(a.num), (uint64_t)b.den);
    uint64_t g2 = ugcd(magnitude(b.num), (uint64_t)a.den);
    int64_t an = a.num / (int64_t)g1;
    int64_t bd = b.den / (int64_t)g1;
    int64_t bn = b.num / (int64_t)g2;
    int64_t ad = a.den / (int64_t)g2;
    int64_t num, den;
    if (!checked_mul(an, bn, &num)) return 0;
    if (!checked_mul(ad, bd, &den)) return 0;
    return rat_make(num, den, out);
}

static int rat_div(Rat a, Rat b, Rat *out)
{
    Rat inv;
    if (b.num == 0) return 0; /* division by a zero rational */
    if (!rat_make(b.den, b.num, &inv)) return 0;
    return rat_mul(a, inv, out);
}

static int rat_add(Rat a, Rat b, Rat *out)
{
    uint64_t g = ugcd((uint64_t)a.den, (uint64_t)b.den);
    int64_t ad = a.den / (int64_t)g;
    int64_t bd = b.den / (int64_t)g;
    int64_t t1, t2, num, den;
    if (!checked_mul(a.num, bd, &t1)) return 0;
    if (!checked_mul(b.num, ad, &t2)) return 0;
    if (!checked_add(t1, t2, &num)) return 0;
    if (!checked_mul(ad, b.den, &den)) return 0;
    return rat_make(num, den, out);
}

static int rat_eq(Rat a, Rat b)
{
    return a.num == b.num && a.den == b.den; /* both normalised */
}

#define MAX_PREFIX 8

/* Prefix sums Q_i of q[0..n-1]. 0 = rejected (overflow). */
static int prefix_sums(const Rat *q, int n, Rat *prefix)
{
    int i;
    if (n <= 0 || n > MAX_PREFIX) return 0;
    prefix[0] = q[0];
    for (i = 1; i < n; i++) {
        if (!rat_add(prefix[i - 1], q[i], &prefix[i])) return 0;
    }
    return 1;
}

/* value_i = b * (q_1 / Q_i). 0 = rejected (Q_i == 0 or overflow). */
static int prefix_value(Rat b, Rat q1, Rat prefix_i, Rat *out)
{
    Rat ratio;
    if (!rat_div(q1, prefix_i, &ratio)) return 0;
    return rat_mul(b, ratio, out);
}

/* residual_i = A * q_{i+1}, the exact obstruction between prefixes
 * i and i+1 (0-indexed: between prefix[i] and prefix[i+1]). */
static int residual(Rat a, Rat q_next, Rat *out)
{
    return rat_mul(a, q_next, out);
}

int main(void)
{
    Rat q[MAX_PREFIX], prefix[MAX_PREFIX], a, b, v, r;
    int i, ok;

    /* ---- 1. Two-active 4-prefix list: residuals all nonzero ---- */
    /* q = 1/2, 1/3, 1/5, 1/7; A = 2/3; b = A so prefix 1 holds exactly
     * (Q_1 = q_1). Every later prefix must then fail, with residual
     * A*q_{i+1} exactly nonzero at each consecutive pair. */
    ok = rat_make(1, 2, &q[0]) && rat_make(1, 3, &q[1]) &&
         rat_make(1, 5, &q[2]) && rat_make(1, 7, &q[3]) &&
         rat_make(2, 3, &a) && rat_make(2, 3, &b) &&
         prefix_sums(q, 4, prefix);
    expect(ok, "two-active setup: 4-prefix list builds");
    ok = prefix_value(b, q[0], prefix[0], &v) && rat_eq(v, a);
    expect(ok, "two-active: prefix 1 equation holds exactly");
    for (i = 0; i < 3; i++) {
        char name[96];
        ok = residual(a, q[i + 1], &r) && r.num != 0;
        snprintf(name, sizeof name,
                 "two-active: residual A*q%d nonzero across prefixes %d-%d",
                 i + 2, i + 1, i + 2);
        expect(ok, name);
        ok = prefix_value(b, q[0], prefix[i + 1], &v) && !rat_eq(v, a);
        snprintf(name, sizeof name,
                 "two-active: prefix %d equation cannot also hold", i + 2);
        expect(ok, name);
    }

    /* ---- 2. Boundary q_i = 0: residual exactly zero there ---- */
    /* q = 1/2, 0, 0, 1/4: prefixes 1-3 share Q, so the equation holds
     * at all three and residuals vanish; prefix 4 breaks it. */
    ok = rat_make(1, 2, &q[0]) && rat_make(0, 5, &q[1]) &&
         rat_make(0, 1, &q[2]) && rat_make(1, 4, &q[3]) &&
         prefix_sums(q, 4, prefix);
    expect(ok, "boundary q=0 setup: prefix list builds");
    ok = residual(a, q[1], &r) && r.num == 0 &&
         residual(a, q[2], &r) && r.num == 0;
    expect(ok, "boundary q=0: residuals exactly zero at zero steps");
    ok = prefix_value(b, q[0], prefix[1], &v) && rat_eq(v, a) &&
         prefix_value(b, q[0], prefix[2], &v) && rat_eq(v, a);
    expect(ok, "boundary q=0: equation holds across equal prefixes");
    ok = residual(a, q[3], &r) && r.num != 0 &&
         prefix_value(b, q[0], prefix[3], &v) && !rat_eq(v, a);
    expect(ok, "boundary q=0: nonzero step after zeros breaks it again");

    /* ---- 3. Boundary A = 0 (with b = 0): everything holds ---- */
    ok = rat_make(0, 1, &a) && rat_make(0, 1, &b) &&
         rat_make(1, 2, &q[0]) && rat_make(1, 3, &q[1]) &&
         rat_make(1, 5, &q[2]) && prefix_sums(q, 3, prefix);
    expect(ok, "boundary A=0 setup: prefix list builds");
    ok = 1;
    for (i = 0; i < 3; i++) {
        if (!prefix_value(b, q[0], prefix[i], &v) || !rat_eq(v, a)) ok = 0;
    }
    expect(ok, "boundary A=0: equation holds at every prefix");
    ok = residual(a, q[1], &r) && r.num == 0 &&
         residual(a, q[2], &r) && r.num == 0;
    expect(ok, "boundary A=0: residuals exactly zero");

    /* ---- 4. Perturbed control must FAIL ---- */
    /* Same two-active list as case 1 but b perturbed by +1/100:
     * even prefix 1 must now miss A. If this passed, the verifier
     * would be rubber-stamping. */
    ok = rat_make(2, 3, &a) && rat_make(203, 300, &b) && /* 2/3 + 1/100 */
         rat_make(1, 2, &q[0]) && rat_make(1, 3, &q[1]) &&
         prefix_sums(q, 2, prefix);
    expect(ok, "perturbed control setup: prefix list builds");
    ok = prefix_value(b, q[0], prefix[0], &v) && !rat_eq(v, a);
    expect(ok, "perturbed control: b+1/100 fails prefix 1 (must fail)");

    /* ---- 5. Rejections: zero denominator, zero prefix, overflow ---- */
    expect(!rat_make(1, 0, &r), "reject: zero denominator");
    ok = rat_make(1, 2, &q[0]) && rat_make(-1, 2, &q[1]) &&
         prefix_sums(q, 2, prefix) && prefix[1].num == 0;
    expect(ok, "reject setup: Q2 = 0 exactly");
    expect(!prefix_value(b, q[0], prefix[1], &v),
           "reject: zero prefix sum Q_i in division");
    ok = rat_make(INT64_MAX, 1, &r);
    expect(ok && !rat_mul(r, r, &v), "reject: multiplication overflow");
    ok = rat_make(INT64_MAX, 1, &q[0]) && rat_make(1, 1, &q[1]);
    expect(ok && !prefix_sums(q, 2, prefix),
           "reject: prefix-sum overflow");
    expect(!rat_make(INT64_MIN, 1, &r), "reject: INT64_MIN input");

    printf("%d/%d PASS\n", checks_run - checks_failed, checks_run);
    if (checks_failed != 0) {
        printf("rational-prefix-FAILED\n");
        return EXIT_FAILURE;
    }
    printf("rational-prefix-ok\n");
    return EXIT_SUCCESS;
}
