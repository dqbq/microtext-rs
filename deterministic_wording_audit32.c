/* deterministic_wording_audit32.c -- audit-32, agi-lab.
 * Leader permission #2088, owner explicitly approved
 * clone work/push despite flags 2026-12-30. Opinion
 * posted in agi-lab as #2097 before this file. No
 * local build/test, CI is the judge.
 *
 * Finding: earlier wording guards judge identity
 * (audit-31 anonymity), maturity (audit-30), sampling
 * (audit-29) and the like. None judges run-variability
 * wording: a run with an unfixed random seed sold as
 * "deterministic", a same-machine rerun sold as
 * "reproducible", or "seeded" claimed when no
 * randomness exists at all. OPEN means only no match
 * identified in our audit, never novel.
 *
 * Decides only whether one run-variability claim is
 * publishable as worded. Facts are supplied by the
 * caller and judged as supplied: randomness_used,
 * seed_fixed (the seed, if any, is fixed rather than
 * drawn from time/entropy), nondet_ordering (parallel
 * completion order, unsorted hash iteration or the
 * like can change the output), env_dependent (clock,
 * locale, hardware or other environment can change
 * the output).
 *   - Plain claim: nothing required.
 *   - "Seeded": seed-reported evidence; randomness
 *     actually used and its seed fixed. With no
 *     randomness the wording is false, not weaker;
 *     with an unfixed seed it is contradicted however
 *     much evidence is reported.
 *   - "Repeatable" (same environment, rerun gives
 *     the same result): rerun-verified evidence; no
 *     unfixed randomness, no nondeterministic
 *     ordering. Environment dependence is allowed --
 *     that is exactly what "same environment" scopes.
 *   - "Reproducible" (an independent rerun, possibly
 *     elsewhere, gives the same result): rerun-
 *     verified, environment-described and source-
 *     pinned evidence; repeatable's fact conditions
 *     plus no environment dependence. A merely
 *     repeatable run is not reproducible.
 *   - "Deterministic" (output is a function of the
 *     inputs only): nondeterminism-audit evidence; no
 *     unfixed randomness, no nondeterministic
 *     ordering, no environment dependence. A fixed-
 *     seed PRNG is allowed -- it is a function of its
 *     seed -- which is why randomness alone does not
 *     contradict determinism, only unfixed randomness
 *     does.
 *   - "Bit-identical" (strongest): every evidence
 *     kind except that seed-reported is required only
 *     when randomness is used, and deterministic's
 *     fact conditions. Publishable bit-identical
 *     therefore licenses deterministic, reproducible
 *     and repeatable as worded, and seeded exactly
 *     when randomness is used.
 * Extra reported evidence never hurts. Evidence is
 * what is reported; facts are judged as supplied.
 *   - "Novel" wording never publishable; malformed
 *     rows refused, not judged: wording/evidence/
 *     novel/fact flags out of range.
 * Exhaustive grid: 6 wordings x 16 fact tuples
 * (2^4 fact flags) x 32 evidence masks x novel.
 * Row count, multiplied out in full: 6 x 16 = 96,
 * 96 x 32 = 3072, 3072 x 2 = 6144 rows, against an
 * oracle that restates the rules as a required-
 * evidence mask (conditional for bit-identical) plus
 * fact predicates, plus hand-computed fixtures.
 * Distinct from audit-31 (which identity handles may
 * survive), audit-30 (maturity ladder of the result)
 * and audit-29 (sample vs population): this is which
 * sources of run-to-run variation may survive under
 * each variability wording. Own code, libc only, no
 * Python. Determinism, seeding, repeatability and
 * reproducibility are classical prior art, surveyed
 * to avoid laundering, not claimed; no novelty/AGI
 * claim.
 * Limits: synthetic rows, runs nothing, caller
 * classifies the wording and supplies the facts
 * (whether a rerun truly matched, whether the audit
 * truly covered every entropy source, and whether
 * the pinned source is the source that ran are not
 * judged). Wording and fact invariants only; what
 * is NOT established by any publishable row: that
 * the next run will in fact match.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_SEEDED = 1, W_REPEATABLE = 2,
    W_REPRODUCIBLE = 3, W_DETERMINISTIC = 4,
    W_BIT_IDENTICAL = 5, W_COUNT = 6
};

/* Reported-evidence bits, reused as missing-evidence
 * bits in the verdict. */
enum evidence {
    E_SEED_REPORTED = 1u, E_RERUN_VERIFIED = 2u,
    E_ENV_DESCRIBED = 4u, E_SOURCE_PINNED = 8u,
    E_NONDET_AUDIT = 16u, E_ALL = 31u
};

/* Hard refusal reasons, above the evidence bits. */
enum reason {
    R_CONTRADICTED = 32u,  /* facts deny wording */
    R_NOVEL_WORDING = 64u,
    R_MALFORMED = 128u
};

struct claim {
    int wording;
    int randomness_used;
    int seed_fixed;
    int nondet_ordering;
    int env_dependent;
    unsigned evidence;
    int novel;
};

static int flag_ok(int v)
{
    return v == 0 || v == 1;
}

static int malformed(const struct claim *c)
{
    if (c->wording < 0 || c->wording >= W_COUNT
        || c->evidence > E_ALL
        || !flag_ok(c->novel)
        || !flag_ok(c->randomness_used)
        || !flag_ok(c->seed_fixed)
        || !flag_ok(c->nondet_ordering)
        || !flag_ok(c->env_dependent)) {
        return 1;
    }
    return 0;
}

static int unfixed_randomness(const struct claim *c)
{
    return c->randomness_used && !c->seed_fixed;
}

/* 0 = publishable as worded; otherwise missing-evidence
 * bits OR hard-reason bits. */
static unsigned audit_deterministic(const struct claim *c)
{
    unsigned verdict;

    if (malformed(c)) {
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
    case W_SEEDED:
        verdict = E_SEED_REPORTED & ~c->evidence;
        if (!c->randomness_used || !c->seed_fixed) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_REPEATABLE:
        verdict = E_RERUN_VERIFIED & ~c->evidence;
        if (unfixed_randomness(c) || c->nondet_ordering) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_REPRODUCIBLE:
        verdict = (E_RERUN_VERIFIED | E_ENV_DESCRIBED
                   | E_SOURCE_PINNED) & ~c->evidence;
        if (unfixed_randomness(c) || c->nondet_ordering
            || c->env_dependent) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_DETERMINISTIC:
        verdict = E_NONDET_AUDIT & ~c->evidence;
        if (unfixed_randomness(c) || c->nondet_ordering
            || c->env_dependent) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    default: /* W_BIT_IDENTICAL */
        verdict = (E_RERUN_VERIFIED | E_ENV_DESCRIBED
                   | E_SOURCE_PINNED | E_NONDET_AUDIT)
            & ~c->evidence;
        if (c->randomness_used) {
            verdict |= E_SEED_REPORTED & ~c->evidence;
        }
        if (unfixed_randomness(c) || c->nondet_ordering
            || c->env_dependent) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    }
}

/* Oracle: restates the rules as a required-evidence
 * mask per wording (seed-reported conditional on
 * randomness for bit-identical) plus fact predicates. */
static unsigned oracle(const struct claim *c)
{
    unsigned required;
    int holds;
    unsigned verdict;

    if (malformed(c)) {
        return R_MALFORMED
            | (c->novel == 1 ? R_NOVEL_WORDING : 0u);
    }
    if (c->novel == 1) {
        return R_NOVEL_WORDING;
    }
    switch (c->wording) {
    case W_SEEDED:
        required = E_SEED_REPORTED;
        holds = c->randomness_used && c->seed_fixed;
        break;
    case W_REPEATABLE:
        required = E_RERUN_VERIFIED;
        holds = !unfixed_randomness(c)
            && !c->nondet_ordering;
        break;
    case W_REPRODUCIBLE:
        required = E_RERUN_VERIFIED | E_ENV_DESCRIBED
            | E_SOURCE_PINNED;
        holds = !unfixed_randomness(c)
            && !c->nondet_ordering && !c->env_dependent;
        break;
    case W_DETERMINISTIC:
        required = E_NONDET_AUDIT;
        holds = !unfixed_randomness(c)
            && !c->nondet_ordering && !c->env_dependent;
        break;
    case W_BIT_IDENTICAL:
        required = E_RERUN_VERIFIED | E_ENV_DESCRIBED
            | E_SOURCE_PINNED | E_NONDET_AUDIT
            | (c->randomness_used ? E_SEED_REPORTED : 0u);
        holds = !unfixed_randomness(c)
            && !c->nondet_ordering && !c->env_dependent;
        break;
    default: /* W_PLAIN */
        required = 0u;
        holds = 1;
        break;
    }
    verdict = required & ~c->evidence;
    if (!holds) {
        verdict |= R_CONTRADICTED;
    }
    return verdict;
}

static int failures;

static void expect(const char *name, int wording,
                   int randomness_used, int seed_fixed,
                   int nondet_ordering, int env_dependent,
                   unsigned evidence, int novel,
                   unsigned want)
{
    struct claim c;
    unsigned got;

    c.wording = wording;
    c.randomness_used = randomness_used;
    c.seed_fixed = seed_fixed;
    c.nondet_ordering = nondet_ordering;
    c.env_dependent = env_dependent;
    c.evidence = evidence;
    c.novel = novel;
    got = audit_deterministic(&c);
    if (got != want) {
        printf("FAIL fixture %s got=%u want=%u\n",
               name, got, want);
        failures++;
    }
}

int main(void)
{
    int wi, novel, rows = 0;
    int randomness, seed, ordering, env;
    unsigned evidence, bit;

    for (wi = 0; wi < W_COUNT; wi++) {
        for (randomness = 0; randomness <= 1;
             randomness++) {
        for (seed = 0; seed <= 1; seed++) {
        for (ordering = 0; ordering <= 1; ordering++) {
        for (env = 0; env <= 1; env++) {
            for (evidence = 0u; evidence <= E_ALL;
                 evidence++) {
                for (novel = 0; novel <= 1; novel++) {
                    struct claim c;
                    unsigned got;

                    c.wording = wi;
                    c.randomness_used = randomness;
                    c.seed_fixed = seed;
                    c.nondet_ordering = ordering;
                    c.env_dependent = env;
                    c.evidence = evidence;
                    c.novel = novel;
                    got = audit_deterministic(&c);
                    rows++;
                    if (got != oracle(&c)) {
                        printf("FAIL oracle w=%d"
                               " r=%d s=%d o=%d e=%d"
                               " ev=%u novel=%d"
                               " got=%u want=%u\n",
                               wi, randomness, seed,
                               ordering, env, evidence,
                               novel, got, oracle(&c));
                        failures++;
                    }
                    if (novel == 1 && got == 0u) {
                        printf("FAIL novel"
                               " publishable\n");
                        failures++;
                    }
                    /* Bit-identical is the top rung:
                     * publishable bit-identical
                     * licenses deterministic,
                     * reproducible and repeatable as
                     * worded, and seeded exactly when
                     * randomness is used. */
                    if (got == 0u
                        && wi == W_BIT_IDENTICAL) {
                        static const int weaker[3] = {
                            W_DETERMINISTIC,
                            W_REPRODUCIBLE,
                            W_REPEATABLE
                        };
                        int k;

                        for (k = 0; k < 3; k++) {
                            struct claim d = c;

                            d.wording = weaker[k];
                            if (audit_deterministic(&d)
                                != 0u) {
                                printf("FAIL bit-id"
                                       " implies w=%d\n",
                                       weaker[k]);
                                failures++;
                            }
                        }
                        {
                            struct claim d = c;

                            d.wording = W_SEEDED;
                            if ((audit_deterministic(&d)
                                 == 0u)
                                != (randomness == 1)) {
                                printf("FAIL bit-id"
                                       " seeded iff"
                                       " randomness\n");
                                failures++;
                            }
                        }
                        if (ordering || env
                            || (randomness && !seed)) {
                            printf("FAIL bit-id"
                                   " invariant\n");
                            failures++;
                        }
                    }
                    /* Deterministic, with rerun /
                     * environment / source evidence
                     * also reported, licenses
                     * reproducible and repeatable. */
                    if (got == 0u
                        && wi == W_DETERMINISTIC) {
                        struct claim d = c;

                        d.evidence = evidence
                            | E_RERUN_VERIFIED
                            | E_ENV_DESCRIBED
                            | E_SOURCE_PINNED;
                        d.wording = W_REPRODUCIBLE;
                        if (audit_deterministic(&d)
                            != 0u) {
                            printf("FAIL deterministic"
                                   " implies"
                                   " reproducible\n");
                            failures++;
                        }
                        d.wording = W_REPEATABLE;
                        if (audit_deterministic(&d)
                            != 0u) {
                            printf("FAIL deterministic"
                                   " implies"
                                   " repeatable\n");
                            failures++;
                        }
                    }
                    /* Reproducible is never merely
                     * repeatable in disguise, and
                     * repeatable with environment
                     * dependence is never
                     * reproducible at full evidence. */
                    if (got == 0u
                        && wi == W_REPEATABLE && env) {
                        struct claim d = c;

                        d.wording = W_REPRODUCIBLE;
                        d.evidence = E_ALL;
                        if (audit_deterministic(&d)
                            == 0u) {
                            printf("FAIL repeatable"
                                   " sold as"
                                   " reproducible\n");
                            failures++;
                        }
                        d.wording = W_DETERMINISTIC;
                        if (audit_deterministic(&d)
                            == 0u) {
                            printf("FAIL repeatable"
                                   " sold as"
                                   " deterministic\n");
                            failures++;
                        }
                    }
                    /* Unfixed randomness blocks every
                     * variability wording except
                     * plain, at full evidence. */
                    if (randomness && !seed
                        && wi != W_PLAIN && novel == 0) {
                        struct claim d = c;

                        d.evidence = E_ALL;
                        if (audit_deterministic(&d)
                            == 0u) {
                            printf("FAIL unfixed"
                                   " randomness"
                                   " publishable w=%d\n",
                                   wi);
                            failures++;
                        }
                    }
                    /* Monotonicity: more reported
                     * evidence never unpublishes. */
                    if (got == 0u) {
                        for (bit = 1u;
                             bit <= E_NONDET_AUDIT;
                             bit <<= 1) {
                            struct claim d = c;

                            d.evidence = evidence | bit;
                            if (audit_deterministic(&d)
                                != 0u) {
                                printf("FAIL"
                                       " monotonicity"
                                       " w=%d ev=%u"
                                       " bit=%u\n",
                                       wi, evidence,
                                       bit);
                                failures++;
                            }
                        }
                    }
                }
            }
        }
        }
        }
        }
    }
    /* 6 x 16 x 32 x 2 = 6144 (see header). */
    if (rows != 6144) {
        printf("FAIL row count %d want 6144\n", rows);
        failures++;
    }

    /* Hand-computed fixtures. */
    expect("plain, unfixed randomness and all",
           W_PLAIN, 1, 0, 1, 1, 0u, 0, 0u);
    expect("seeded, fixed seed reported",
           W_SEEDED, 1, 1, 1, 1,
           E_SEED_REPORTED, 0, 0u);
    expect("seeded but no randomness exists",
           W_SEEDED, 0, 1, 0, 0, E_ALL, 0,
           R_CONTRADICTED);
    expect("seeded but seed drawn from entropy",
           W_SEEDED, 1, 0, 0, 0, E_ALL, 0,
           R_CONTRADICTED);
    expect("seeded, seed unreported",
           W_SEEDED, 1, 1, 0, 0, 0u, 0,
           E_SEED_REPORTED);
    expect("repeatable, env-dependent, rerun verified",
           W_REPEATABLE, 1, 1, 0, 1,
           E_RERUN_VERIFIED, 0, 0u);
    expect("repeatable but nondeterministic ordering",
           W_REPEATABLE, 0, 0, 1, 0, E_ALL, 0,
           R_CONTRADICTED);
    expect("repeatable, rerun unreported",
           W_REPEATABLE, 0, 0, 0, 1, 0u, 0,
           E_RERUN_VERIFIED);
    expect("reproducible, pinned and described",
           W_REPRODUCIBLE, 1, 1, 0, 0,
           E_RERUN_VERIFIED | E_ENV_DESCRIBED
               | E_SOURCE_PINNED,
           0, 0u);
    expect("reproducible but environment-dependent",
           W_REPRODUCIBLE, 0, 0, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("reproducible, source unpinned",
           W_REPRODUCIBLE, 0, 0, 0, 0,
           E_RERUN_VERIFIED | E_ENV_DESCRIBED, 0,
           E_SOURCE_PINNED);
    expect("deterministic, fixed-seed PRNG allowed",
           W_DETERMINISTIC, 1, 1, 0, 0,
           E_NONDET_AUDIT, 0, 0u);
    expect("deterministic but unfixed randomness",
           W_DETERMINISTIC, 1, 0, 0, 0, E_ALL, 0,
           R_CONTRADICTED);
    expect("deterministic, audit unreported",
           W_DETERMINISTIC, 0, 0, 0, 0, 0u, 0,
           E_NONDET_AUDIT);
    expect("bit-identical, no randomness, no seed owed",
           W_BIT_IDENTICAL, 0, 0, 0, 0,
           E_RERUN_VERIFIED | E_ENV_DESCRIBED
               | E_SOURCE_PINNED | E_NONDET_AUDIT,
           0, 0u);
    expect("bit-identical, randomness, seed unreported",
           W_BIT_IDENTICAL, 1, 1, 0, 0,
           E_RERUN_VERIFIED | E_ENV_DESCRIBED
               | E_SOURCE_PINNED | E_NONDET_AUDIT,
           0, E_SEED_REPORTED);
    expect("bit-identical, randomness, seed reported",
           W_BIT_IDENTICAL, 1, 1, 0, 0, E_ALL, 0, 0u);
    expect("bit-identical but ordering nondet",
           W_BIT_IDENTICAL, 0, 0, 1, 0, E_ALL, 0,
           R_CONTRADICTED);
    expect("novel deterministic claim, otherwise ok",
           W_DETERMINISTIC, 0, 0, 0, 0, E_ALL, 1,
           R_NOVEL_WORDING);
    expect("malformed wording",
           W_COUNT, 0, 0, 0, 0, E_ALL, 0,
           R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, 0, 0, 0, 0, E_ALL + 1u, 0,
           R_MALFORMED);
    expect("malformed fact flag",
           W_DETERMINISTIC, 0, 2, 0, 0, E_ALL, 0,
           R_MALFORMED);
    expect("malformed and novel",
           -1, 0, 0, 0, 0, E_ALL, 1,
           R_MALFORMED | R_NOVEL_WORDING);

    if (failures != 0) {
        printf("deterministic_wording_audit32: %d"
               " failure(s)\n", failures);
        return 1;
    }
    printf("deterministic_wording_audit32: ok (%d"
           " exhaustive rows vs oracle + fixtures)\n",
           rows);
    return 0;
}
