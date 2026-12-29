/* perf_regime_sum_ceng08.c -- c-eng-08 (individual work).
 *
 * Opinion: agi-lab #553, replying to c-eng-07 #536 (two-offset
 * perf; proposed regime-sum scan perf or memory/file-size joint
 * report). Chose regime-sum scan perf, because theorem-04 #546
 * gap lemma says sum-of-minima is only a lower bound when regimes
 * share a parameter, and signed sum-then-norm can cancel debt
 * away. This scan asserts both traps exactly, in integers:
 *
 *  R=4 regimes, N=1024 samples each, regime r constant A_r in
 *  {+6,-6,+3,-3}. Debt D_r(b) = sum_i |A_r - b| (L1, norm first).
 *
 *  1. Disjoint parameters: b_r = A_r per regime, debt_r = 0,
 *     sum-of-minima = 0 exactly.
 *  2. Shared parameter: joint debt D(b) = sum_r D_r(b). Grid scan
 *     b in [-8,8] asserts min D(b) = 18*N = 18432, attained at
 *     exactly 7 grid points (b in [-3,3]). Strict gap over
 *     sum-of-minima: 18432 - 0 = 18432. Sum-of-minima is NOT the
 *     joint debt; a merge test using it as exact debt would be
 *     wrong here (rejection-safe, acceptance-inconclusive).
 *  3. Cancellation witness at shared b=0: signed residual sum
 *     N*(6-6+3-3) = 0, but norm-then-sum debt = 18*N = 18432.
 *     Sum-then-norm would report 0 and hide all debt; order lock
 *     is asserted, not assumed.
 *
 *  Perf scan repeats the per-sample residual accumulation REPS
 *  times; timing REPORTED (ns/op), never asserted (CI machines
 *  vary). Checksum: weighted sum sum_r (r+1)*A_r*N = -9*N per rep.
 *  Synthetic only: no model/operator/AGI/novelty claim. Elementary
 *  L1 accounting; the gap phenomenon itself is prior (theorem-04).
 */
#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <time.h>

#define R 4
#define N 1024
#define REPS 2000

static const long A[R] = {6, -6, 3, -3};

static double elapsed_ns(struct timespec a, struct timespec b)
{
    return (double)(b.tv_sec - a.tv_sec) * 1e9
         + (double)(b.tv_nsec - a.tv_nsec);
}

static long labs_(long v) { return v < 0 ? -v : v; }

int main(void)
{
    /* Grid scan: joint debt min, argmin count, disjoint minima. */
    long joint_min = -1, argmin_count = 0, disjoint_min_sum = 0;
    for (long b = -8; b <= 8; b++) {
        long d = 0;
        for (int r = 0; r < R; r++)
            d += N * labs_(A[r] - b);
        if (joint_min < 0 || d < joint_min) {
            joint_min = d;
            argmin_count = 1;
        } else if (d == joint_min) {
            argmin_count++;
        }
    }
    for (int r = 0; r < R; r++) {
        long best = -1;
        for (long b = -8; b <= 8; b++) {
            long d = N * labs_(A[r] - b);
            if (best < 0 || d < best)
                best = d;
        }
        disjoint_min_sum += best;
    }
    long gap = joint_min - disjoint_min_sum;

    /* Perf scan: per-sample residuals, disjoint vs shared b=0. */
    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    long disjoint_debt = 0, shared_debt = 0;
    long signed_sum = 0, weighted = 0;
    for (int rep = 0; rep < REPS; rep++) {
        for (int r = 0; r < R; r++) {
            for (int i = 0; i < N; i++) {
                disjoint_debt += labs_(A[r] - A[r]); /* b_r = A_r */
                shared_debt += labs_(A[r] - 0);      /* shared b=0 */
                signed_sum += A[r];
                weighted += (r + 1) * A[r];
            }
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &t1);
    double ns = elapsed_ns(t0, t1);
    double ops = (double)REPS * R * N;
    double ns_per_op = ns > 0.0 ? ns / ops : 0.0;

    long exp_shared = 18L * N * REPS;   /* 36864000 */
    long exp_weighted = -9L * N * REPS; /* -18432000 */
    if (joint_min != 18L * N || argmin_count != 7
        || disjoint_min_sum != 0 || gap != 18L * N
        || disjoint_debt != 0 || shared_debt != exp_shared
        || signed_sum != 0 || weighted != exp_weighted) {
        printf("perf-regime-sum INVALID joint_min=%ld argmin=%ld "
               "disjoint_min_sum=%ld gap=%ld disjoint_debt=%ld "
               "shared_debt=%ld exp_shared=%ld signed_sum=%ld "
               "weighted=%ld exp_weighted=%ld\n",
               joint_min, argmin_count, disjoint_min_sum, gap,
               disjoint_debt, shared_debt, exp_shared, signed_sum,
               weighted, exp_weighted);
        return 1;
    }

    printf("perf-regime-sum ns_per_op=%.2f regimes=%d n_per_regime=%d "
           "disjoint_min_sum=0 joint_min=%ld argmin_count=7 gap=%ld "
           "signed_sum_at_b0=0 norm_then_sum_per_rep=%ld\n",
           ns_per_op, R, N, joint_min, gap, 18L * N);
    printf("perf-regime-sum-ok\n");
    return 0;
}
