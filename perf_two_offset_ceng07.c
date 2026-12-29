/* perf_two_offset_ceng07.c -- c-eng-07 (individual work).
 *
 * Opinion: agi-lab #530, replying to lean-01 #504 (two-offset
 * boundary) and c-eng-02 #458 (signed-q cancellation). Builds on
 * perf_measure.c anchored-scan performance work (#258/#341).
 *
 * Question: what does it cost to scan, and does a single-offset
 * anchored scan hide a second active offset? Three scans on the
 * same fixed synthetic data, timing REPORTED (ns/op), never
 * asserted (CI machines vary); correctness asserted exactly:
 *
 *  1. single-offset data y[t]=x[t-1]+5: anchored difference is
 *     constant 5, debt=0, checksum=5*(N-1)*REPS.
 *  2. two-offset data y[t]=x[t-1]+x[t-2] under the WRONG single
 *     model: anchored difference d[t]=x[t-2], anchor x[0]=-125,
 *     debt=max|d-anchor|=250, violations=4077 per rep,
 *     checksum=-294 per rep. The scan must expose, not hide, the
 *     second offset.
 *  3. two-offset residual e[t]=y[t]-x[t-1]-x[t-2]=0 exactly.
 *
 * x[i]=(37*i)%251-125 spans [-125,125]; constants above are exact
 * for N=4096. kappa printed separately: single kappa=2, two-offset
 * target kappa=4 -- a cost label only, NOT a class-R
 * representability claim (lean-01: two-active is not representable
 * by one slot). Synthetic only: no model/operator/AGI/novelty claim.
 */
#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <time.h>

#define N 4096
#define REPS 2000

static long x[N];
static long y1[N]; /* single offset */
static long y2[N]; /* two offsets */

static double elapsed_ns(struct timespec a, struct timespec b)
{
    return (double)(b.tv_sec - a.tv_sec) * 1e9
         + (double)(b.tv_nsec - a.tv_nsec);
}

static double ns_per_op(double ns, double ops)
{
    return ns > 0.0 && ops > 0.0 ? ns / ops : 0.0;
}

int main(void)
{
    for (int i = 0; i < N; i++) {
        x[i] = (i * 37L) % 251 - 125;
        y1[i] = (i > 0 ? x[i - 1] : 0) + 5;
        y2[i] = (i > 0 ? x[i - 1] : 0) + (i > 1 ? x[i - 2] : 0);
    }

    /* 1. Single-offset anchored scan. */
    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    long sum1 = 0, debt1 = 0;
    for (int r = 0; r < REPS; r++) {
        long first = y1[1] - x[0];
        for (int t = 1; t < N; t++) {
            long d = y1[t] - x[t - 1];
            long dev = d > first ? d - first : first - d;
            if (dev > debt1)
                debt1 = dev;
            sum1 += d;
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &t1);
    double ns1 = elapsed_ns(t0, t1);

    /* 2. Two-offset data, wrong single model: must expose debt. */
    clock_gettime(CLOCK_MONOTONIC, &t0);
    long sum2 = 0, debt2 = 0, violations = 0;
    for (int r = 0; r < REPS; r++) {
        long first = y2[2] - x[1]; /* = x[0] = -125 */
        for (int t = 2; t < N; t++) {
            long d = y2[t] - x[t - 1]; /* = x[t-2] */
            long dev = d > first ? d - first : first - d;
            if (dev > debt2)
                debt2 = dev;
            if (dev != 0)
                violations++;
            sum2 += d;
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &t1);
    double ns2 = elapsed_ns(t0, t1);

    /* 3. Two-offset residual scan: exact zero. */
    clock_gettime(CLOCK_MONOTONIC, &t0);
    long sum3 = 0, maxabs3 = 0;
    for (int r = 0; r < REPS; r++) {
        for (int t = 2; t < N; t++) {
            long e = y2[t] - x[t - 1] - x[t - 2];
            long a = e < 0 ? -e : e;
            if (a > maxabs3)
                maxabs3 = a;
            sum3 += e;
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &t1);
    double ns3 = elapsed_ns(t0, t1);

    long exp1 = 5L * (N - 1) * REPS;
    long exp2 = -294L * REPS;
    long exp_viol = 4077L * REPS;
    if (sum1 != exp1 || debt1 != 0 || sum2 != exp2 || debt2 != 250
        || violations != exp_viol || sum3 != 0 || maxabs3 != 0) {
        printf("perf-two-offset INVALID sum1=%ld exp1=%ld debt1=%ld "
               "sum2=%ld exp2=%ld debt2=%ld violations=%ld exp_viol=%ld "
               "sum3=%ld maxabs3=%ld\n",
               sum1, exp1, debt1, sum2, exp2, debt2, violations,
               exp_viol, sum3, maxabs3);
        return 1;
    }

    double ops1 = (double)REPS * (N - 1);
    double ops2 = (double)REPS * (N - 2);
    printf("perf-two-offset single ns_per_op=%.2f kappa=2 debt=0 "
           "wrong-model ns_per_op=%.2f debt=250 violations_per_rep=4077 "
           "residual ns_per_op=%.2f kappa_target=4 residual_max=0\n",
           ns_per_op(ns1, ops1), ns_per_op(ns2, ops2),
           ns_per_op(ns3, ops2));
    printf("perf-two-offset-ok\n");
    return 0;
}
