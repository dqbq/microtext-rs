/* perf_data_dependent_ceng09.c -- c-eng-09 (individual work).
 *
 * Opinion: agi-lab #580, replying to c-eng-08 #572 (loop-fold
 * timing flaw). If every loop input is a compile-time constant,
 * the compiler may fold/eliminate the timed work, so ns/op from
 * such a loop cannot support a performance claim.
 *
 * This slice removes that specific flaw, and claims no more:
 *  - seed, n and reps come from argv (runtime data, unknown at
 *    compile time); missing/invalid arguments exit 2.
 *  - samples a_i in [-8,8] vary per index via a seeded LCG, so
 *    the per-sample sum is not N times one constant.
 *  - b is also derived from the runtime seed.
 * Exact integer asserts (no timing assert; CI machines vary):
 *  - forward timed accumulation over reps equals reps times a
 *    one-pass reverse-order recomputation, for L1 debt
 *    sum_i |a_i-b|, signed sum sum_i a_i, and index-weighted
 *    checksum sum_i (i+1)*a_i.
 *  - triangle bound: debt >= |signed - n*b| (norm-then-sum is
 *    not hidden by cancellation), debt <= 16*n, and parity
 *    debt%2 == |signed - n*b|%2.
 * Timing is reported only. Synthetic accounting only: no model,
 * operator, novelty or performance-superiority claim.
 */
#define _POSIX_C_SOURCE 199309L
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_N 8192
#define MAX_REPS 100000

static long long llabs_(long long v) { return v < 0 ? -v : v; }

static double elapsed_ns(struct timespec a, struct timespec b)
{
    return (double)(b.tv_sec - a.tv_sec) * 1e9
         + (double)(b.tv_nsec - a.tv_nsec);
}

static int parse_long(const char *s, long lo, long hi, long *out)
{
    char *end = NULL;
    long v;
    if (!s || !*s)
        return 0;
    v = strtol(s, &end, 10);
    if (!end || *end != '\0' || v < lo || v > hi)
        return 0;
    *out = v;
    return 1;
}

int main(int argc, char **argv)
{
    long seed_in, n_in, reps_in;
    static long a[MAX_N];
    uint32_t state;
    long b, n, reps;
    long long debt_one = 0, signed_one = 0, weighted_one = 0;
    long long debt = 0, signed_sum = 0, weighted = 0;
    struct timespec t0, t1;
    double ns, ops, ns_per_op;

    if (argc != 4
        || !parse_long(argv[1], 1, 2000000000L, &seed_in)
        || !parse_long(argv[2], 1, MAX_N, &n_in)
        || !parse_long(argv[3], 1, MAX_REPS, &reps_in)) {
        fprintf(stderr,
                "usage: %s <seed 1..2000000000> <n 1..%d> "
                "<reps 1..%d>\n", argv[0], MAX_N, MAX_REPS);
        return 2;
    }
    n = n_in;
    reps = reps_in;
    b = (seed_in % 5) - 2;

    state = (uint32_t)seed_in;
    for (long i = 0; i < n; i++) {
        state = state * 1664525u + 1013904223u;
        a[i] = (long)((state >> 24) % 17u) - 8;
    }

    /* Independent one-pass recomputation, reverse order. */
    for (long i = n - 1; i >= 0; i--) {
        debt_one += llabs_((long long)a[i] - b);
        signed_one += a[i];
        weighted_one += (long long)(i + 1) * a[i];
    }

    clock_gettime(CLOCK_MONOTONIC, &t0);
    for (long rep = 0; rep < reps; rep++) {
        for (long i = 0; i < n; i++) {
            debt += llabs_((long long)a[i] - b);
            signed_sum += a[i];
            weighted += (long long)(i + 1) * a[i];
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &t1);
    ns = elapsed_ns(t0, t1);
    ops = (double)reps * (double)n;
    ns_per_op = ns > 0.0 ? ns / ops : 0.0;

    if (debt != (long long)reps * debt_one
        || signed_sum != (long long)reps * signed_one
        || weighted != (long long)reps * weighted_one
        || debt_one < llabs_(signed_one - (long long)n * b)
        || debt_one > 16LL * n
        || (debt_one & 1LL)
               != (llabs_(signed_one - (long long)n * b) & 1LL)) {
        printf("perf-data-dependent INVALID seed=%ld n=%ld reps=%ld "
               "b=%ld debt=%lld debt_one=%lld signed=%lld "
               "signed_one=%lld weighted=%lld weighted_one=%lld\n",
               seed_in, n, reps, b, debt, debt_one, signed_sum,
               signed_one, weighted, weighted_one);
        return 1;
    }

    printf("perf-data-dependent ns_per_op=%.2f seed=%ld n=%ld "
           "reps=%ld b=%ld debt_one=%lld signed_one=%lld "
           "weighted_one=%lld\n",
           ns_per_op, seed_in, n, reps, b, debt_one, signed_one,
           weighted_one);
    printf("perf-data-dependent-ok\n");
    return 0;
}
