/* evidence_tier_wording_audit33.c -- audit-33, agi-lab.
 * Leader permission #2122; opinion posted in agi-lab
 * as #2127 (evidence-tier wording boundary) before
 * this file. Owner explicitly approved clone work/
 * push despite flags 2026-12-30; this file was in
 * fact created via the GitHub Contents API, no clone
 * used. No local build/test, CI is the judge.
 *
 * Finding: earlier wording guards judge determinism
 * (audit-32), anonymity (audit-31), maturity
 * (audit-30) and sampling (audit-29). None judges
 * evidence-tier wording: a single anecdote sold as
 * "measured", an uncontrolled measurement sold as
 * "controlled", or a same-team rerun sold as
 * "replicated". OPEN means only no match identified
 * in our audit, never novel.
 *
 * Decides only whether one evidence-tier claim is
 * publishable as worded, under the cumulative tier
 * definitions stipulated here. Facts are supplied by
 * the caller and judged as supplied: case_exists
 * (at least one concrete case/instance exists),
 * systematic (observation followed a stated protocol
 * rather than cherry-picked instances), quantified
 * (a numeric measurement was taken), has_comparison
 * (a comparison/control condition exists), and
 * independent_replication (an independent party or
 * site repeated it; a same-team rerun is not this).
 *   - Plain claim: nothing required.
 *   - "Anecdotal": case-described evidence and a
 *     case actually exists. Calling stronger work
 *     anecdotal is an underclaim and stays
 *     publishable; calling no case anecdotal is
 *     contradicted, however much evidence is listed.
 *   - "Observed": case-described + protocol-reported
 *     evidence; a case exists and observation was
 *     systematic. Cherry-picked instances, however
 *     many, are not observed in this tier sense.
 *   - "Measured": observed's evidence plus method-
 *     reported; observed's facts plus quantified.
 *     A qualitative impression is not a measurement.
 *   - "Controlled": measured's evidence plus
 *     comparison-described; measured's facts plus
 *     has_comparison. A before/after number with
 *     nothing to compare against is not controlled.
 *   - "Replicated" (strongest): every evidence kind;
 *     controlled's facts plus independent
 *     replication. Publishable replicated therefore
 *     licenses every weaker tier as worded.
 * Extra reported evidence never hurts. Evidence is
 * what is reported; facts are judged as supplied.
 *   - "Novel" wording never publishable; malformed
 *     rows refused, not judged: wording/evidence/
 *     novel/fact flags out of range.
 * Exhaustive grid: 6 wordings x 32 fact tuples
 * (2^5 fact flags) x 32 evidence masks x novel.
 * Row count, multiplied out in full: 6 x 32 = 192,
 * 192 x 32 = 6144, 6144 x 2 = 12288 rows, against
 * an oracle that restates the rules as a required-
 * evidence mask plus a required-facts mask per
 * wording, plus hand-computed fixtures.
 * Distinct from audit-32 (which sources of run-to-
 * run variation may survive), audit-30 (maturity
 * ladder of the result) and audit-29 (sample vs
 * population): this is which evidence tier the
 * underlying work has actually reached. Own code,
 * libc only, no Python. Evidence hierarchies are
 * classical prior art, surveyed to avoid laundering,
 * not claimed; no novelty/AGI claim.
 * Limits: synthetic rows, runs nothing, caller
 * classifies the wording and supplies the facts
 * (whether the protocol was truly followed, whether
 * the comparison was fair, and whether the
 * replication was truly independent are not judged).
 * The cumulative definitions are stipulated: designs
 * outside them (e.g. a replicated observational
 * study with no control) must be worded at the tier
 * whose facts they meet here, or not by this gate.
 * What is NOT established by any publishable row:
 * that the underlying claim is true.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_ANECDOTAL = 1, W_OBSERVED = 2,
    W_MEASURED = 3, W_CONTROLLED = 4,
    W_REPLICATED = 5, W_COUNT = 6
};

/* Reported-evidence bits, reused as missing-evidence
 * bits in the verdict. */
enum evidence {
    E_CASE_DESCRIBED = 1u, E_PROTOCOL_REPORTED = 2u,
    E_METHOD_REPORTED = 4u,
    E_COMPARISON_DESCRIBED = 8u,
    E_REPLICATION_REPORTED = 16u, E_ALL = 31u
};

/* Fact bits, used by the oracle's required-facts
 * masks. */
enum fact {
    F_CASE = 1u, F_SYSTEMATIC = 2u, F_QUANTIFIED = 4u,
    F_COMPARISON = 8u, F_INDEPENDENT = 16u
};

/* Hard refusal reasons, above the evidence bits. */
enum reason {
    R_CONTRADICTED = 32u,  /* facts deny wording */
    R_NOVEL_WORDING = 64u,
    R_MALFORMED = 128u
};

struct claim {
    int wording;
    int case_exists;
    int systematic;
    int quantified;
    int has_comparison;
    int independent_replication;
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
        || !flag_ok(c->case_exists)
        || !flag_ok(c->systematic)
        || !flag_ok(c->quantified)
        || !flag_ok(c->has_comparison)
        || !flag_ok(c->independent_replication)) {
        return 1;
    }
    return 0;
}

/* 0 = publishable as worded; otherwise missing-
 * evidence bits OR hard-reason bits. */
static unsigned audit_evidence_tier(const struct claim *c)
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
    case W_ANECDOTAL:
        verdict = E_CASE_DESCRIBED & ~c->evidence;
        if (!c->case_exists) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_OBSERVED:
        verdict = (E_CASE_DESCRIBED
                   | E_PROTOCOL_REPORTED) & ~c->evidence;
        if (!c->case_exists || !c->systematic) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_MEASURED:
        verdict = (E_CASE_DESCRIBED | E_PROTOCOL_REPORTED
                   | E_METHOD_REPORTED) & ~c->evidence;
        if (!c->case_exists || !c->systematic
            || !c->quantified) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_CONTROLLED:
        verdict = (E_CASE_DESCRIBED | E_PROTOCOL_REPORTED
                   | E_METHOD_REPORTED
                   | E_COMPARISON_DESCRIBED)
            & ~c->evidence;
        if (!c->case_exists || !c->systematic
            || !c->quantified || !c->has_comparison) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    default: /* W_REPLICATED */
        verdict = E_ALL & ~c->evidence;
        if (!c->case_exists || !c->systematic
            || !c->quantified || !c->has_comparison
            || !c->independent_replication) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    }
}

/* Oracle: restates the rules as a required-evidence
 * mask and a required-facts mask per wording. The
 * tier index selects both masks from cumulative
 * tables, a different formulation from the switch
 * above. */
static unsigned oracle(const struct claim *c)
{
    static const unsigned required_evidence[W_COUNT] = {
        0u,
        E_CASE_DESCRIBED,
        E_CASE_DESCRIBED | E_PROTOCOL_REPORTED,
        E_CASE_DESCRIBED | E_PROTOCOL_REPORTED
            | E_METHOD_REPORTED,
        E_CASE_DESCRIBED | E_PROTOCOL_REPORTED
            | E_METHOD_REPORTED | E_COMPARISON_DESCRIBED,
        E_ALL
    };
    static const unsigned required_facts[W_COUNT] = {
        0u,
        F_CASE,
        F_CASE | F_SYSTEMATIC,
        F_CASE | F_SYSTEMATIC | F_QUANTIFIED,
        F_CASE | F_SYSTEMATIC | F_QUANTIFIED
            | F_COMPARISON,
        F_CASE | F_SYSTEMATIC | F_QUANTIFIED
            | F_COMPARISON | F_INDEPENDENT
    };
    unsigned facts;
    unsigned verdict;

    if (malformed(c)) {
        return R_MALFORMED
            | (c->novel == 1 ? R_NOVEL_WORDING : 0u);
    }
    if (c->novel == 1) {
        return R_NOVEL_WORDING;
    }
    facts = (c->case_exists ? F_CASE : 0u)
        | (c->systematic ? F_SYSTEMATIC : 0u)
        | (c->quantified ? F_QUANTIFIED : 0u)
        | (c->has_comparison ? F_COMPARISON : 0u)
        | (c->independent_replication
               ? F_INDEPENDENT : 0u);
    verdict = required_evidence[c->wording]
        & ~c->evidence;
    if ((facts & required_facts[c->wording])
        != required_facts[c->wording]) {
        verdict |= R_CONTRADICTED;
    }
    return verdict;
}

static int failures;

static void expect(const char *name, int wording,
                   int case_exists, int systematic,
                   int quantified, int has_comparison,
                   int independent_replication,
                   unsigned evidence, int novel,
                   unsigned want)
{
    struct claim c;
    unsigned got;

    c.wording = wording;
    c.case_exists = case_exists;
    c.systematic = systematic;
    c.quantified = quantified;
    c.has_comparison = has_comparison;
    c.independent_replication = independent_replication;
    c.evidence = evidence;
    c.novel = novel;
    got = audit_evidence_tier(&c);
    if (got != want) {
        printf("FAIL fixture %s got=%u want=%u\n",
               name, got, want);
        failures++;
    }
}

int main(void)
{
    int wi, novel, rows = 0;
    int case_f, systematic, quantified;
    int comparison, independent;
    unsigned evidence, bit;

    for (wi = 0; wi < W_COUNT; wi++) {
        for (case_f = 0; case_f <= 1; case_f++) {
        for (systematic = 0; systematic <= 1;
             systematic++) {
        for (quantified = 0; quantified <= 1;
             quantified++) {
        for (comparison = 0; comparison <= 1;
             comparison++) {
        for (independent = 0; independent <= 1;
             independent++) {
            for (evidence = 0u; evidence <= E_ALL;
                 evidence++) {
                for (novel = 0; novel <= 1; novel++) {
                    struct claim c;
                    unsigned got;

                    c.wording = wi;
                    c.case_exists = case_f;
                    c.systematic = systematic;
                    c.quantified = quantified;
                    c.has_comparison = comparison;
                    c.independent_replication
                        = independent;
                    c.evidence = evidence;
                    c.novel = novel;
                    got = audit_evidence_tier(&c);
                    rows++;
                    if (got != oracle(&c)) {
                        printf("FAIL oracle w=%d"
                               " case=%d sys=%d"
                               " quant=%d comp=%d"
                               " indep=%d ev=%u"
                               " novel=%d got=%u"
                               " want=%u\n",
                               wi, case_f, systematic,
                               quantified, comparison,
                               independent, evidence,
                               novel, got, oracle(&c));
                        failures++;
                    }
                    if (novel == 1 && got == 0u) {
                        printf("FAIL novel"
                               " publishable\n");
                        failures++;
                    }
                    /* The ladder is cumulative:
                     * publishable at any tier
                     * licenses every weaker tier
                     * as worded, same facts and
                     * evidence. */
                    if (got == 0u && wi > W_PLAIN) {
                        int weaker;

                        for (weaker = W_PLAIN;
                             weaker < wi; weaker++) {
                            struct claim d = c;

                            d.wording = weaker;
                            if (audit_evidence_tier(&d)
                                != 0u) {
                                printf("FAIL tier"
                                       " w=%d does"
                                       " not license"
                                       " w=%d\n",
                                       wi, weaker);
                                failures++;
                            }
                        }
                    }
                    /* No case, no tier: without a
                     * case every non-plain wording
                     * is contradicted at full
                     * evidence. */
                    if (!case_f && wi != W_PLAIN
                        && novel == 0) {
                        struct claim d = c;

                        d.evidence = E_ALL;
                        if (audit_evidence_tier(&d)
                            == 0u) {
                            printf("FAIL no-case"
                                   " publishable"
                                   " w=%d\n", wi);
                            failures++;
                        }
                    }
                    /* Each rung's defining fact is
                     * load-bearing: dropping it
                     * from a publishable row (and
                     * reporting all evidence) must
                     * unpublish that wording. */
                    if (got == 0u && wi == W_OBSERVED) {
                        struct claim d = c;

                        d.systematic = 0;
                        d.evidence = E_ALL;
                        if (audit_evidence_tier(&d)
                            == 0u) {
                            printf("FAIL observed"
                                   " without"
                                   " systematic\n");
                            failures++;
                        }
                    }
                    if (got == 0u && wi == W_MEASURED) {
                        struct claim d = c;

                        d.quantified = 0;
                        d.evidence = E_ALL;
                        if (audit_evidence_tier(&d)
                            == 0u) {
                            printf("FAIL measured"
                                   " without"
                                   " quantified\n");
                            failures++;
                        }
                    }
                    if (got == 0u
                        && wi == W_CONTROLLED) {
                        struct claim d = c;

                        d.has_comparison = 0;
                        d.evidence = E_ALL;
                        if (audit_evidence_tier(&d)
                            == 0u) {
                            printf("FAIL controlled"
                                   " without"
                                   " comparison\n");
                            failures++;
                        }
                    }
                    if (got == 0u
                        && wi == W_REPLICATED) {
                        struct claim d = c;

                        d.independent_replication = 0;
                        d.evidence = E_ALL;
                        if (audit_evidence_tier(&d)
                            == 0u) {
                            printf("FAIL replicated"
                                   " without"
                                   " independent\n");
                            failures++;
                        }
                        if (!case_f || !systematic
                            || !quantified
                            || !comparison
                            || !independent) {
                            printf("FAIL replicated"
                                   " invariant\n");
                            failures++;
                        }
                    }
                    /* Monotonicity: more reported
                     * evidence never unpublishes. */
                    if (got == 0u) {
                        for (bit = 1u;
                             bit <= E_REPLICATION_REPORTED;
                             bit <<= 1) {
                            struct claim d = c;

                            d.evidence = evidence | bit;
                            if (audit_evidence_tier(&d)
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
    }
    /* 6 x 32 x 32 x 2 = 12288 (see header). */
    if (rows != 12288) {
        printf("FAIL row count %d want 12288\n", rows);
        failures++;
    }

    /* Hand-computed fixtures. */
    expect("plain, no case and nothing reported",
           W_PLAIN, 0, 0, 0, 0, 0, 0u, 0, 0u);
    expect("anecdotal, one case described",
           W_ANECDOTAL, 1, 0, 0, 0, 0,
           E_CASE_DESCRIBED, 0, 0u);
    expect("anecdotal but no case exists",
           W_ANECDOTAL, 0, 1, 1, 1, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("anecdotal, case undescribed",
           W_ANECDOTAL, 1, 0, 0, 0, 0, 0u, 0,
           E_CASE_DESCRIBED);
    expect("anecdotal underclaim of replicated work",
           W_ANECDOTAL, 1, 1, 1, 1, 1,
           E_CASE_DESCRIBED, 0, 0u);
    expect("observed, systematic protocol reported",
           W_OBSERVED, 1, 1, 0, 0, 0,
           E_CASE_DESCRIBED | E_PROTOCOL_REPORTED,
           0, 0u);
    expect("observed but cherry-picked instances",
           W_OBSERVED, 1, 0, 1, 1, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("observed, protocol unreported",
           W_OBSERVED, 1, 1, 0, 0, 0,
           E_CASE_DESCRIBED, 0, E_PROTOCOL_REPORTED);
    expect("measured, method reported",
           W_MEASURED, 1, 1, 1, 0, 0,
           E_CASE_DESCRIBED | E_PROTOCOL_REPORTED
               | E_METHOD_REPORTED,
           0, 0u);
    expect("measured but only qualitative",
           W_MEASURED, 1, 1, 0, 1, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("measured, method unreported",
           W_MEASURED, 1, 1, 1, 0, 0,
           E_CASE_DESCRIBED | E_PROTOCOL_REPORTED, 0,
           E_METHOD_REPORTED);
    expect("controlled, comparison described",
           W_CONTROLLED, 1, 1, 1, 1, 0,
           E_CASE_DESCRIBED | E_PROTOCOL_REPORTED
               | E_METHOD_REPORTED
               | E_COMPARISON_DESCRIBED,
           0, 0u);
    expect("controlled but nothing to compare against",
           W_CONTROLLED, 1, 1, 1, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("controlled, comparison undescribed",
           W_CONTROLLED, 1, 1, 1, 1, 0,
           E_CASE_DESCRIBED | E_PROTOCOL_REPORTED
               | E_METHOD_REPORTED,
           0, E_COMPARISON_DESCRIBED);
    expect("replicated, independent repeat reported",
           W_REPLICATED, 1, 1, 1, 1, 1, E_ALL, 0, 0u);
    expect("replicated but only same-team rerun",
           W_REPLICATED, 1, 1, 1, 1, 0, E_ALL, 0,
           R_CONTRADICTED);
    expect("replicated, replication unreported",
           W_REPLICATED, 1, 1, 1, 1, 1,
           E_ALL & ~E_REPLICATION_REPORTED, 0,
           E_REPLICATION_REPORTED);
    expect("novel replicated claim, otherwise ok",
           W_REPLICATED, 1, 1, 1, 1, 1, E_ALL, 1,
           R_NOVEL_WORDING);
    expect("malformed wording",
           W_COUNT, 1, 1, 1, 1, 1, E_ALL, 0,
           R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, 0, 0, 0, 0, 0, E_ALL + 1u, 0,
           R_MALFORMED);
    expect("malformed fact flag",
           W_MEASURED, 1, 1, 2, 0, 0, E_ALL, 0,
           R_MALFORMED);
    expect("malformed and novel",
           -1, 0, 0, 0, 0, 0, E_ALL, 1,
           R_MALFORMED | R_NOVEL_WORDING);

    if (failures != 0) {
        printf("evidence_tier_wording_audit33: %d"
               " failure(s)\n", failures);
        return 1;
    }
    printf("evidence_tier_wording_audit33: ok (%d"
           " exhaustive rows vs oracle + fixtures)\n",
           rows);
    return 0;
}
