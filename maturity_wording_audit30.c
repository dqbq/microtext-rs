/* maturity_wording_audit30.c -- audit-30, agi-lab.
 * Leader permission #2003, owner explicitly approved
 * clone work/push despite flags 2026-12-30. Opinion
 * posted in agi-lab as #2012 before this file. Clone
 * ~/workspace/audit30-microtext-1315; no local
 * build/test, CI is the judge.
 *
 * Finding: earlier wording guards judge what a claim
 * is about (sample, majority, forecast, significance).
 * None judges how mature the underlying result is:
 * a prototype's preliminary numbers sold as
 * "established", a replicated-but-unproven result
 * sold as "proven", or a "proven" claim citing no
 * verification at all. OPEN means only no match
 * identified in our audit, never novel.
 *
 * Decides only whether one maturity-family claim is
 * publishable as worded. Integers only: stage
 * (0 untested, 1 prototype, 2 tested, 3 replicated,
 * 4 formally verified) and counterexamples (known
 * open counterexamples to the claim as scoped).
 *   - Plain claim: nothing required.
 *   - "Preliminary results suggest": limitations
 *     evidence; stage >= 1. Preliminary wording on a
 *     mature result is an underclaim, not a falsehood,
 *     and stays publishable; but stage 0 has no result
 *     to be preliminary about.
 *   - "Experimental, may change": limitations and
 *     scope evidence; stage >= 1. Something must exist
 *     to experiment with, and the reader must be told
 *     where it applies and what is not yet known.
 *   - "Established": test, replication and scope
 *     evidence; stage >= 3 and counterexamples == 0.
 *     Tested-once (stage 2) contradicts established
 *     however much evidence is reported, and one known
 *     counterexample contradicts it at any stage.
 *   - "Proven": verification-citation and scope
 *     evidence; stage == 4 and counterexamples == 0.
 *     Replication (stage 3) is not proof, and a proof
 *     claim citing no verification is missing evidence
 *     even when the stage is right. A test report is
 *     not required: a formal verification stands on
 *     its citation, not on trials.
 * Extra reported evidence never hurts. Evidence is
 * what is reported; stage and counterexamples are
 * supplied by the caller either way and judged as
 * supplied.
 *   - "Novel" wording never publishable; malformed
 *     rows refused, not judged: wording/evidence/
 *     novel out of range, stage outside 0..4,
 *     counterexamples outside 0..1000000.
 * Exhaustive grid: 5 wordings x 12 tuples x 32
 * evidence masks x novel. Row count, multiplied out
 * in full: 5 x 12 = 60, 60 x 32 = 1920, 1920 x 2 =
 * 3840 rows, against an oracle that restates the
 * rules as a required-evidence mask plus stage
 * predicates, plus hand-computed fixtures.
 * Distinct from audit-19 (significance wording),
 * audit-16 (existence vs construction) and audit-06
 * (claim boundary/scope widening): this is the
 * maturity ladder of the result itself, and which
 * rung each wording needs. Own code, libc only, no
 * Python. Maturity levels, replication and formal
 * verification are classical prior art, surveyed to
 * avoid laundering, not claimed; no novelty/AGI
 * claim.
 * Limits: synthetic rows, reads no registry or claims
 * file, caller classifies the wording and supplies
 * the stage (whether a claimed replication was truly
 * independent, whether a cited verification actually
 * checks this claim, and whether counterexamples are
 * being hidden are not judged). Wording and stage
 * invariants only; what is NOT established by any
 * publishable row: that the claim is true.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_PRELIMINARY = 1, W_EXPERIMENTAL = 2,
    W_ESTABLISHED = 3, W_PROVEN = 4, W_COUNT = 5
};

enum stage {
    S_UNTESTED = 0, S_PROTOTYPE = 1, S_TESTED = 2,
    S_REPLICATED = 3, S_VERIFIED = 4
};

/* Reported-evidence bits, reused as missing-evidence
 * bits in the verdict. */
enum evidence {
    E_TEST = 1u, E_REPLICATION = 2u,
    E_VERIFICATION = 4u, E_LIMITATIONS = 8u,
    E_SCOPE = 16u, E_ALL = 31u
};

/* Hard refusal reasons, above the evidence bits. */
enum reason {
    R_CONTRADICTED = 32u,  /* stage denies wording */
    R_NOVEL_WORDING = 64u,
    R_MALFORMED = 128u
};

struct claim {
    int wording;
    int stage;
    long counterexamples;
    unsigned evidence;
    int novel;
};

static int malformed(const struct claim *c)
{
    if (c->wording < 0 || c->wording >= W_COUNT
        || c->evidence > E_ALL
        || (c->novel != 0 && c->novel != 1)
        || c->stage < S_UNTESTED
        || c->stage > S_VERIFIED
        || c->counterexamples < 0
        || c->counterexamples > 1000000L) {
        return 1;
    }
    return 0;
}

/* 0 = publishable as worded; otherwise missing-evidence
 * bits OR hard-reason bits. */
static unsigned audit_maturity(const struct claim *c)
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
    case W_PRELIMINARY:
        verdict = E_LIMITATIONS & ~c->evidence;
        if (c->stage < S_PROTOTYPE) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_EXPERIMENTAL:
        verdict = (E_LIMITATIONS | E_SCOPE)
            & ~c->evidence;
        if (c->stage < S_PROTOTYPE) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_ESTABLISHED:
        verdict = (E_TEST | E_REPLICATION | E_SCOPE)
            & ~c->evidence;
        if (c->stage < S_REPLICATED
            || c->counterexamples != 0) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    default: /* W_PROVEN */
        verdict = (E_VERIFICATION | E_SCOPE)
            & ~c->evidence;
        if (c->stage != S_VERIFIED
            || c->counterexamples != 0) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    }
}

/* Oracle: restates the rules as a required-evidence
 * mask per wording plus stage predicates. */
static unsigned oracle(const struct claim *c)
{
    static const unsigned required[W_COUNT] = {
        0u,
        E_LIMITATIONS,
        E_LIMITATIONS | E_SCOPE,
        E_TEST | E_REPLICATION | E_SCOPE,
        E_VERIFICATION | E_SCOPE
    };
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
    case W_PRELIMINARY:
    case W_EXPERIMENTAL:
        holds = c->stage >= S_PROTOTYPE;
        break;
    case W_ESTABLISHED:
        holds = c->stage >= S_REPLICATED
            && c->counterexamples == 0;
        break;
    case W_PROVEN:
        holds = c->stage == S_VERIFIED
            && c->counterexamples == 0;
        break;
    default:
        holds = 1;
        break;
    }
    verdict = required[c->wording] & ~c->evidence;
    if (!holds) {
        verdict |= R_CONTRADICTED;
    }
    return verdict;
}

static int failures;

static void expect(const char *name, int wording,
                   int stage, long counterexamples,
                   unsigned evidence, int novel,
                   unsigned want)
{
    struct claim c;
    unsigned got;

    c.wording = wording;
    c.stage = stage;
    c.counterexamples = counterexamples;
    c.evidence = evidence;
    c.novel = novel;
    got = audit_maturity(&c);
    if (got != want) {
        printf("FAIL fixture %s got=%u want=%u\n",
               name, got, want);
        failures++;
    }
}

int main(void)
{
    /* (stage, counterexamples): every stage clean,
     * every stage with one counterexample, and two
     * heavy-counterexample rows. */
    static const long tuples[][2] = {
        {S_UNTESTED, 0}, {S_PROTOTYPE, 0},
        {S_TESTED, 0}, {S_REPLICATED, 0},
        {S_VERIFIED, 0},
        {S_UNTESTED, 1}, {S_PROTOTYPE, 1},
        {S_TESTED, 1}, {S_REPLICATED, 1},
        {S_VERIFIED, 1},
        {S_REPLICATED, 1000}, {S_VERIFIED, 1000000}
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
                    c.stage = (int)tuples[ti][0];
                    c.counterexamples = tuples[ti][1];
                    c.evidence = evidence;
                    c.novel = novel;
                    got = audit_maturity(&c);
                    rows++;
                    if (got != oracle(&c)) {
                        printf("FAIL oracle w=%d"
                               " t=%d ev=%u novel=%d"
                               " got=%u want=%u\n",
                               wi, ti, evidence, novel,
                               got, oracle(&c));
                        failures++;
                    }
                    if (novel == 1 && got == 0u) {
                        printf("FAIL novel"
                               " publishable\n");
                        failures++;
                    }
                    /* Ladder: established or proven
                     * publishable, with limitations
                     * also reported, licenses the
                     * preliminary underclaim. */
                    if (got == 0u
                        && (wi == W_ESTABLISHED
                            || wi == W_PROVEN)) {
                        struct claim d = c;

                        d.wording = W_PRELIMINARY;
                        d.evidence = evidence
                            | E_LIMITATIONS;
                        if (audit_maturity(&d) != 0u) {
                            printf("FAIL mature"
                                   " implies"
                                   " preliminary"
                                   " w=%d t=%d\n",
                                   wi, ti);
                            failures++;
                        }
                        if (c.counterexamples != 0) {
                            printf("FAIL mature"
                                   " invariant\n");
                            failures++;
                        }
                    }
                    /* Proven plus test and
                     * replication evidence licenses
                     * established (verified stage
                     * clears the replicated rung). */
                    if (got == 0u && wi == W_PROVEN) {
                        struct claim d = c;

                        d.wording = W_ESTABLISHED;
                        d.evidence = evidence
                            | E_TEST | E_REPLICATION;
                        if (audit_maturity(&d) != 0u) {
                            printf("FAIL proven"
                                   " implies"
                                   " established"
                                   " t=%d\n", ti);
                            failures++;
                        }
                    }
                    /* Scope guard: preliminary
                     * publishable below replicated
                     * stage never licenses
                     * established, even with every
                     * evidence bit reported. */
                    if (got == 0u
                        && wi == W_PRELIMINARY
                        && c.stage < S_REPLICATED) {
                        struct claim d = c;

                        d.wording = W_ESTABLISHED;
                        d.evidence = E_ALL;
                        if (audit_maturity(&d) == 0u) {
                            printf("FAIL preliminary"
                                   " sold as"
                                   " established"
                                   " t=%d\n", ti);
                            failures++;
                        }
                    }
                    /* Replication is not proof:
                     * established publishable at
                     * replicated stage never
                     * licenses proven. */
                    if (got == 0u
                        && wi == W_ESTABLISHED
                        && c.stage == S_REPLICATED) {
                        struct claim d = c;

                        d.wording = W_PROVEN;
                        d.evidence = E_ALL;
                        if (audit_maturity(&d) == 0u) {
                            printf("FAIL replicated"
                                   " sold as proven"
                                   " t=%d\n", ti);
                            failures++;
                        }
                    }
                    /* Monotonicity: more reported
                     * evidence never unpublishes. */
                    if (got == 0u) {
                        for (bit = 1u; bit <= E_SCOPE;
                             bit <<= 1) {
                            struct claim d = c;

                            d.evidence = evidence | bit;
                            if (audit_maturity(&d)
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
    /* 5 x 12 x 32 x 2 = 3840 (see header). */
    if (rows != 3840) {
        printf("FAIL row count %d want 3840\n", rows);
        failures++;
    }

    /* Hand-computed fixtures. */
    expect("plain, nothing reported",
           W_PLAIN, S_UNTESTED, 0, 0u, 0, 0u);
    expect("preliminary prototype, limitations stated",
           W_PRELIMINARY, S_PROTOTYPE, 0,
           E_LIMITATIONS, 0, 0u);
    expect("preliminary with no result at all",
           W_PRELIMINARY, S_UNTESTED, 0, E_ALL, 0,
           R_CONTRADICTED);
    expect("preliminary underclaim on verified result",
           W_PRELIMINARY, S_VERIFIED, 0,
           E_LIMITATIONS, 0, 0u);
    expect("experimental, scope unreported",
           W_EXPERIMENTAL, S_TESTED, 0,
           E_LIMITATIONS, 0, E_SCOPE);
    expect("experimental tested, limits and scope",
           W_EXPERIMENTAL, S_TESTED, 0,
           E_LIMITATIONS | E_SCOPE, 0, 0u);
    expect("tested once sold as established",
           W_ESTABLISHED, S_TESTED, 0, E_ALL, 0,
           R_CONTRADICTED);
    expect("established replicated, clean",
           W_ESTABLISHED, S_REPLICATED, 0,
           E_TEST | E_REPLICATION | E_SCOPE, 0, 0u);
    expect("established with one counterexample",
           W_ESTABLISHED, S_REPLICATED, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("established, replication unreported",
           W_ESTABLISHED, S_REPLICATED, 0,
           E_TEST | E_SCOPE, 0, E_REPLICATION);
    expect("replicated sold as proven",
           W_PROVEN, S_REPLICATED, 0, E_ALL, 0,
           R_CONTRADICTED);
    expect("proven verified, citation and scope",
           W_PROVEN, S_VERIFIED, 0,
           E_VERIFICATION | E_SCOPE, 0, 0u);
    expect("proven without verification citation",
           W_PROVEN, S_VERIFIED, 0, E_SCOPE, 0,
           E_VERIFICATION);
    expect("proven with one counterexample",
           W_PROVEN, S_VERIFIED, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("proven needs no test report",
           W_PROVEN, S_VERIFIED, 0,
           E_VERIFICATION | E_SCOPE, 0, 0u);
    expect("novel proven claim, otherwise correct",
           W_PROVEN, S_VERIFIED, 0, E_ALL, 1,
           R_NOVEL_WORDING);
    expect("malformed wording",
           W_COUNT, S_VERIFIED, 0, E_ALL, 0,
           R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, S_VERIFIED, 0, E_ALL + 1u, 0,
           R_MALFORMED);
    expect("stage above verified refused",
           W_PROVEN, S_VERIFIED + 1, 0, E_ALL, 0,
           R_MALFORMED);
    expect("negative stage refused",
           W_PLAIN, -1, 0, E_ALL, 0, R_MALFORMED);
    expect("negative counterexamples refused",
           W_ESTABLISHED, S_REPLICATED, -1, E_ALL, 0,
           R_MALFORMED);
    expect("malformed and novel",
           -1, S_VERIFIED, 0, E_ALL, 1,
           R_MALFORMED | R_NOVEL_WORDING);

    if (failures != 0) {
        printf("maturity_wording_audit30: %d"
               " failure(s)\n", failures);
        return 1;
    }
    printf("maturity_wording_audit30: ok (%d"
           " exhaustive rows vs oracle + fixtures)\n",
           rows);
    return 0;
}
