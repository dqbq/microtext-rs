/* zero_failure_wording_audit23.c -- audit-23, agi-lab.
 * Opinion #1749, leader permission brainGAS #1741, owner
 * approved whole team / everyone pushes and explicitly
 * approved clone work/push despite flags 2026-12-30.
 * Fresh clone ~/workspace/audit23-microtext-1059 at
 * 70592fd; no local build/test, CI is the judge.
 *
 * Finding (plain read of dqbq/microtext-rs main): existing
 * audit guards cover comparative baseline (audit-17),
 * causal wording (audit-18), significance wording
 * (audit-19), percentage wording (audit-20), average
 * wording (audit-21) and rank wording (audit-22), among
 * others. None covers zero-failure wording: "no failures"
 * after 3 trials, "failure-free / never fails" from any
 * finite run, or "failure rate below 1 per mille" after
 * 100 clean trials all pass those gates. Zero observed
 * is not a zero rate. OPEN means only no match identified
 * in our audit, never novel.
 *
 * Decides only whether one zero-failure claim is
 * publishable as worded. Integers only: failures f,
 * trials n, claimed bound p per mille.
 *   - Plain claim: nothing required.
 *   - "0 failures in n" (observed): f == 0 and the
 *     denominator, time window and scope/conditions are
 *     reported. f > 0 contradicts the wording.
 *   - "Failure-free / never fails" (zero rate): never
 *     publishable from a finite sample, however large;
 *     a finite clean run bounds a rate, it does not
 *     prove it zero. This is the narrowing this guard
 *     exists to enforce.
 *   - "Rate below p per mille" (bounded): f == 0, all
 *     four evidence items reported, p >= 1, and the
 *     classical rule-of-three 95% upper bound for zero
 *     events, about 3/n as a fraction (3000/n per mille),
 *     fits inside the claim: 3000 <= p * n. So p = 1
 *     needs n >= 3000 clean trials, p = 30 needs n >= 100.
 *     f > 0 is refused here: a proper interval for
 *     f > 0 is out of scope, not approximated.
 *   - "Novel" wording never publishable; malformed rows
 *     refused: wording/evidence/novel out of range,
 *     n outside 1..1000000, f outside 0..n, p outside
 *     0..1000.
 * Extra reported evidence never hurts (checked).
 * Exhaustive grid: 4 wordings x 14 (f, n, p) tuples
 * x 16 evidence masks x novel. Row count, multiplied
 * out in full: 4 x 14 = 56, 56 x 16 = 896,
 * 896 x 2 = 1792 rows, against an oracle that restates
 * the rules as a required-evidence mask plus a
 * hard-reason table, plus hand-computed fixtures.
 * Distinct from audit-15 (how many cases evidence
 * covers), audit-19 (significance wording) and audit-22
 * (rank set/ties): this is what a zero count in a finite
 * sample does and does not license saying.
 * Own code, libc only, no Python. The rule of three is
 * classical prior art (standard biostatistics), surveyed
 * to avoid laundering, not claimed; no novelty/AGI
 * claim. Limits: synthetic rows, reads no registry or
 * claims file, caller classifies the wording and
 * supplies f/n/p, trial independence and identical
 * conditions are not judged, the 3/n bound is the usual
 * approximation (exact bound 1 - 0.05^(1/n) is slightly
 * smaller, so this guard is conservative, never lax),
 * and a publishable bounded claim can still rest on
 * unrepresentative trials -- wording and arithmetic
 * invariants only.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_OBSERVED = 1, W_ZERO_RATE = 2,
    W_BOUNDED = 3, W_COUNT = 4
};

/* Reported-evidence bits, reused as missing-evidence
 * bits in the verdict. */
enum evidence {
    E_DENOMINATOR = 1u, E_WINDOW = 2u, E_SCOPE = 4u,
    E_METHOD = 8u, E_ALL = 15u
};

/* Hard refusal reasons, above the evidence bits. */
enum reason {
    R_CONTRADICTED = 16u,  /* f > 0 under zero wording */
    R_ZERO_RATE = 32u,     /* finite sample, zero rate */
    R_BOUND = 64u,         /* 3000 > p * n, or p == 0 */
    R_NOVEL_WORDING = 128u,
    R_MALFORMED = 256u
};

struct claim {
    int wording;
    long failures;
    long trials;
    long bound_per_mille;
    unsigned evidence;
    int novel;
};

/* 0 = publishable as worded; otherwise missing-evidence
 * bits OR hard-reason bits. */
static unsigned audit_zero(const struct claim *c)
{
    unsigned required;
    unsigned verdict;

    if (c->wording < 0 || c->wording >= W_COUNT
        || c->evidence > E_ALL
        || (c->novel != 0 && c->novel != 1)
        || c->trials < 1 || c->trials > 1000000L
        || c->failures < 0 || c->failures > c->trials
        || c->bound_per_mille < 0
        || c->bound_per_mille > 1000L) {
        verdict = R_MALFORMED;
        if (c->novel == 1) {
            verdict |= R_NOVEL_WORDING;
        }
        return verdict;
    }
    if (c->novel == 1) {
        return R_NOVEL_WORDING;
    }

    switch (c->wording) {
    case W_PLAIN:
        return 0u;
    case W_OBSERVED:
        required = E_DENOMINATOR | E_WINDOW | E_SCOPE;
        verdict = required & ~c->evidence;
        if (c->failures > 0) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_ZERO_RATE:
        verdict = R_ZERO_RATE;
        if (c->failures > 0) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    default: /* W_BOUNDED */
        verdict = E_ALL & ~c->evidence;
        if (c->failures > 0) {
            verdict |= R_CONTRADICTED;
        }
        if (c->bound_per_mille < 1
            || 3000L > c->bound_per_mille * c->trials) {
            verdict |= R_BOUND;
        }
        return verdict;
    }
}

/* Oracle: restates the rules as a required-evidence mask
 * per wording plus a hard-reason table. */
static unsigned oracle(const struct claim *c)
{
    static const unsigned required[W_COUNT] = {
        0u,
        E_DENOMINATOR | E_WINDOW | E_SCOPE,
        0u,
        E_ALL
    };
    unsigned verdict;

    if (c->wording < 0 || c->wording >= W_COUNT
        || c->evidence > E_ALL
        || (c->novel != 0 && c->novel != 1)
        || c->trials < 1 || c->trials > 1000000L
        || c->failures < 0 || c->failures > c->trials
        || c->bound_per_mille < 0
        || c->bound_per_mille > 1000L) {
        return R_MALFORMED
            | (c->novel == 1 ? R_NOVEL_WORDING : 0u);
    }
    if (c->novel == 1) {
        return R_NOVEL_WORDING;
    }
    verdict = required[c->wording] & ~c->evidence;
    if (c->wording != W_PLAIN && c->failures > 0) {
        verdict |= R_CONTRADICTED;
    }
    if (c->wording == W_ZERO_RATE) {
        verdict |= R_ZERO_RATE;
    }
    if (c->wording == W_BOUNDED
        && (c->bound_per_mille < 1
            || c->bound_per_mille * c->trials < 3000L)) {
        verdict |= R_BOUND;
    }
    return verdict;
}

static int failures;

static void expect(const char *name, int wording,
                   long f, long n, long p,
                   unsigned evidence, int novel,
                   unsigned want)
{
    struct claim c;
    unsigned got;

    c.wording = wording;
    c.failures = f;
    c.trials = n;
    c.bound_per_mille = p;
    c.evidence = evidence;
    c.novel = novel;
    got = audit_zero(&c);
    if (got != want) {
        printf("FAIL fixture %s got=%u want=%u\n",
               name, got, want);
        failures++;
    }
}

int main(void)
{
    /* (f, n, p) tuples: clean runs at and below the
     * rule-of-three edges, contradicted rows, p == 0. */
    static const long tuples[][3] = {
        {0, 1, 1}, {0, 3, 1000}, {0, 99, 30},
        {0, 100, 29}, {0, 100, 30}, {0, 999, 3},
        {0, 1000, 3}, {0, 2999, 1}, {0, 3000, 1},
        {0, 1000000, 1}, {0, 100, 0}, {1, 100, 30},
        {5, 5, 1000}, {0, 10, 300}
    };
    const int tuple_count =
        (int)(sizeof tuples / sizeof tuples[0]);
    int wi, ti, novel, rows = 0;
    unsigned evidence, bit;

    for (wi = 0; wi < W_COUNT; wi++) {
        for (ti = 0; ti < tuple_count; ti++) {
            for (evidence = 0u; evidence <= E_ALL;
                 evidence++) {
                for (novel = 0; novel <= 1; novel++) {
                    struct claim c;
                    unsigned got;

                    c.wording = wi;
                    c.failures = tuples[ti][0];
                    c.trials = tuples[ti][1];
                    c.bound_per_mille = tuples[ti][2];
                    c.evidence = evidence;
                    c.novel = novel;
                    got = audit_zero(&c);
                    rows++;
                    if (got != oracle(&c)) {
                        printf("FAIL oracle w=%d t=%d"
                               " ev=%u novel=%d got=%u"
                               " want=%u\n", wi, ti,
                               evidence, novel, got,
                               oracle(&c));
                        failures++;
                    }
                    /* Novel wording never publishes. */
                    if (novel == 1 && got == 0u) {
                        printf("FAIL novel publishable\n");
                        failures++;
                    }
                    /* Zero rate never publishes from a
                     * finite sample, any size. */
                    if (wi == W_ZERO_RATE && got == 0u) {
                        printf("FAIL zero-rate"
                               " publishable\n");
                        failures++;
                    }
                    /* A publishable bounded claim is a
                     * clean run inside the bound. */
                    if (wi == W_BOUNDED && got == 0u
                        && (c.failures != 0
                            || c.bound_per_mille
                                   * c.trials < 3000L)) {
                        printf("FAIL bounded"
                               " invariant\n");
                        failures++;
                    }
                    /* A publishable observed claim is
                     * actually zero. */
                    if (wi == W_OBSERVED && got == 0u
                        && c.failures != 0) {
                        printf("FAIL observed"
                               " invariant\n");
                        failures++;
                    }
                    /* Monotonicity: more reported
                     * evidence never unpublishes. */
                    if (got == 0u) {
                        for (bit = 1u; bit <= E_METHOD;
                             bit <<= 1) {
                            struct claim d = c;
                            d.evidence = evidence | bit;
                            if (audit_zero(&d) != 0u) {
                                printf("FAIL"
                                       " monotonicity"
                                       " w=%d ev=%u"
                                       " bit=%u\n", wi,
                                       evidence, bit);
                                failures++;
                            }
                        }
                    }
                }
            }
        }
    }
    /* 4 x 14 x 16 x 2 = 1792 (see header). */
    if (rows != 1792) {
        printf("FAIL row count %d want 1792\n", rows);
        failures++;
    }

    /* Hand-computed fixtures. */
    expect("plain, nothing reported",
           W_PLAIN, 3, 10, 0, 0u, 0, 0u);
    expect("0 in 100, denominator/window/scope",
           W_OBSERVED, 0, 100, 0,
           E_DENOMINATOR | E_WINDOW | E_SCOPE, 0, 0u);
    expect("0 in 100, nothing reported",
           W_OBSERVED, 0, 100, 0, 0u, 0,
           E_DENOMINATOR | E_WINDOW | E_SCOPE);
    expect("0 in 3 is publishable as observed only",
           W_OBSERVED, 0, 3, 0, E_ALL, 0, 0u);
    expect("observed zero but f=1",
           W_OBSERVED, 1, 100, 0, E_ALL, 0,
           R_CONTRADICTED);
    expect("failure-free after 100 clean",
           W_ZERO_RATE, 0, 100, 0, E_ALL, 0, R_ZERO_RATE);
    expect("never fails after a million clean",
           W_ZERO_RATE, 0, 1000000, 0, E_ALL, 0,
           R_ZERO_RATE);
    expect("failure-free but f=1",
           W_ZERO_RATE, 1, 100, 0, E_ALL, 0,
           R_ZERO_RATE | R_CONTRADICTED);
    expect("below 30 per mille, 100 clean: 30*100=3000",
           W_BOUNDED, 0, 100, 30, E_ALL, 0, 0u);
    expect("below 29 per mille, 100 clean: 2900<3000",
           W_BOUNDED, 0, 100, 29, E_ALL, 0, R_BOUND);
    expect("below 1 per mille, 2999 clean refused",
           W_BOUNDED, 0, 2999, 1, E_ALL, 0, R_BOUND);
    expect("below 1 per mille, 3000 clean ok",
           W_BOUNDED, 0, 3000, 1, E_ALL, 0, 0u);
    expect("below 3 per mille, 1000 clean ok",
           W_BOUNDED, 0, 1000, 3, E_ALL, 0, 0u);
    expect("bounded, method unreported",
           W_BOUNDED, 0, 3000, 1,
           E_DENOMINATOR | E_WINDOW | E_SCOPE, 0,
           E_METHOD);
    expect("bounded p=0 is zero-rate in disguise",
           W_BOUNDED, 0, 1000000, 0, E_ALL, 0, R_BOUND);
    expect("bounded but f>0, interval out of scope",
           W_BOUNDED, 1, 100000, 30, E_ALL, 0,
           R_CONTRADICTED);
    expect("novel bounded claim, otherwise correct",
           W_BOUNDED, 0, 3000, 1, E_ALL, 1,
           R_NOVEL_WORDING);
    expect("malformed wording",
           W_COUNT, 0, 100, 30, E_ALL, 0, R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, 0, 100, 0, E_ALL + 1u, 0,
           R_MALFORMED);
    expect("f past n refused, not judged",
           W_OBSERVED, 6, 5, 0, E_ALL, 0, R_MALFORMED);
    expect("zero trials refused, not judged",
           W_OBSERVED, 0, 0, 0, E_ALL, 0, R_MALFORMED);
    expect("malformed and novel",
           -1, 0, 100, 30, E_ALL, 1,
           R_MALFORMED | R_NOVEL_WORDING);

    if (failures != 0) {
        printf("zero_failure_wording_audit23: %d"
               " failure(s)\n", failures);
        return 1;
    }
    printf("zero_failure_wording_audit23: ok (%d"
           " exhaustive rows vs oracle + fixtures)\n",
           rows);
    return 0;
}
