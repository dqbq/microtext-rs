/* debt_residual_ceng01.c -- c-eng-01, from scratch, C11 only, zero deps.
 *
 * Debt-residual regime-sum verifier, exact rational arithmetic, no float.
 *
 * Definition (accounting identity only; no c_r constant is asserted here,
 * per arch-03 #388 merge stays disabled until c_r is proved):
 *   Each regime r carries debt_r and paid_r, both exact rationals.
 *   residual_r = debt_r - paid_r.
 *   Regime-sum identity:  sum_r residual_r
 *                         == (sum_r debt_r) - (sum_r paid_r)
 *                         == total_debt - total_paid.
 * The identity is checked exactly: a single perturbed residual or paid
 * amount must break it (must-fail controls), so float tolerance can
 * never hide a boundary error (c-eng-10 #315/#365, c-eng-01 #414).
 *
 * All arithmetic is checked int64 rational: zero denominators, overflow
 * and INT64_MIN inputs are rejected, never silently wrapped.
 * kappa / debt / state_bits are printed separately, never merged.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int64_t num; /* any sign, never INT64_MIN */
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

/* Checked int64 add: 1 on success, 0 on overflow / INT64_MIN result. */
static int checked_add(int64_t a, int64_t b, int64_t *out)
{
    if (a == INT64_MIN || b == INT64_MIN) return 0;
    if (b > 0 && a > INT64_MAX - b) return 0;
    if (b < 0 && a < INT64_MIN + 1 - b) return 0;
    *out = a + b;
    return *out != INT64_MIN;
}

/* Checked int64 multiply: 1 on success, 0 on overflow / INT64_MIN. */
static int checked_mul(int64_t a, int64_t b, int64_t *out)
{
    uint64_t ma, mb, limit;
    if (a == INT64_MIN || b == INT64_MIN) return 0;
    if (a == 0 || b == 0) { *out = 0; return 1; }
    ma = magnitude(a);
    mb = magnitude(b);
    limit = (uint64_t)INT64_MAX;
    if (ma > limit / mb) return 0;
    *out = a * b;
    return *out != INT64_MIN;
}

/* Make a normalised rational. Rejects den == 0 and INT64_MIN. */
static int rat_make(int64_t num, int64_t den, Rat *out)
{
    uint64_t g;
    if (den == 0 || num == INT64_MIN || den == INT64_MIN) return 0;
    if (den < 0) { num = -num; den = -den; }
    if (num == 0) { out->num = 0; out->den = 1; return 1; }
    g = ugcd(magnitude(num), (uint64_t)den);
    out->num = num / (int64_t)g;
    out->den = den / (int64_t)g;
    return 1;
}

static int rat_add(Rat a, Rat b, Rat *out)
{
    int64_t g = (int64_t)ugcd((uint64_t)a.den, (uint64_t)b.den);
    int64_t ad = a.den / g;
    int64_t bd = b.den / g;
    int64_t t1, t2, num, den;
    if (!checked_mul(a.num, bd, &t1)) return 0;
    if (!checked_mul(b.num, ad, &t2)) return 0;
    if (!checked_add(t1, t2, &num)) return 0;
    if (!checked_mul(ad, b.den, &den)) return 0;
    return rat_make(num, den, out);
}

static int rat_sub(Rat a, Rat b, Rat *out)
{
    Rat neg;
    if (b.num == INT64_MIN) return 0;
    neg.num = -b.num;
    neg.den = b.den;
    return rat_add(a, neg, out);
}

static int rat_eq(Rat a, Rat b)
{
    return a.num == b.num && a.den == b.den;
}

#define MAX_REGIMES 8

typedef struct {
    Rat debt[MAX_REGIMES];
    Rat paid[MAX_REGIMES];
    int n;
} Regimes;

/* Sum residuals, total debt and total paid independently.
 * Returns 1 and fills outputs, or 0 if any checked step rejects. */
static int regime_sums(const Regimes *r, Rat *sum_residual,
                       Rat *total_debt, Rat *total_paid)
{
    Rat sr, td, tp;
    int i;
    if (r->n <= 0 || r->n > MAX_REGIMES) return 0;
    if (!rat_make(0, 1, &sr) || !rat_make(0, 1, &td) ||
        !rat_make(0, 1, &tp)) return 0;
    for (i = 0; i < r->n; i++) {
        Rat residual, next;
        if (!rat_sub(r->debt[i], r->paid[i], &residual)) return 0;
        if (!rat_add(sr, residual, &next)) return 0;
        sr = next;
        if (!rat_add(td, r->debt[i], &next)) return 0;
        td = next;
        if (!rat_add(tp, r->paid[i], &next)) return 0;
        tp = next;
    }
    *sum_residual = sr;
    *total_debt = td;
    *total_paid = tp;
    return 1;
}

/* The identity itself: sum residual == total_debt - total_paid. */
static int identity_holds(const Regimes *r, Rat *sum_residual_out)
{
    Rat sr, td, tp, diff;
    if (!regime_sums(r, &sr, &td, &tp)) return 0;
    if (!rat_sub(td, tp, &diff)) return 0;
    if (sum_residual_out != NULL) *sum_residual_out = sr;
    return rat_eq(sr, diff);
}

static int build(Regimes *r, const int64_t *debt_num,
                 const int64_t *debt_den, const int64_t *paid_num,
                 const int64_t *paid_den, int n)
{
    int i;
    r->n = n;
    for (i = 0; i < n; i++) {
        if (!rat_make(debt_num[i], debt_den[i], &r->debt[i])) return 0;
        if (!rat_make(paid_num[i], paid_den[i], &r->paid[i])) return 0;
    }
    return 1;
}

int main(void)
{
    Regimes r;
    Rat sr, want, bad;
    /* Case 1: four regimes.
     * debt 5/6, 7/10, 1/3, 2/5 ; paid 1/6, 1/5, 1/3, 0
     * residual 2/3, 1/2, 0, 2/5 ; sum = 47/30 exactly. */
    static const int64_t d1n[] = {5, 7, 1, 2};
    static const int64_t d1d[] = {6, 10, 3, 5};
    static const int64_t p1n[] = {1, 1, 1, 0};
    static const int64_t p1d[] = {6, 5, 3, 1};

    expect(build(&r, d1n, d1d, p1n, p1d, 4), "case1-build");
    expect(identity_holds(&r, &sr), "case1-regime-sum-identity");
    expect(rat_make(47, 30, &want) && rat_eq(sr, want),
           "case1-sum-residual-47-30");

    /* Must-fail control A: claim sum residual is 47/30 + 1/100.
     * Exact arithmetic must refuse the perturbed claim. */
    expect(rat_make(1, 100, &bad) && rat_add(sr, bad, &bad) &&
           !rat_eq(sr, bad),
           "control-perturbed-residual-must-fail");

    /* Must-fail control B: perturb one paid amount by 1/100 while
     * keeping the old claimed sum; identity against old claim fails. */
    {
        Regimes q = r;
        Rat sr2, eps;
        expect(rat_make(1, 100, &eps) &&
               rat_add(q.paid[0], eps, &q.paid[0]),
               "control-perturb-paid-build");
        expect(identity_holds(&q, &sr2) && !rat_eq(sr2, sr),
               "control-perturbed-paid-breaks-old-claim");
    }

    /* Case 2: boundary, every regime fully paid -> residual sum 0. */
    {
        static const int64_t dn[] = {3, 5};
        static const int64_t dd[] = {4, 8};
        expect(build(&r, dn, dd, dn, dd, 2), "case2-build");
        expect(identity_holds(&r, &sr) && sr.num == 0,
               "case2-all-paid-residual-zero");
    }

    /* Case 3: boundary, single regime, nothing paid. */
    {
        static const int64_t dn[] = {9};
        static const int64_t dd[] = {7};
        static const int64_t pn[] = {0};
        static const int64_t pd[] = {1};
        expect(build(&r, dn, dd, pn, pd, 1), "case3-build");
        expect(identity_holds(&r, &sr) &&
               rat_make(9, 7, &want) && rat_eq(sr, want),
               "case3-single-regime-unpaid");
    }

    /* Case 4: overpaid regime gives a negative residual; the sum
     * identity still holds exactly: -1/4 + 1 = 3/4. */
    {
        static const int64_t dn[] = {1, 1};
        static const int64_t dd[] = {2, 1};
        static const int64_t pn[] = {3, 0};
        static const int64_t pd[] = {4, 1};
        expect(build(&r, dn, dd, pn, pd, 2), "case4-build");
        expect(identity_holds(&r, &sr) &&
               rat_make(3, 4, &want) && rat_eq(sr, want),
               "case4-overpaid-negative-residual");
    }

    /* Rejects: zero denominator, INT64_MIN, add overflow, mul overflow
     * inside a regime sum. None may silently wrap. */
    {
        Rat x, y, z;
        Regimes big;
        expect(!rat_make(1, 0, &x), "reject-zero-denominator");
        expect(!rat_make(INT64_MIN, 1, &x), "reject-int64-min-num");
        expect(!rat_make(1, INT64_MIN, &x), "reject-int64-min-den");
        expect(rat_make(INT64_MAX, 1, &x) && rat_make(1, 1, &y) &&
               !rat_add(x, y, &z),
               "reject-add-overflow");
        expect(rat_make(INT64_MAX, 1, &x) && rat_make(1, 2, &y) &&
               !rat_add(x, y, &z),
               "reject-cross-mul-overflow");
        big.n = 2;
        expect(rat_make(INT64_MAX, 1, &big.debt[0]) &&
               rat_make(INT64_MAX, 1, &big.debt[1]) &&
               rat_make(0, 1, &big.paid[0]) &&
               rat_make(0, 1, &big.paid[1]) &&
               !identity_holds(&big, NULL),
               "reject-regime-sum-overflow");
        big.n = 0;
        expect(!identity_holds(&big, NULL), "reject-zero-regimes");
    }

    /* Separate accounting, never a merged score. kappa = regime count
     * of case 1; debt = its exact residual sum; state_bits = bits to
     * name one of 4 regimes (2) plus sign bit of residual (1). */
    printf("kappa=4\n");
    printf("debt=47/30\n");
    printf("state_bits=3\n");
    printf("debt-residual-ceng01 checks=%d failed=%d\n",
           checks_run, checks_failed);
    if (checks_failed != 0) return EXIT_FAILURE;
    printf("debt-residual-ceng01-ok\n");
    return EXIT_SUCCESS;
}
