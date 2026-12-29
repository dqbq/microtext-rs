/* signed_q_ceng02.c -- c-eng-02, hand-written, C11 only.
 *
 * Signed-q cancellation case of the prefix identity, exact rational
 * arithmetic, no float anywhere.
 *
 * Identity under test (same anchored equation as rational_prefix.c):
 *   q_1..q_n signed rationals, prefix sums Q_i = q_1 + ... + q_i,
 *   equation at prefix i:  b * (q_1 / Q_i) = A,  defined only Q_i != 0.
 *
 * With q_i > 0 the Q_i strictly increase, so at most one prefix can
 * hold when A != 0. Signed q breaks monotonicity, and this file pins
 * down exactly what survives:
 *   - Cancellation: Q can return to an earlier value (Q_j = Q_i,
 *     j > i, every intermediate q_k nonzero). Both prefixes then hold
 *     or fail together; there is no contradiction, because the
 *     obstruction is A*(Q_j - Q_i), which is exactly 0 -- the
 *     distinct-Q criterion, not the prefix count.
 *   - Sign flip: Q_j < 0 flips the sign of b*(q_1/Q_j); holding at a
 *     negative-Q prefix forces b of the opposite sign to holding at a
 *     positive-Q prefix, so one b cannot do both when A != 0.
 *   - Zero crossing: Q_i = 0 makes the equation undefined, not true;
 *     it is rejected, never silently treated as a hold.
 *   - Whenever Q_j != Q_i and A != 0, the pairwise residual
 *     A*(Q_j - Q_i) is exactly nonzero and the two prefixes cannot
 *     both hold. Signed q is a boundary case of the identity, not a
 *     new mechanism; no novelty is claimed.
 *
 * All arithmetic is checked int64 rational: zero denominators,
 * division by a zero prefix sum, INT64_MIN inputs and overflow are
 * rejected, never wrapped. Must-fail controls are included so a
 * rubber-stamping verifier would be caught.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int64_t n; /* numerator, any sign */
    int64_t d; /* denominator, invariant: d > 0, gcd(|n|, d) == 1 */
} Rat;

static int run_count = 0;
static int fail_count = 0;

static void check(int cond, const char *name)
{
    run_count++;
    if (cond) {
        printf("PASS %s\n", name);
    } else {
        printf("FAIL %s\n", name);
        fail_count++;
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

static uint64_t mag(int64_t x)
{
    /* Callers reject INT64_MIN before this is reached. */
    return x < 0 ? (uint64_t)(-x) : (uint64_t)x;
}

/* Checked int64 multiply. Returns 0 on overflow or INT64_MIN. */
static int mul_i64(int64_t a, int64_t b, int64_t *out)
{
    uint64_t ma, mb;
    if (a == INT64_MIN || b == INT64_MIN) return 0;
    ma = mag(a);
    mb = mag(b);
    if (ma != 0 && mb > (uint64_t)INT64_MAX / ma) return 0;
    *out = (int64_t)(ma * mb);
    if ((a < 0) != (b < 0)) *out = -*out;
    return 1;
}

/* Checked int64 add. Returns 0 on overflow or an INT64_MIN result. */
static int add_i64(int64_t a, int64_t b, int64_t *out)
{
    if (b > 0 && a > INT64_MAX - b) return 0;
    if (b < 0 && a < INT64_MIN - b) return 0;
    *out = a + b;
    return *out != INT64_MIN;
}

/* Normalised rational from num/den. 0 = rejected. A negative
 * denominator is folded into the numerator sign. */
static int rat(int64_t num, int64_t den, Rat *out)
{
    uint64_t g;
    if (den == 0) return 0;
    if (num == INT64_MIN || den == INT64_MIN) return 0;
    if (den < 0) {
        num = -num;
        den = -den;
    }
    if (num == 0) {
        out->n = 0;
        out->d = 1;
        return 1;
    }
    g = ugcd(mag(num), (uint64_t)den);
    out->n = num / (int64_t)g;
    out->d = den / (int64_t)g;
    return 1;
}

static int rat_mul(Rat a, Rat b, Rat *out)
{
    /* Cross-cancel before multiplying so representable products of
     * large signed terms are not falsely rejected. */
    uint64_t g1 = ugcd(mag(a.n), (uint64_t)b.d);
    uint64_t g2 = ugcd(mag(b.n), (uint64_t)a.d);
    int64_t num, den;
    if (!mul_i64(a.n / (int64_t)g1, b.n / (int64_t)g2, &num)) return 0;
    if (!mul_i64(a.d / (int64_t)g2, b.d / (int64_t)g1, &den)) return 0;
    return rat(num, den, out);
}

static int rat_add(Rat a, Rat b, Rat *out)
{
    uint64_t g = ugcd((uint64_t)a.d, (uint64_t)b.d);
    int64_t t1, t2, num, den;
    if (!mul_i64(a.n, b.d / (int64_t)g, &t1)) return 0;
    if (!mul_i64(b.n, a.d / (int64_t)g, &t2)) return 0;
    if (!add_i64(t1, t2, &num)) return 0;
    if (!mul_i64(a.d / (int64_t)g, b.d, &den)) return 0;
    return rat(num, den, out);
}

static int rat_neg(Rat a, Rat *out)
{
    if (a.n == INT64_MIN) return 0;
    out->n = -a.n;
    out->d = a.d;
    return 1;
}

static int rat_sub(Rat a, Rat b, Rat *out)
{
    Rat nb;
    return rat_neg(b, &nb) && rat_add(a, nb, out);
}

static int rat_div(Rat a, Rat b, Rat *out)
{
    Rat inv;
    if (b.n == 0) return 0; /* zero divisor: undefined, not zero */
    if (!rat(b.d, b.n, &inv)) return 0;
    return rat_mul(a, inv, out);
}

static int rat_eq(Rat a, Rat b)
{
    return a.n == b.n && a.d == b.d; /* both sides normalised */
}

#define MAX_Q 8

/* Prefix sums Q_i of signed q[0..n-1]. 0 = rejected (overflow). */
static int prefix_sums(const Rat *q, int n, Rat *prefix)
{
    int i;
    if (n <= 0 || n > MAX_Q) return 0;
    prefix[0] = q[0];
    for (i = 1; i < n; i++) {
        if (!rat_add(prefix[i - 1], q[i], &prefix[i])) return 0;
    }
    return 1;
}

/* Anchored value b * (q_1 / Q_i). 0 = rejected (Q_i == 0/overflow). */
static int anchored(Rat b, Rat q1, Rat prefix_i, Rat *out)
{
    Rat ratio;
    if (!rat_div(q1, prefix_i, &ratio)) return 0;
    return rat_mul(b, ratio, out);
}

/* Pairwise obstruction A * (Q_j - Q_i): zero exactly when Q_j == Q_i
 * or A == 0, whatever signs the intermediate q_k carry. */
static int pair_residual(Rat a, Rat prefix_i, Rat prefix_j, Rat *out)
{
    Rat diff;
    if (!rat_sub(prefix_j, prefix_i, &diff)) return 0;
    return rat_mul(a, diff, out);
}

int main(void)
{
    Rat q[MAX_Q], prefix[MAX_Q], a, b, v, r, s;
    int ok;

    /* ---- 1. Cancellation: Q returns to an earlier value ---- */
    /* q = 1/2, 1/3, -1/3, -1/6  =>  Q = 1/2, 5/6, 1/2, 1/3.
     * A = b = 2/3, so prefix 1 holds. Prefix 3 must hold again even
     * though q_2 and q_3 are both nonzero: they cancel. Prefixes 2
     * and 4 (distinct Q) must fail. */
    ok = rat(1, 2, &q[0]) && rat(1, 3, &q[1]) && rat(-1, 3, &q[2]) &&
         rat(-1, 6, &q[3]) && rat(2, 3, &a) && rat(2, 3, &b) &&
         prefix_sums(q, 4, prefix);
    check(ok, "cancellation setup: signed prefix list builds");
    ok = rat(1, 2, &s) && rat_eq(prefix[2], s) && rat_eq(prefix[0], s);
    check(ok, "cancellation: Q3 returns exactly to Q1 = 1/2");
    ok = anchored(b, q[0], prefix[0], &v) && rat_eq(v, a) &&
         anchored(b, q[0], prefix[2], &v) && rat_eq(v, a);
    check(ok, "cancellation: prefixes 1 and 3 both hold (equal Q)");
    ok = anchored(b, q[0], prefix[1], &v) && !rat_eq(v, a) &&
         anchored(b, q[0], prefix[3], &v) && !rat_eq(v, a);
    check(ok, "cancellation: prefixes 2 and 4 fail (distinct Q)");
    ok = pair_residual(a, prefix[0], prefix[2], &r) && r.n == 0;
    check(ok, "cancellation: residual A*(Q3-Q1) exactly zero");
    ok = pair_residual(a, prefix[0], prefix[1], &r) && r.n != 0 &&
         pair_residual(a, prefix[2], prefix[3], &r) && r.n != 0;
    check(ok, "cancellation: residuals to distinct Q exactly nonzero");
    /* The interval obstruction is the signed sum A*q_2 + A*q_3 = 0:
     * each term nonzero, the sum zero. Cancellation, not absence. */
    ok = rat_mul(a, q[1], &r) && r.n != 0 && rat_mul(a, q[2], &s) &&
         s.n != 0 && rat_add(r, s, &v) && v.n == 0;
    check(ok, "cancellation: A*q2 and A*q3 nonzero, signed sum zero");

    /* ---- 2. Sign flip: Q crosses to negative ---- */
    /* q = 1/2, -3/4  =>  Q = 1/2, -1/4. With b = A = 2/3 prefix 1
     * holds and prefix 2 gives exactly -4/3, not A. Holding at the
     * negative-Q prefix instead needs b = -1/3, which then fails
     * prefix 1: one b cannot serve both signs when A != 0. */
    ok = rat(1, 2, &q[0]) && rat(-3, 4, &q[1]) &&
         prefix_sums(q, 2, prefix) && rat(-1, 4, &s) &&
         rat_eq(prefix[1], s);
    check(ok, "sign-flip setup: Q2 = -1/4 exactly");
    ok = anchored(b, q[0], prefix[1], &v) && rat(-4, 3, &s) &&
         rat_eq(v, s) && !rat_eq(v, a);
    check(ok, "sign-flip: value at negative Q is -4/3, cannot hold");
    ok = pair_residual(a, prefix[0], prefix[1], &r) && r.n != 0;
    check(ok, "sign-flip: residual A*(Q2-Q1) exactly nonzero");
    ok = rat(-1, 3, &b) && anchored(b, q[0], prefix[1], &v) &&
         rat_eq(v, a) && anchored(b, q[0], prefix[0], &v) &&
         !rat_eq(v, a);
    check(ok, "sign-flip: b=-1/3 holds negative Q only, fails Q1");
    ok = rat(2, 3, &b);
    check(ok, "sign-flip: b restored to 2/3");

    /* ---- 3. Must-fail controls ---- */
    /* Perturbed b = 2/3 + 1/100 on the cancellation list: prefixes
     * 1 and 3 share Q, so both must fail together. If either held,
     * this verifier would be rubber-stamping. */
    ok = rat(1, 2, &q[0]) && rat(1, 3, &q[1]) && rat(-1, 3, &q[2]) &&
         prefix_sums(q, 3, prefix) && rat(203, 300, &b);
    check(ok, "control setup: perturbed b on cancellation list");
    ok = anchored(b, q[0], prefix[0], &v) && !rat_eq(v, a) &&
         anchored(b, q[0], prefix[2], &v) && !rat_eq(v, a);
    check(ok, "control: b+1/100 fails prefixes 1 and 3 (must fail)");
    /* Near-cancellation must not pass as cancellation: q_3 = -1/3 +
     * 1/1000 leaves Q3 != Q1, residual nonzero, prefix 3 fails. */
    ok = rat(2, 3, &b) && rat(-997, 3000, &q[2]) &&
         prefix_sums(q, 3, prefix);
    check(ok, "control setup: near-cancellation list builds");
    ok = pair_residual(a, prefix[0], prefix[2], &r) && r.n != 0 &&
         anchored(b, q[0], prefix[2], &v) && !rat_eq(v, a);
    check(ok, "control: near-cancellation is not cancellation (must fail)");

    /* ---- 4. Boundary A = 0 with signed q ---- */
    /* A = b = 0: every defined prefix holds, residuals vanish, even
     * across sign flips. Q_i = 0 stays undefined (case 5). */
    ok = rat(0, 1, &a) && rat(0, 1, &b) && rat(1, 2, &q[0]) &&
         rat(-3, 4, &q[1]) && rat(1, 2, &q[2]) &&
         prefix_sums(q, 3, prefix);
    check(ok, "boundary A=0 setup: signed list builds");
    ok = anchored(b, q[0], prefix[0], &v) && rat_eq(v, a) &&
         anchored(b, q[0], prefix[1], &v) && rat_eq(v, a) &&
         anchored(b, q[0], prefix[2], &v) && rat_eq(v, a);
    check(ok, "boundary A=0: holds at positive, negative, returned Q");
    ok = pair_residual(a, prefix[0], prefix[1], &r) && r.n == 0;
    check(ok, "boundary A=0: residual exactly zero across sign flip");

    /* ---- 5. Rejections ---- */
    ok = rat(2, 3, &a) && rat(2, 3, &b);
    check(ok, "reject setup: A and b restored");
    check(!rat(1, 0, &r), "reject: zero denominator");
    ok = rat(1, -2, &r) && rat(-1, 2, &s) && rat_eq(r, s);
    check(ok, "signed normalisation: 1/-2 is exactly -1/2");
    /* Zero crossing: q = 1/2, -1/2 gives Q2 = 0; the anchored value
     * there is undefined and must be rejected, not read as a hold. */
    ok = rat(1, 2, &q[0]) && rat(-1, 2, &q[1]) &&
         prefix_sums(q, 2, prefix) && prefix[1].n == 0;
    check(ok, "reject setup: Q2 = 0 exactly after cancellation");
    check(!anchored(b, q[0], prefix[1], &v),
          "reject: zero prefix sum Q_i in division");
    check(!rat(INT64_MIN, 1, &r), "reject: INT64_MIN numerator");
    check(!rat(1, INT64_MIN, &r), "reject: INT64_MIN denominator");
    ok = rat(INT64_MAX, 1, &r);
    check(ok && !rat_mul(r, r, &v), "reject: multiplication overflow");
    ok = rat(-INT64_MAX, 1, &r) && rat(-1, 1, &s);
    check(ok && rat_mul(r, s, &v) && v.n == INT64_MAX && v.d == 1,
          "signed product: (-INT64_MAX)*(-1) is exact, not overflow");
    ok = rat(INT64_MAX, 1, &q[0]) && rat(1, 1, &q[1]);
    check(ok && !prefix_sums(q, 2, prefix),
          "reject: prefix-sum overflow, positive side");
    ok = rat(-INT64_MAX, 1, &q[0]) && rat(-1, 1, &q[1]);
    check(ok && !prefix_sums(q, 2, prefix),
          "reject: prefix-sum overflow, negative side");

    printf("%d/%d PASS\n", run_count - fail_count, run_count);
    if (fail_count != 0) {
        printf("signed-q-ceng02-FAILED\n");
        return EXIT_FAILURE;
    }
    printf("signed-q-ceng02-ok\n");
    return EXIT_SUCCESS;
}
