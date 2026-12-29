/* retry_budget_ceng08.c -- c-eng-08, agi-lab.
 * Opinion #832 (reply to data-04 #824), leader permission ~#829.
 *
 * Retry/backoff budget guard. A retry schedule is the list of waits
 * before each retry (delays[i] = wait before retry i+1, in ms), so
 * total attempts = 1 initial + n retries. A policy caps attempts,
 * any single wait, and the total wait. The schedule must also be
 * non-decreasing (backoff never shrinks; equal waits are allowed)
 * and every wait must be positive (a zero wait is a hot retry loop,
 * not backoff). Giving up immediately (n == 0) is legal.
 *
 * Distinct from data-04 split ranges, data-01 duplicate rows,
 * data-02 row shape, c-eng-02 sequence window and c-eng-07 signed
 * offsets: this bounds how long a caller may keep retrying, with
 * overflow-safe total accounting (a wait near ULLONG_MAX flags
 * SINGLE and TOTAL, it never wraps the sum back under the cap).
 * Returns a failure bitmask (0 = pass); all applicable bits are
 * reported, except NULL policy / NULL delays which return alone.
 *
 * Own code from scratch, libc only, no Python (Condition 8).
 * Retry budgets are standard prior technique; no novelty/AGI
 * claim. Limits: synthetic fixtures; it does not sleep, jitter,
 * read a clock, or prove any real caller honours the schedule it
 * declared. No local build; CI is the judge.
 */
#include <limits.h>
#include <stddef.h>
#include <stdio.h>

enum {
    RET_OK = 0,
    RET_BAD_POLICY = 1 << 0,  /* attempts cap 0, or single cap > total cap */
    RET_BAD_INPUT = 1 << 1,   /* delays NULL with n > 0 */
    RET_TOO_MANY = 1 << 2,    /* 1 + n exceeds attempts cap */
    RET_SINGLE = 1 << 3,      /* one wait exceeds single cap */
    RET_TOTAL = 1 << 4,       /* sum of waits exceeds total cap */
    RET_DECREASING = 1 << 5,  /* a wait is shorter than the previous */
    RET_ZERO = 1 << 6         /* a wait is zero (hot loop) */
};

struct policy {
    unsigned max_attempts;            /* initial try + retries */
    unsigned long long max_total_ms;  /* cap on sum of waits */
    unsigned long long max_single_ms; /* cap on any one wait */
};

static unsigned check_schedule(const struct policy *p,
                               const unsigned long long *delays,
                               size_t n)
{
    unsigned m = 0;
    unsigned long long sum = 0; /* invariant: sum <= max_total_ms */
    size_t i;

    if (p == NULL) return RET_BAD_POLICY;
    if (delays == NULL && n > 0) return RET_BAD_INPUT;
    if (p->max_attempts == 0 || p->max_single_ms > p->max_total_ms)
        m |= RET_BAD_POLICY;
    /* attempts = 1 + n > max_attempts, without computing 1 + n */
    if (n >= (size_t)p->max_attempts) m |= RET_TOO_MANY;

    for (i = 0; i < n; i++) {
        unsigned long long d = delays[i];
        if (d == 0) m |= RET_ZERO;
        if (d > p->max_single_ms) m |= RET_SINGLE;
        if (i > 0 && d < delays[i - 1]) m |= RET_DECREASING;
        /* Overflow-safe: only add while the cap still has room. */
        if (d > p->max_total_ms - sum) {
            m |= RET_TOTAL;
            sum = p->max_total_ms; /* saturate; later waits re-flag */
        } else {
            sum += d;
        }
    }
    return m;
}

static int checks = 0, failures = 0;

static void expect_eq(const char *name, unsigned got, unsigned want)
{
    checks++;
    if (got != want) {
        failures++;
        printf("FAIL %s: got mask %u want %u\n", name, got, want);
    }
}

#define N(a) (sizeof(a) / sizeof((a)[0]))

int main(void)
{
    static const struct policy p = {4, 10000, 6000};
    static const struct policy one_shot = {1, 10000, 6000};
    static const struct policy zero_attempts = {0, 10000, 6000};
    static const struct policy single_over_total = {4, 1000, 6000};
    static const struct policy zero_budget = {4, 0, 0};

    static const unsigned long long doubling[] = {100, 200, 400};
    static const unsigned long long one_wait[] = {100};
    static const unsigned long long flat[] = {100, 100, 100};
    static const unsigned long long single_at_cap[] = {6000};
    static const unsigned long long total_at_cap[] = {5000, 5000};
    static const unsigned long long exact_total[] = {2000, 3000, 5000};
    static const unsigned long long tiny[] = {1, 2, 3};
    static const unsigned long long too_many[] = {100, 200, 400, 800};
    static const unsigned long long single_over[] = {6001};
    static const unsigned long long total_over[] = {4000, 4000, 4000};
    static const unsigned long long total_over_by_one[] = {2000, 3000, 5001};
    static const unsigned long long two_at_single_cap[] = {6000, 6000};
    static const unsigned long long shrinking[] = {400, 200};
    static const unsigned long long shrink_at_end[] = {100, 200, 150};
    static const unsigned long long zero_wait[] = {0};
    static const unsigned long long zero_second[] = {100, 0};
    static const unsigned long long huge[] = {ULLONG_MAX};
    static const unsigned long long many_flat[] = {
        100, 100, 100, 100, 100, 100, 100, 100, 100, 100
    };

    expect_eq("doubling backoff passes",
              check_schedule(&p, doubling, N(doubling)), RET_OK);
    expect_eq("no retries is legal", check_schedule(&p, NULL, 0), RET_OK);
    expect_eq("one retry passes",
              check_schedule(&p, one_wait, N(one_wait)), RET_OK);
    expect_eq("flat waits are non-decreasing",
              check_schedule(&p, flat, N(flat)), RET_OK);
    expect_eq("single wait at cap passes",
              check_schedule(&p, single_at_cap, N(single_at_cap)), RET_OK);
    expect_eq("total at cap passes",
              check_schedule(&p, total_at_cap, N(total_at_cap)), RET_OK);
    expect_eq("exact total with rising waits passes",
              check_schedule(&p, exact_total, N(exact_total)), RET_OK);
    expect_eq("tiny waits pass", check_schedule(&p, tiny, N(tiny)), RET_OK);
    expect_eq("one-shot policy, no retry, passes",
              check_schedule(&one_shot, NULL, 0), RET_OK);

    expect_eq("four retries exceed four attempts",
              check_schedule(&p, too_many, N(too_many)), RET_TOO_MANY);
    expect_eq("one-shot policy rejects any retry",
              check_schedule(&one_shot, one_wait, N(one_wait)),
              RET_TOO_MANY);
    expect_eq("ten flat retries: attempts only, total fine",
              check_schedule(&p, many_flat, N(many_flat)), RET_TOO_MANY);
    expect_eq("single wait over cap",
              check_schedule(&p, single_over, N(single_over)), RET_SINGLE);
    expect_eq("total over cap, each wait legal",
              check_schedule(&p, total_over, N(total_over)), RET_TOTAL);
    expect_eq("total over cap by one ms",
              check_schedule(&p, total_over_by_one, N(total_over_by_one)),
              RET_TOTAL);
    expect_eq("two waits at single cap bust total only",
              check_schedule(&p, two_at_single_cap, N(two_at_single_cap)),
              RET_TOTAL);
    expect_eq("shrinking backoff rejected",
              check_schedule(&p, shrinking, N(shrinking)), RET_DECREASING);
    expect_eq("shrink at last step rejected",
              check_schedule(&p, shrink_at_end, N(shrink_at_end)),
              RET_DECREASING);
    expect_eq("zero wait is a hot loop",
              check_schedule(&p, zero_wait, N(zero_wait)), RET_ZERO);
    expect_eq("zero second wait: zero and decreasing",
              check_schedule(&p, zero_second, N(zero_second)),
              RET_ZERO | RET_DECREASING);
    expect_eq("huge wait flags single and total, no wrap",
              check_schedule(&p, huge, N(huge)), RET_SINGLE | RET_TOTAL);
    expect_eq("zero budget rejects a 1ms wait",
              check_schedule(&zero_budget, tiny, 1),
              RET_SINGLE | RET_TOTAL);
    expect_eq("attempts cap zero: bad policy and too many",
              check_schedule(&zero_attempts, one_wait, N(one_wait)),
              RET_BAD_POLICY | RET_TOO_MANY);
    expect_eq("single cap above total cap is bad policy",
              check_schedule(&single_over_total, one_wait, N(one_wait)),
              RET_BAD_POLICY);
    expect_eq("null policy", check_schedule(NULL, one_wait, 1),
              RET_BAD_POLICY);
    expect_eq("null delays with n>0", check_schedule(&p, NULL, 2),
              RET_BAD_INPUT);

    if (failures) {
        printf("c-eng-08 retry budget: %d/%d checks FAILED\n",
               failures, checks);
        return 1;
    }
    printf("c-eng-08 retry budget: %d checks passed\n", checks);
    printf("retry-budget-ceng08-ok\n");
    return 0;
}
