/* conditional_forecast_wording_audit28.c -- audit-28,
 * agi-lab. Leader permission #1925, owner explicitly
 * approved clone work/push despite flags 2026-12-30.
 * Clone ~/workspace/audit28-microtext-1243 flagged by
 * execution-risk check, so plain-read plus GitHub API
 * fallback like peers; no local build/test, CI judge.
 *
 * Finding: audit-27 forecast wording judges the
 * unconditional ladder may < expected < will. It does
 * not cover the conditional step routinely laundered
 * into that ladder: "will rise if the deal closes" or
 * "expected to rise in the upside scenario" sold as an
 * unconditional "will rise", and a compensation
 * guarantee ("money back if it falls") sold as a
 * guaranteed outcome. OPEN means only no match
 * identified in our audit, never novel.
 *
 * Decides only whether one conditional-family claim
 * is publishable as worded. Integers only, permille:
 * prob (unconditional probability of a rise),
 * cond_prob (probability of a rise given the stated
 * condition/scenario), condition_prob (probability
 * the condition/scenario occurs).
 *   - Plain claim: nothing required.
 *   - "Will rise if C" (conditional certainty):
 *     model and condition-stated evidence;
 *     cond_prob == 1000 and condition_prob >= 1.
 *     A condition that cannot occur makes the claim
 *     vacuous, not publishable certainty.
 *   - "Expected to rise in scenario S": model and
 *     condition-stated evidence; cond_prob > 500
 *     (exactly 500 is a coin flip inside the
 *     scenario too) and condition_prob >= 1. The
 *     scenario label is what keeps this honest: it
 *     licenses no unconditional wording.
 *   - "Will rise" (unconditional, as audit-27):
 *     model and unconditional-probability evidence;
 *     prob == 1000. Conditional certainty never
 *     substitutes: cond_prob == 1000 with
 *     condition_prob 500 and prob 500 publishes the
 *     conditional claim and contradicts this one.
 *   - "Guaranteed to rise" (outcome guarantee):
 *     model, unconditional-probability and backing
 *     evidence; prob == 1000. Backing alone is a
 *     compensation guarantee, not an outcome
 *     guarantee: prob 900 with full backing still
 *     contradicts "guaranteed to rise", however
 *     generous the payout if it falls.
 * Extra reported evidence never hurts. Evidence is
 * what is reported; numbers are supplied by the
 * caller either way and judged as supplied.
 *   - "Novel" wording never publishable; malformed
 *     rows refused, not judged: wording/evidence/
 *     novel out of range, any permille outside
 *     0..1000.
 * Exhaustive grid: 5 wordings x 18 tuples x 32
 * evidence masks x novel. Row count, multiplied out
 * in full: 5 x 18 = 90, 90 x 32 = 2880, 2880 x 2 =
 * 5760 rows, against an oracle that restates the
 * rules as a required-evidence mask plus permille
 * predicates, plus hand-computed fixtures.
 * Distinct from audit-27 (unconditional may/expected/
 * will strength) and audit-14 (implication direction
 * in general): this is condition/scenario scope and
 * guarantee scope. Own code, libc only, no Python.
 * Conditional probability, scenario analysis and
 * guarantees are classical prior art, surveyed to
 * avoid laundering, not claimed; no novelty/AGI
 * claim. Limits: synthetic rows, reads no registry
 * or claims file, caller classifies the wording and
 * supplies the numbers (whether the condition is
 * the real driver, whether the three permilles are
 * mutually coherent under total probability, and
 * whether backing is solvent are not judged).
 * Wording and arithmetic invariants only; what is
 * NOT established by any publishable row: that the
 * condition will occur, that the rise will happen,
 * or that compensation would be paid.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_CONDITIONAL = 1, W_SCENARIO = 2,
    W_WILL = 3, W_GUARANTEED = 4, W_COUNT = 5
};

/* Reported-evidence bits, reused as missing-evidence
 * bits in the verdict. */
enum evidence {
    E_MODEL = 1u, E_CONDITION = 2u,
    E_CONDITION_PROB = 4u, E_UNCOND_PROB = 8u,
    E_BACKING = 16u, E_ALL = 31u
};

/* Hard refusal reasons, above the evidence bits. */
enum reason {
    R_CONTRADICTED = 32u,  /* numbers deny wording */
    R_NOVEL_WORDING = 64u,
    R_MALFORMED = 128u
};

struct claim {
    int wording;
    long prob;
    long cond_prob;
    long condition_prob;
    unsigned evidence;
    int novel;
};

static int malformed(const struct claim *c)
{
    if (c->wording < 0 || c->wording >= W_COUNT
        || c->evidence > E_ALL
        || (c->novel != 0 && c->novel != 1)
        || c->prob < 0 || c->prob > 1000L
        || c->cond_prob < 0 || c->cond_prob > 1000L
        || c->condition_prob < 0
        || c->condition_prob > 1000L) {
        return 1;
    }
    return 0;
}

/* 0 = publishable as worded; otherwise missing-evidence
 * bits OR hard-reason bits. */
static unsigned audit_conditional(const struct claim *c)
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
    case W_CONDITIONAL:
        verdict = (E_MODEL | E_CONDITION)
            & ~c->evidence;
        if (c->cond_prob != 1000L
            || c->condition_prob < 1) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_SCENARIO:
        verdict = (E_MODEL | E_CONDITION)
            & ~c->evidence;
        if (c->cond_prob <= 500L
            || c->condition_prob < 1) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_WILL:
        verdict = (E_MODEL | E_UNCOND_PROB)
            & ~c->evidence;
        if (c->prob != 1000L) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    default: /* W_GUARANTEED */
        verdict = (E_MODEL | E_UNCOND_PROB | E_BACKING)
            & ~c->evidence;
        if (c->prob != 1000L) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    }
}

/* Oracle: restates the rules as a required-evidence
 * mask per wording plus permille predicates. */
static unsigned oracle(const struct claim *c)
{
    static const unsigned required[W_COUNT] = {
        0u,
        E_MODEL | E_CONDITION,
        E_MODEL | E_CONDITION,
        E_MODEL | E_UNCOND_PROB,
        E_MODEL | E_UNCOND_PROB | E_BACKING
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
    case W_CONDITIONAL:
        holds = c->cond_prob == 1000L
            && c->condition_prob >= 1;
        break;
    case W_SCENARIO:
        holds = c->cond_prob >= 501L
            && c->condition_prob >= 1;
        break;
    case W_WILL:
    case W_GUARANTEED:
        holds = c->prob == 1000L;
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
                   long prob, long cond,
                   long condition_prob,
                   unsigned evidence, int novel,
                   unsigned want)
{
    struct claim c;
    unsigned got;

    c.wording = wording;
    c.prob = prob;
    c.cond_prob = cond;
    c.condition_prob = condition_prob;
    c.evidence = evidence;
    c.novel = novel;
    got = audit_conditional(&c);
    if (got != want) {
        printf("FAIL fixture %s got=%u want=%u\n",
               name, got, want);
        failures++;
    }
}

int main(void)
{
    /* (prob, cond_prob, condition_prob): all certain,
     * conditional certainty half-likely condition,
     * conditional certainty likely condition,
     * unconditional certain conditional not, scenario
     * expected, scenario barely, conditional coin
     * flip, vacuous condition, vacuous but
     * unconditional certain, prob 999, all 501, all
     * 500, all zero rise certain condition, low all,
     * unconditional certain empty condition,
     * conditional certainty 750 condition, supplied
     * certain unconditional half condition, rare
     * condition conditional certainty. */
    static const long tuples[][3] = {
        {1000, 1000, 1000},
        {500, 1000, 500},
        {900, 1000, 900},
        {1000, 900, 1000},
        {600, 900, 500},
        {400, 501, 100},
        {800, 500, 900},
        {0, 1000, 0},
        {1000, 1000, 0},
        {999, 1000, 1000},
        {501, 501, 501},
        {500, 500, 500},
        {0, 0, 1000},
        {100, 200, 300},
        {1000, 0, 0},
        {750, 1000, 750},
        {1000, 1000, 500},
        {1, 1000, 1}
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
                    c.prob = tuples[ti][0];
                    c.cond_prob = tuples[ti][1];
                    c.condition_prob = tuples[ti][2];
                    c.evidence = evidence;
                    c.novel = novel;
                    got = audit_conditional(&c);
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
                    /* Ladder inside the condition:
                     * conditional certainty =>
                     * scenario expected, same row. */
                    if (got == 0u
                        && wi == W_CONDITIONAL) {
                        struct claim d = c;

                        d.wording = W_SCENARIO;
                        if (audit_conditional(&d)
                            != 0u) {
                            printf("FAIL conditional"
                                   " implies scenario"
                                   " t=%d\n", ti);
                            failures++;
                        }
                        if (c.cond_prob != 1000L
                            || c.condition_prob < 1) {
                            printf("FAIL conditional"
                                   " invariant\n");
                            failures++;
                        }
                    }
                    /* Scope guard: a publishable
                     * conditional/scenario claim with
                     * prob < 1000 never licenses
                     * unconditional will, even with
                     * every evidence bit reported. */
                    if (got == 0u
                        && (wi == W_CONDITIONAL
                            || wi == W_SCENARIO)
                        && c.prob < 1000L) {
                        struct claim d = c;

                        d.wording = W_WILL;
                        d.evidence = E_ALL;
                        if (audit_conditional(&d)
                            == 0u) {
                            printf("FAIL conditional"
                                   " sold as will"
                                   " t=%d\n", ti);
                            failures++;
                        }
                    }
                    /* Guarantee ladder: guaranteed =>
                     * will on same numbers/evidence,
                     * and backing was reported. */
                    if (got == 0u
                        && wi == W_GUARANTEED) {
                        struct claim d = c;

                        d.wording = W_WILL;
                        if (audit_conditional(&d)
                            != 0u) {
                            printf("FAIL guaranteed"
                                   " implies will"
                                   " t=%d\n", ti);
                            failures++;
                        }
                        if (c.prob != 1000L
                            || (evidence & E_BACKING)
                               == 0u) {
                            printf("FAIL guaranteed"
                                   " invariant\n");
                            failures++;
                        }
                    }
                    /* Backing alone never publishes
                     * an outcome guarantee. */
                    if (wi == W_GUARANTEED && got == 0u
                        && evidence == E_BACKING) {
                        printf("FAIL backing alone"
                               " guaranteed\n");
                        failures++;
                    }
                    /* Monotonicity: more reported
                     * evidence never unpublishes. */
                    if (got == 0u) {
                        for (bit = 1u;
                             bit <= E_BACKING;
                             bit <<= 1) {
                            struct claim d = c;

                            d.evidence = evidence | bit;
                            if (audit_conditional(&d)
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
    /* 5 x 18 x 32 x 2 = 5760 (see header). */
    if (rows != 5760) {
        printf("FAIL row count %d want 5760\n", rows);
        failures++;
    }

    /* Hand-computed fixtures. */
    expect("plain, nothing reported",
           W_PLAIN, 500, 1000, 500, 0u, 0, 0u);
    expect("will rise if condition, stated",
           W_CONDITIONAL, 500, 1000, 500,
           E_MODEL | E_CONDITION, 0, 0u);
    expect("conditional certainty sold as will",
           W_WILL, 500, 1000, 500, E_ALL, 0,
           R_CONTRADICTED);
    expect("condition unstated",
           W_CONDITIONAL, 500, 1000, 500, E_MODEL, 0,
           E_CONDITION);
    expect("scenario expected, labelled",
           W_SCENARIO, 600, 900, 500,
           E_MODEL | E_CONDITION, 0, 0u);
    expect("scenario expected is not conditional"
           " certainty",
           W_CONDITIONAL, 600, 900, 500, E_ALL, 0,
           R_CONTRADICTED);
    expect("scenario coin flip not expected",
           W_SCENARIO, 800, 500, 900, E_ALL, 0,
           R_CONTRADICTED);
    expect("vacuous condition not certainty",
           W_CONDITIONAL, 0, 1000, 0, E_ALL, 0,
           R_CONTRADICTED);
    expect("vacuous condition, unconditional certain"
           " still will",
           W_WILL, 1000, 1000, 0,
           E_MODEL | E_UNCOND_PROB, 0, 0u);
    expect("rare condition conditional certainty",
           W_CONDITIONAL, 1, 1000, 1,
           E_MODEL | E_CONDITION, 0, 0u);
    expect("unconditional will, prob certain",
           W_WILL, 1000, 900, 1000,
           E_MODEL | E_UNCOND_PROB, 0, 0u);
    expect("guaranteed outcome, backed and certain",
           W_GUARANTEED, 1000, 1000, 1000, E_ALL, 0, 0u);
    expect("backing without certainty is compensation"
           " only",
           W_GUARANTEED, 900, 1000, 900, E_ALL, 0,
           R_CONTRADICTED);
    expect("certain but backing unreported",
           W_GUARANTEED, 1000, 1000, 1000,
           E_MODEL | E_UNCOND_PROB, 0, E_BACKING);
    expect("prob 999 is not guaranteed",
           W_GUARANTEED, 999, 1000, 1000, E_ALL, 0,
           R_CONTRADICTED);
    expect("novel conditional, otherwise correct",
           W_CONDITIONAL, 500, 1000, 500, E_ALL, 1,
           R_NOVEL_WORDING);
    expect("malformed wording",
           W_COUNT, 500, 1000, 500, E_ALL, 0,
           R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, 500, 1000, 500, E_ALL + 1u, 0,
           R_MALFORMED);
    expect("cond prob above 1000 refused",
           W_CONDITIONAL, 500, 1001, 500, E_ALL, 0,
           R_MALFORMED);
    expect("negative condition prob refused",
           W_SCENARIO, 500, 900, -1, E_ALL, 0,
           R_MALFORMED);
    expect("malformed and novel",
           -1, 500, 1000, 500, E_ALL, 1,
           R_MALFORMED | R_NOVEL_WORDING);

    if (failures != 0) {
        printf("conditional_forecast_wording_audit28:"
               " %d failure(s)\n", failures);
        return 1;
    }
    printf("conditional_forecast_wording_audit28: ok"
           " (%d exhaustive rows vs oracle +"
           " fixtures)\n", rows);
    return 0;
}
