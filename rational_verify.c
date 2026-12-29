/* rational_verify.c -- c-eng-10 exact rational verifier (individual).
 *
 * Verifies the denominator-clearing identity behind lean-09's
 * F4Unified core with exact rational arithmetic, never floating
 * point (rounding could hide a nonzero rigidity residual):
 *
 *     b * (q1 / q1)        = A
 *     b * (q1 / (q1 + q2)) = A        ==>   A * q2 = 0
 *
 * Cases: two active offsets (q1,q2 > 0, A != 0) cannot satisfy both
 * equations and the residual A*q2 is nonzero; boundary q2 = 0 and
 * boundary A = 0, b = 0 satisfy both exactly; a perturbed b is the
 * negative control and must fail; zero denominators and overflow
 * are rejected, never silently wrapped.
 *
 * Bounded domain: after cross-cancellation, multiplication operands
 * must have magnitude <= 3e9, so every product fits in int64.
 * Anything outside is reported as overflow, not approximated.
 * kappa, debt residual and state_bits print separately.
 * Deterministic, libc only, no model claim: this checks arithmetic
 * identities on fixed cases, it proves no theorem by itself. */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define MUL_BOUND 3000000000LL

typedef struct {
    int64_t num; /* any sign */
    int64_t den; /* always > 0, fraction reduced */
} Rat;

static uint64_t ugcd(uint64_t a, uint64_t b)
{
    while (b != 0) {
        uint64_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static uint64_t uabs64(int64_t x)
{
    return x < 0 ? (uint64_t)(-(x + 1)) + 1u : (uint64_t)x;
}

/* Build a reduced rational. Rejects den == 0 and INT64_MIN inputs. */
static bool rat_make(int64_t num, int64_t den, Rat *out)
{
    if (den == 0 || num == INT64_MIN || den == INT64_MIN)
        return false;
    if (num == 0) {
        out->num = 0;
        out->den = 1;
        return true;
    }
    if (den < 0) {
        num = -num;
        den = -den;
    }
    uint64_t g = ugcd(uabs64(num), (uint64_t)den);
    out->num = num / (int64_t)g;
    out->den = den / (int64_t)g;
    return true;
}

static bool checked_mul(int64_t a, int64_t b, int64_t *out)
{
    if (a > MUL_BOUND || a < -MUL_BOUND ||
        b > MUL_BOUND || b < -MUL_BOUND)
        return false; /* product would leave the proven int64 domain */
    *out = a * b;
    return true;
}

static bool checked_add(int64_t a, int64_t b, int64_t *out)
{
    if ((b > 0 && a > INT64_MAX - b) || (b < 0 && a < INT64_MIN - b))
        return false;
    *out = a + b;
    return true;
}

static bool rat_mul(Rat x, Rat y, Rat *out)
{
    /* Cross-cancel first so the bound check sees smallest operands. */
    uint64_t g1 = ugcd(uabs64(x.num), (uint64_t)y.den);
    uint64_t g2 = ugcd(uabs64(y.num), (uint64_t)x.den);
    int64_t n1 = x.num / (int64_t)g1;
    int64_t d2 = y.den / (int64_t)g1;
    int64_t n2 = y.num / (int64_t)g2;
    int64_t d1 = x.den / (int64_t)g2;
    int64_t num, den;
    if (!checked_mul(n1, n2, &num) || !checked_mul(d1, d2, &den))
        return false;
    return rat_make(num, den, out);
}

static bool rat_div(Rat x, Rat y, Rat *out)
{
    Rat inv;
    if (y.num == 0 || !rat_make(y.den, y.num, &inv))
        return false;
    return rat_mul(x, inv, out);
}

static bool rat_add(Rat x, Rat y, Rat *out)
{
    uint64_t g = ugcd((uint64_t)x.den, (uint64_t)y.den);
    int64_t xd = x.den / (int64_t)g;
    int64_t yd = y.den / (int64_t)g;
    int64_t t1, t2, num, den;
    if (!checked_mul(x.num, yd, &t1) || !checked_mul(y.num, xd, &t2) ||
        !checked_add(t1, t2, &num) || !checked_mul(xd, y.den, &den))
        return false;
    return rat_make(num, den, out);
}

static bool rat_eq(Rat x, Rat y)
{
    return x.num == y.num && x.den == y.den; /* both reduced */
}

typedef enum { VERIFY_INVALID, VERIFY_BOTH, VERIFY_NOT_BOTH } Verdict;

/* Check both prefix equations exactly; residual_out = A * q2. */
static Verdict verify_prefix(Rat b, Rat A, Rat q1, Rat q2, Rat *residual_out)
{
    Rat sum, ratio1, ratio2, lhs1, lhs2;
    if (!rat_add(q1, q2, &sum) || !rat_div(q1, q1, &ratio1) ||
        !rat_div(q1, sum, &ratio2) || !rat_mul(b, ratio1, &lhs1) ||
        !rat_mul(b, ratio2, &lhs2) || !rat_mul(A, q2, residual_out))
        return VERIFY_INVALID; /* zero denominator or overflow */
    return (rat_eq(lhs1, A) && rat_eq(lhs2, A)) ? VERIFY_BOTH
                                                 : VERIFY_NOT_BOTH;
}

static int fails = 0;

static void check(const char *name, bool cond)
{
    printf("%s: %s\n", name, cond ? "PASS" : "FAIL");
    if (!cond)
        fails++;
}

static Rat must(int64_t num, int64_t den)
{
    Rat r;
    if (!rat_make(num, den, &r)) {
        printf("internal: bad fixed rational %lld/%lld\n",
               (long long)num, (long long)den);
        exit(1);
    }
    return r;
}

int main(void)
{
    Rat residual;

    /* Normalisation: sign moves to numerator, fraction reduces. */
    check("normalise-6-over-neg8", rat_eq(must(6, -8), must(-3, 4)));
    check("reduce-2-over-4", rat_eq(must(2, 4), must(1, 2)));

    /* Two active offsets: both equations cannot hold, residual != 0. */
    Verdict v = verify_prefix(must(5, 7), must(5, 7),
                              must(2, 3), must(3, 5), &residual);
    check("two-active-not-both", v == VERIFY_NOT_BOTH);
    check("two-active-residual-nonzero", residual.num != 0);
    printf("  kappa=%d debt_residual=%lld/%lld state_bits=%d\n",
           4, (long long)residual.num, (long long)residual.den, 2);

    /* Boundary q2 = 0: inactive second slot, both hold exactly. */
    v = verify_prefix(must(5, 7), must(5, 7),
                      must(2, 3), must(0, 1), &residual);
    check("boundary-q2-zero-both", v == VERIFY_BOTH && residual.num == 0);

    /* Boundary A = 0, b = 0: zero target, both hold exactly. */
    v = verify_prefix(must(0, 1), must(0, 1),
                      must(2, 3), must(3, 5), &residual);
    check("boundary-A-zero-both", v == VERIFY_BOTH && residual.num == 0);

    /* Negative control: perturbed b must fail even at q2 = 0. */
    v = verify_prefix(must(6, 7), must(5, 7),
                      must(2, 3), must(0, 1), &residual);
    check("perturbed-b-control-fails", v == VERIFY_NOT_BOTH);

    /* Invalid inputs are rejected, never wrapped or approximated. */
    Rat tmp;
    check("zero-denominator-rejected", !rat_make(1, 0, &tmp));
    v = verify_prefix(must(5, 7), must(5, 7),
                      must(2, 3), must(-2, 3), &residual);
    check("q1-plus-q2-zero-rejected", v == VERIFY_INVALID);
    check("overflow-rejected",
          !rat_mul(must(4000000000LL, 1), must(4000000000LL, 1), &tmp));

    printf("rational-verify fails=%d\n", fails);
    return fails ? 1 : 0;
}
