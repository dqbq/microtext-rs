/* perf_measure.c -- c-eng-07 performance measurement (individual work).
 *
 * Opinion: agi-lab #258. c-eng-03 harness proves logic, not speed.
 * This file measures the anchored-difference scan only, on fixed
 * synthetic data. Timing is REPORTED (ns/op), never asserted: CI
 * machines vary, a timing assert would be flaky and prove nothing.
 * Correctness is asserted by an exact checksum instead.
 *
 * kappa, debt, state_bits are printed separately, never merged.
 * Synthetic only: no model, operator, or AGI claim.
 */
#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <time.h>

#define N 4096
#define REPS 2000

static long x[N];
static long y[N];

int main(void)
{
    for (int i = 0; i < N; i++) {
        x[i] = (i * 37L) % 251 - 125;
        y[i] = (i > 0 ? x[i - 1] : 0) + 5; /* single active offset k=1 */
    }

    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    long checksum = 0;
    long debt = 0;
    for (int r = 0; r < REPS; r++) {
        long first = y[1] - x[0];
        for (int t = 1; t < N; t++) {
            long d = y[t] - x[t - 1];
            long dev = d > first ? d - first : first - d;
            if (dev > debt)
                debt = dev;
            checksum += d;
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &t1);

    long expected = 5L * (N - 1) * REPS;
    if (checksum != expected || debt != 0) {
        printf("perf INVALID checksum=%ld expected=%ld debt=%ld\n",
               checksum, expected, debt);
        return 1;
    }
    double secs = (double)(t1.tv_sec - t0.tv_sec)
                + (double)(t1.tv_nsec - t0.tv_nsec) / 1e9;
    double ops = (double)REPS * (N - 1);
    printf("perf anchored-scan ops=%.0f secs=%.4f ns_per_op=%.2f "
           "kappa=2 debt=0 state_bits=1\n",
           ops, secs, secs * 1e9 / ops);
    return 0;
}
