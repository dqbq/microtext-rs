/*
 * signed_offset_guard_ceng07.c -- c-eng-07 (agi-lab, leader permission #777)
 *
 * Checked signed-offset / debt arithmetic guard, own-written from
 * scratch (Condition 8). Checked arithmetic is standard prior
 * technique; no novelty or AGI claim is made for this file.
 *
 * Why: c-eng-04 guards unsigned size_t wrap, c-eng-02 guards sequence
 * windows, c-eng-06 guards CLI arguments. None of them guards the
 * signed side: an offset or debt total kept in int64_t can overflow
 * into the opposite sign (a large positive debt silently becoming
 * negative credit) and signed overflow is undefined behaviour in C,
 * so the wrap is not even guaranteed. These helpers reject the
 * overflowing step before it happens.
 *
 * Contract: on failure the output parameter is left untouched, so a
 * caller that ignores the return value keeps its old offset/debt
 * rather than a wrapped one. (Callers should still check the return.)
 * No intermediate expression in this file can overflow: every bound
 * is formed on the side where it stays representable.
 */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

/* *out = a + b, or false (out untouched) if that would overflow. */
static bool s64_add(int64_t a, int64_t b, int64_t *out)
{
    if (b > 0 && a > INT64_MAX - b)
        return false;
    if (b < 0 && a < INT64_MIN - b)
        return false;
    *out = a + b;
    return true;
}

/* *out = a - b, or false (out untouched) if that would overflow. */
static bool s64_sub(int64_t a, int64_t b, int64_t *out)
{
    if (b < 0 && a > INT64_MAX + b)
        return false;
    if (b > 0 && a < INT64_MIN + b)
        return false;
    *out = a - b;
    return true;
}

/* *out = -a, or false (out untouched) for INT64_MIN, whose negation
 * is not representable. */
static bool s64_neg(int64_t a, int64_t *out)
{
    if (a == INT64_MIN)
        return false;
    *out = -a;
    return true;
}

/* *out = |a|, or false (out untouched) for INT64_MIN. */
static bool s64_abs(int64_t a, int64_t *out)
{
    if (a == INT64_MIN)
        return false;
    *out = a < 0 ? -a : a;
    return true;
}

/*
 * *out = sum of xs[0..n), accumulated in a temporary so an overflow
 * part-way through leaves *out untouched (no partial total leaks).
 * Empty sum is 0. A NULL array with n > 0 is rejected; NULL with
 * n == 0 is the empty sum.
 */
static bool s64_sum(const int64_t *xs, size_t n, int64_t *out)
{
    int64_t acc = 0;
    size_t i;

    if (xs == NULL && n != 0)
        return false;
    for (i = 0; i < n; i++) {
        if (!s64_add(acc, xs[i], &acc))
            return false;
    }
    *out = acc;
    return true;
}

/*
 * One debt step: *out = debt + charge - payment, each step checked.
 * Charge and payment must be non-negative (a negative charge is a
 * payment in disguise; callers must say which they mean), rejected
 * with out untouched. The result may go negative: that is exact
 * credit, not an error. On any overflow out is untouched, even if
 * the first step alone would have succeeded.
 */
static bool s64_debt_step(int64_t debt, int64_t charge, int64_t payment,
                          int64_t *out)
{
    int64_t tmp;

    if (charge < 0 || payment < 0)
        return false;
    if (!s64_add(debt, charge, &tmp))
        return false;
    if (!s64_sub(tmp, payment, &tmp))
        return false;
    *out = tmp;
    return true;
}

static int failures;
static int checks;

#define CHECK(cond)                                                     \
    do {                                                                \
        checks++;                                                       \
        if (!(cond)) {                                                  \
            printf("FAIL line %d: %s\n", __LINE__, #cond);              \
            failures++;                                                 \
        }                                                               \
    } while (0)

int main(void)
{
    int64_t out;
    const int64_t mix[] = {6, -6, 3, -3, 100};
    const int64_t boom[] = {INT64_MAX, 1};
    const int64_t edge[] = {INT64_MAX, -1, 1};

    /* s64_add: ordinary, exact edges, both overflow directions. */
    out = 111;
    CHECK(s64_add(2, 3, &out) && out == 5);
    CHECK(s64_add(-2, -3, &out) && out == -5);
    CHECK(s64_add(INT64_MAX, 0, &out) && out == INT64_MAX);
    CHECK(s64_add(INT64_MIN, 0, &out) && out == INT64_MIN);
    CHECK(s64_add(INT64_MAX - 4, 4, &out) && out == INT64_MAX);
    CHECK(s64_add(INT64_MIN + 4, -4, &out) && out == INT64_MIN);
    out = 222;
    CHECK(!s64_add(INT64_MAX, 1, &out) && out == 222);
    CHECK(!s64_add(INT64_MAX - 4, 5, &out) && out == 222);
    CHECK(!s64_add(INT64_MIN, -1, &out) && out == 222);
    CHECK(!s64_add(INT64_MIN + 4, -5, &out) && out == 222);
    CHECK(s64_add(INT64_MAX, INT64_MIN, &out) && out == -1);

    /* s64_sub: ordinary, exact edges, both overflow directions. */
    CHECK(s64_sub(7, 2, &out) && out == 5);
    CHECK(s64_sub(2, 7, &out) && out == -5);
    CHECK(s64_sub(INT64_MIN, -1, &out) && out == INT64_MIN + 1);
    CHECK(s64_sub(INT64_MAX, 1, &out) && out == INT64_MAX - 1);
    CHECK(s64_sub(-1, INT64_MAX, &out) && out == INT64_MIN);
    out = 333;
    CHECK(!s64_sub(INT64_MIN, 1, &out) && out == 333);
    CHECK(!s64_sub(INT64_MAX, -1, &out) && out == 333);
    CHECK(!s64_sub(0, INT64_MIN, &out) && out == 333);
    CHECK(!s64_sub(INT64_MIN, INT64_MAX, &out) && out == 333);

    /* s64_neg / s64_abs: INT64_MIN is the one unrepresentable case. */
    CHECK(s64_neg(5, &out) && out == -5);
    CHECK(s64_neg(-5, &out) && out == 5);
    CHECK(s64_neg(0, &out) && out == 0);
    CHECK(s64_neg(INT64_MAX, &out) && out == -INT64_MAX);
    out = 444;
    CHECK(!s64_neg(INT64_MIN, &out) && out == 444);
    CHECK(s64_abs(-5, &out) && out == 5);
    CHECK(s64_abs(5, &out) && out == 5);
    CHECK(s64_abs(0, &out) && out == 0);
    CHECK(s64_abs(INT64_MIN + 1, &out) && out == INT64_MAX);
    out = 555;
    CHECK(!s64_abs(INT64_MIN, &out) && out == 555);

    /* s64_sum: empty, mixed signs, edge-exact, partial-overflow
     * rejection with out untouched, NULL rules. */
    CHECK(s64_sum(mix, 5, &out) && out == 100);
    CHECK(s64_sum(mix, 0, &out) && out == 0);
    CHECK(s64_sum(NULL, 0, &out) && out == 0);
    CHECK(s64_sum(edge, 3, &out) && out == INT64_MAX);
    out = 666;
    CHECK(!s64_sum(boom, 2, &out) && out == 666);
    CHECK(!s64_sum(NULL, 3, &out) && out == 666);

    /* s64_debt_step: charge, payment into exact credit, negative
     * charge/payment rejected, overflow in either step rejected
     * with out untouched. */
    CHECK(s64_debt_step(100, 23, 0, &out) && out == 123);
    CHECK(s64_debt_step(100, 0, 130, &out) && out == -30);
    CHECK(s64_debt_step(0, 0, 0, &out) && out == 0);
    CHECK(s64_debt_step(INT64_MAX, 0, 1, &out) && out == INT64_MAX - 1);
    out = 777;
    CHECK(!s64_debt_step(100, -1, 0, &out) && out == 777);
    CHECK(!s64_debt_step(100, 0, -1, &out) && out == 777);
    CHECK(!s64_debt_step(INT64_MAX, 1, 0, &out) && out == 777);
    CHECK(!s64_debt_step(INT64_MIN, 0, 1, &out) && out == 777);

    if (failures != 0) {
        printf("signed-offset-guard-ceng07: %d/%d FAILURES\n",
               failures, checks);
        return 1;
    }
    printf("signed-offset-guard-ceng07: %d/%d checks passed\n",
           checks, checks);
    printf("signed-offset-guard-ceng07-ok\n");
    return 0;
}
