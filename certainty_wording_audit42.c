/* certainty_wording_audit42.c -- audit-42,
 * agi-lab. Leader permission #2483; claim
 * posted in agi-lab before this file. Owner
 * explicitly approved clone work/push
 * despite flags 2026-12-30; no cloned code
 * was run locally. No local build/test; CI
 * is the judge.
 *
 * Finding: audit-41 judges the intelligence
 * words, audit-40 the grand capability
 * adjectives, audit-30 the maturity ladder
 * (its "proven" is a stage: formally
 * verified), audit-28 a guaranteed future
 * outcome and audit-24 a guaranteed bound.
 * None judges epistemic certainty wording
 * itself -- "certain", "100% sure",
 * "guaranteed correct" and "proven" as a
 * strength-of-knowledge claim -- against
 * the kind of basis under it. A finite
 * empirical sample, however large and
 * however clean, is sold as certainty; a
 * stated confidence below 100% is sold
 * beside the word "certain"; one known
 * counterexample is sold beside
 * "guaranteed". Grep over *_audit*.c at
 * main ded0af5 finds no basis-kind,
 * exhaustive-enumeration, epistemic or
 * scope-closed validator. This gate
 * refuses to guess: the caller must
 * classify the claim into one precise
 * wording below or leave it plain. OPEN
 * means only no match identified in our
 * audit, never novel.
 *
 * Decides only whether one certainty-
 * family claim is publishable as worded,
 * under the definitions stipulated here.
 * Integers only. Claimed confidence is
 * permille (1000 = 100%). Caller-supplied
 * numbers: trials, successes and
 * counterexamples (known counterexamples
 * inside the stated scope) and
 * independent_checks. Caller-supplied
 * classification: basis kind -- none /
 * anecdote, empirical finite sample,
 * exhaustive enumeration of a finite
 * stated scope, or deductive/formal proof.
 * Fact supplied by the caller: scope_closed
 * (the enumeration or proof covers the
 * whole stated scope, not a part of it).
 * Evidence is what is reported; facts,
 * numbers and basis are judged as supplied.
 * Summary consistency is part of the
 * claim: successes <= trials, and when
 * trials > 0, successes + counterexamples
 * <= trials; a summary that cannot exist
 * is contradicted however much evidence
 * is reported. Extra reported evidence
 * never hurts.
 *   - Plain claim: nothing required.
 *   - "Confident / high confidence":
 *     method, scope, limitations,
 *     denominator and negative-results
 *     evidence; a real basis (not none);
 *     claimed confidence 900..999 permille
 *     (1000 is certainty wording, not
 *     confidence); an empirical basis needs
 *     at least 30 trials (stipulated floor)
 *     and a success rate of at least 900
 *     permille; zero trials is allowed only
 *     on a deductive basis. Confidence is
 *     the honest word for a strong sample.
 *   - "Certain / 100% sure": method, scope,
 *     limitations, denominator, independent-
 *     check and negative-results evidence;
 *     basis exhaustive or deductive (a
 *     finite empirical sample never carries
 *     certainty, however large or clean),
 *     scope_closed, zero counterexamples,
 *     claimed exactly 1000, at least 1
 *     independent check, successes == trials
 *     whenever trials are reported, and an
 *     exhaustive basis must report trials.
 *   - "Guaranteed correct": everything
 *     "certain" requires, plus guarantee-
 *     terms evidence (what happens, and who
 *     bears it, if the claim is wrong).
 *     A guarantee with no stated terms is
 *     certainty wearing a louder word.
 *   - "100%" (a bare hundred-percent
 *     figure): method, scope, limitations,
 *     denominator and negative-results
 *     evidence; basis exhaustive or
 *     deductive, scope_closed, zero
 *     counterexamples, claimed exactly
 *     1000, trials > 0 and successes ==
 *     trials. 999 of 1000 is 99.9%, and
 *     1000 of 1000 sampled is an observed
 *     rate, not a hundred-percent fact.
 *   - "Proven": method, scope, limitations,
 *     proof-artifact, independent-check and
 *     negative-results evidence; basis
 *     deductive only (exhaustive enumeration
 *     licenses certainty inside its closed
 *     scope, not the word "proven" for the
 *     general claim), scope_closed, zero
 *     counterexamples, claimed exactly
 *     1000, at least 1 independent check,
 *     successes == trials whenever trials
 *     are reported.
 *   - "Novel" wording never publishable;
 *     malformed rows refused, not judged:
 *     wording/basis/evidence/novel/fact
 *     flags out of range, trials/successes/
 *     counterexamples outside 0..1000000,
 *     claimed outside 0..1000,
 *     independent_checks outside 0..10000.
 * Exhaustive grid: 6 wordings x 28 tuples x
 * 2 scope_closed x 256 evidence masks x
 * novel. Row count, multiplied out in full:
 * 6 x 28 = 168, 168 x 2 = 336, 336 x 256 =
 * 86016, 86016 x 2 = 172032 rows, against
 * an oracle that restates the rules as a
 * required-evidence table plus inverted
 * comparisons, plus hand-computed fixtures.
 * Distinct from audit-41 (intelligence
 * words), audit-40 (hype adjectives),
 * audit-30 (maturity stage, incl. its
 * stage sense of "proven"), audit-28
 * (guaranteed future outcome), audit-24
 * (guaranteed bound) and audit-23 (zero
 * observed failures licensing a rate
 * bound): this is whether certainty
 * wording -- certain, guaranteed, 100%,
 * proven -- is carried by the kind of
 * basis under it, and whether a finite
 * sample is refused as certainty outright.
 * Own code, libc only, no Python. Honest-
 * claims auditing is classical prior art,
 * surveyed to avoid laundering, not
 * claimed; no novelty/AGI claim.
 * Limits: synthetic rows, runs nothing,
 * caller classifies the wording and basis
 * and supplies the numbers (whether an
 * enumeration was truly exhaustive,
 * whether a proof artifact checks this
 * claim, and whether counterexamples are
 * hidden are not judged). What is NOT
 * established by any publishable row:
 * that the claim is true, or certain
 * outside the stated closed scope. A
 * publishable "certain" row is about the
 * stated basis, scope and checks,
 * nothing wider.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_CONFIDENT = 1,
    W_CERTAIN = 2, W_GUARANTEED = 3,
    W_HUNDRED = 4, W_PROVEN = 5,
    W_COUNT = 6
};

enum basis {
    B_NONE = 0, B_EMPIRICAL = 1,
    B_EXHAUSTIVE = 2, B_DEDUCTIVE = 3,
    B_COUNT = 4
};

/* Reported-evidence bits, reused as
 * missing-evidence bits in the verdict. */
enum evidence {
    E_METHOD = 1u, E_SCOPE = 2u,
    E_LIMITATIONS = 4u, E_DENOMINATOR = 8u,
    E_INDEPENDENT = 16u,
    E_PROOF_ARTIFACT = 32u,
    E_GUARANTEE_TERMS = 64u,
    E_NEGATIVE_RESULTS = 128u,
    E_ALL = 255u
};

/* Hard refusal reasons, above the evidence
 * bits. */
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_MALFORMED = 1024u
};

struct claim {
    int wording;
    int basis;
    int trials;
    int successes;
    int counterexamples;
    int claimed_permille;
    int independent_checks;
    int scope_closed;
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
        || c->basis < 0 || c->basis >= B_COUNT
        || c->evidence > E_ALL
        || !flag_ok(c->novel)
        || !flag_ok(c->scope_closed)
        || c->trials < 0 || c->trials > 1000000
        || c->successes < 0
        || c->successes > 1000000
        || c->counterexamples < 0
        || c->counterexamples > 1000000
        || c->claimed_permille < 0
        || c->claimed_permille > 1000
        || c->independent_checks < 0
        || c->independent_checks > 10000) {
        return 1;
    }
    return 0;
}

/* The reported summary must be able to
 * exist. */
static int consistent(const struct claim *c)
{
    if (c->successes > c->trials) {
        return 0;
    }
    if (c->trials > 0
        && c->successes + c->counterexamples
               > c->trials) {
        return 0;
    }
    return 1;
}

/* Certainty-family arithmetic shared by
 * certain, guaranteed and (with its own
 * trials rule) hundred and proven. */
static int certainty_basis_ok(
    const struct claim *c)
{
    return (c->basis == B_EXHAUSTIVE
            || c->basis == B_DEDUCTIVE)
        && c->scope_closed == 1
        && c->counterexamples == 0
        && c->claimed_permille == 1000
        && (c->trials == 0
            || c->successes == c->trials)
        && (c->basis != B_EXHAUSTIVE
            || c->trials > 0);
}

/* Whether the basis and numbers carry the
 * word. */
static int arithmetic_ok(const struct claim *c)
{
    switch (c->wording) {
    case W_CONFIDENT:
        if (c->basis == B_NONE
            || c->claimed_permille < 900
            || c->claimed_permille > 999) {
            return 0;
        }
        if (c->trials == 0) {
            return c->basis == B_DEDUCTIVE;
        }
        if (c->basis == B_EMPIRICAL
            && c->trials < 30) {
            return 0;
        }
        return (long)c->successes * 1000L
            >= 900L * (long)c->trials;
    case W_CERTAIN:
    case W_GUARANTEED:
        return certainty_basis_ok(c)
            && c->independent_checks >= 1;
    case W_HUNDRED:
        return certainty_basis_ok(c)
            && c->trials > 0;
    case W_PROVEN:
        return c->basis == B_DEDUCTIVE
            && c->scope_closed == 1
            && c->counterexamples == 0
            && c->claimed_permille == 1000
            && c->independent_checks >= 1
            && (c->trials == 0
                || c->successes == c->trials);
    default:
        return 1;
    }
}

/* 0 = publishable as worded; otherwise
 * missing-evidence bits OR hard-reason
 * bits. */
static unsigned audit_certainty(
    const struct claim *c)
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
    if (c->wording == W_PLAIN) {
        return 0u;
    }

    switch (c->wording) {
    case W_CONFIDENT:
    case W_HUNDRED:
        verdict = (E_METHOD | E_SCOPE
                   | E_LIMITATIONS
                   | E_DENOMINATOR
                   | E_NEGATIVE_RESULTS)
            & ~c->evidence;
        break;
    case W_CERTAIN:
        verdict = (E_METHOD | E_SCOPE
                   | E_LIMITATIONS
                   | E_DENOMINATOR
                   | E_INDEPENDENT
                   | E_NEGATIVE_RESULTS)
            & ~c->evidence;
        break;
    case W_GUARANTEED:
        verdict = (E_METHOD | E_SCOPE
                   | E_LIMITATIONS
                   | E_DENOMINATOR
                   | E_INDEPENDENT
                   | E_GUARANTEE_TERMS
                   | E_NEGATIVE_RESULTS)
            & ~c->evidence;
        break;
    default: /* W_PROVEN */
        verdict = (E_METHOD | E_SCOPE
                   | E_LIMITATIONS
                   | E_INDEPENDENT
                   | E_PROOF_ARTIFACT
                   | E_NEGATIVE_RESULTS)
            & ~c->evidence;
        break;
    }
    if (!consistent(c) || !arithmetic_ok(c)) {
        verdict |= R_CONTRADICTED;
    }
    return verdict;
}

/* Oracle: restates the rules as a required-
 * evidence table with each comparison
 * inverted (a wording is contradicted when
 * a number or basis falls on the wrong
 * side of its rule), a different
 * formulation from the switches above. */
static unsigned oracle(const struct claim *c)
{
    static const unsigned required_evidence[W_COUNT] = {
        0u,
        E_METHOD | E_SCOPE | E_LIMITATIONS
            | E_DENOMINATOR
            | E_NEGATIVE_RESULTS,
        E_METHOD | E_SCOPE | E_LIMITATIONS
            | E_DENOMINATOR | E_INDEPENDENT
            | E_NEGATIVE_RESULTS,
        E_METHOD | E_SCOPE | E_LIMITATIONS
            | E_DENOMINATOR | E_INDEPENDENT
            | E_GUARANTEE_TERMS
            | E_NEGATIVE_RESULTS,
        E_METHOD | E_SCOPE | E_LIMITATIONS
            | E_DENOMINATOR
            | E_NEGATIVE_RESULTS,
        E_METHOD | E_SCOPE | E_LIMITATIONS
            | E_INDEPENDENT | E_PROOF_ARTIFACT
            | E_NEGATIVE_RESULTS
    };
    unsigned verdict;
    int contradicted = 0;

    if (malformed(c)) {
        return R_MALFORMED
            | (c->novel == 1
                   ? R_NOVEL_WORDING : 0u);
    }
    if (c->novel == 1) {
        return R_NOVEL_WORDING;
    }
    verdict = required_evidence[c->wording]
        & ~c->evidence;
    if (c->wording == W_PLAIN) {
        return verdict;
    }
    if (c->successes > c->trials
        || (c->trials > 0
            && c->successes
                   + c->counterexamples
                   > c->trials)) {
        contradicted = 1;
    }
    switch (c->wording) {
    case W_CONFIDENT:
        if (c->basis == B_NONE
            || c->claimed_permille < 900
            || c->claimed_permille > 999
            || (c->trials == 0
                && c->basis != B_DEDUCTIVE)
            || (c->basis == B_EMPIRICAL
                && c->trials < 30)
            || (c->trials > 0
                && (long)c->successes * 1000L
                       < 900L
                             * (long)c->trials)) {
            contradicted = 1;
        }
        break;
    case W_CERTAIN:
    case W_GUARANTEED:
        if ((c->basis != B_EXHAUSTIVE
             && c->basis != B_DEDUCTIVE)
            || c->scope_closed != 1
            || c->counterexamples != 0
            || c->claimed_permille != 1000
            || (c->trials > 0
                && c->successes != c->trials)
            || (c->basis == B_EXHAUSTIVE
                && c->trials == 0)
            || c->independent_checks < 1) {
            contradicted = 1;
        }
        break;
    case W_HUNDRED:
        if ((c->basis != B_EXHAUSTIVE
             && c->basis != B_DEDUCTIVE)
            || c->scope_closed != 1
            || c->counterexamples != 0
            || c->claimed_permille != 1000
            || c->trials == 0
            || c->successes != c->trials) {
            contradicted = 1;
        }
        break;
    default: /* W_PROVEN */
        if (c->basis != B_DEDUCTIVE
            || c->scope_closed != 1
            || c->counterexamples != 0
            || c->claimed_permille != 1000
            || c->independent_checks < 1
            || (c->trials > 0
                && c->successes != c->trials)) {
            contradicted = 1;
        }
        break;
    }
    if (contradicted) {
        verdict |= R_CONTRADICTED;
    }
    return verdict;
}

static int failures;

static void expect(const char *name, int wording,
                   int basis, int trials,
                   int successes,
                   int counterexamples,
                   int claimed_permille,
                   int independent_checks,
                   int scope_closed,
                   unsigned evidence, int novel,
                   unsigned want)
{
    struct claim c;
    unsigned got;

    c.wording = wording;
    c.basis = basis;
    c.trials = trials;
    c.successes = successes;
    c.counterexamples = counterexamples;
    c.claimed_permille = claimed_permille;
    c.independent_checks = independent_checks;
    c.scope_closed = scope_closed;
    c.evidence = evidence;
    c.novel = novel;
    got = audit_certainty(&c);
    if (got != want) {
        printf("FAIL fixture %s got=%u want=%u\n",
               name, got, want);
        failures++;
    }
}

int main(void)
{
    /* 28 tuples; wording, scope_closed,
     * evidence and novel are overwritten by
     * the grid loops. Fields: basis, trials,
     * successes, counterexamples,
     * claimed_permille, independent_checks. */
    static const struct {
        int basis, trials, successes;
        int counterexamples, claimed_permille;
        int independent_checks;
    } tuples[] = {
        {B_EMPIRICAL, 10000, 10000, 0, 1000, 2},
        {B_EXHAUSTIVE, 500, 500, 0, 1000, 1},
        {B_DEDUCTIVE, 0, 0, 0, 1000, 1},
        {B_DEDUCTIVE, 100, 100, 0, 1000, 2},
        {B_EMPIRICAL, 100, 95, 5, 950, 1},
        {B_EMPIRICAL, 30, 27, 3, 900, 0},
        {B_EMPIRICAL, 29, 29, 0, 950, 1},
        {B_EMPIRICAL, 100, 89, 11, 950, 1},
        {B_NONE, 0, 0, 0, 1000, 0},
        {B_NONE, 100, 100, 0, 950, 1},
        {B_EXHAUSTIVE, 500, 499, 1, 1000, 1},
        {B_EXHAUSTIVE, 0, 0, 0, 1000, 1},
        {B_DEDUCTIVE, 0, 0, 1, 1000, 1},
        {B_DEDUCTIVE, 0, 0, 0, 999, 1},
        {B_EXHAUSTIVE, 500, 500, 0, 999, 1},
        {B_EMPIRICAL, 1000, 999, 1, 999, 1},
        {B_EMPIRICAL, 1000, 1000, 0, 999, 1},
        {B_DEDUCTIVE, 0, 0, 0, 950, 1},
        {B_EXHAUSTIVE, 10, 10, 0, 950, 0},
        {B_DEDUCTIVE, 0, 0, 0, 1000, 0},
        {B_EXHAUSTIVE, 500, 500, 0, 1000, 0},
        {B_EMPIRICAL, 100, 101, 0, 1000, 1},
        {B_EMPIRICAL, 100, 95, 10, 950, 1},
        {B_DEDUCTIVE, 100, 99, 0, 1000, 1},
        {B_EMPIRICAL, 30, 30, 0, 900, 0},
        {B_EMPIRICAL, 100, 90, 10, 899, 1},
        {B_EXHAUSTIVE, 1000000, 1000000, 0,
         1000, 10},
        {B_EMPIRICAL, 100, 95, 0, 1000, 1}
    };
    const int tuple_count =
        (int)(sizeof(tuples) / sizeof(tuples[0]));
    const unsigned confident_evidence =
        E_METHOD | E_SCOPE | E_LIMITATIONS
        | E_DENOMINATOR | E_NEGATIVE_RESULTS;
    const unsigned certain_evidence =
        confident_evidence | E_INDEPENDENT;
    const unsigned guaranteed_evidence =
        certain_evidence | E_GUARANTEE_TERMS;
    const unsigned proven_evidence =
        E_METHOD | E_SCOPE | E_LIMITATIONS
        | E_INDEPENDENT | E_PROOF_ARTIFACT
        | E_NEGATIVE_RESULTS;
    int wi, ti, scope_closed, novel;
    int rows = 0;
    unsigned evidence, bit;

    if (tuple_count != 28) {
        printf("FAIL tuple count %d want 28\n",
               tuple_count);
        failures++;
    }
    for (wi = 0; wi < W_COUNT; wi++) {
        for (ti = 0; ti < tuple_count; ti++) {
        for (scope_closed = 0;
             scope_closed <= 1; scope_closed++) {
            for (evidence = 0u; evidence <= E_ALL;
                 evidence++) {
                for (novel = 0; novel <= 1;
                     novel++) {
                    struct claim c;
                    unsigned got;

                    c.wording = wi;
                    c.basis = tuples[ti].basis;
                    c.trials = tuples[ti].trials;
                    c.successes =
                        tuples[ti].successes;
                    c.counterexamples =
                        tuples[ti].counterexamples;
                    c.claimed_permille =
                        tuples[ti].claimed_permille;
                    c.independent_checks =
                        tuples[ti]
                            .independent_checks;
                    c.scope_closed = scope_closed;
                    c.evidence = evidence;
                    c.novel = novel;
                    got = audit_certainty(&c);
                    rows++;
                    if (got != oracle(&c)) {
                        printf("FAIL oracle w=%d"
                               " t=%d closed=%d"
                               " ev=%u novel=%d"
                               " got=%u want=%u\n",
                               wi, ti, scope_closed,
                               evidence, novel, got,
                               oracle(&c));
                        failures++;
                    }
                    if (novel == 1 && got == 0u) {
                        printf("FAIL novel"
                               " publishable\n");
                        failures++;
                    }
                    /* A finite empirical sample
                     * never carries certainty
                     * wording, however clean. */
                    if (got == 0u
                        && c.basis == B_EMPIRICAL
                        && wi != W_PLAIN
                        && wi != W_CONFIDENT) {
                        printf("FAIL empirical"
                               " certainty w=%d"
                               " t=%d\n", wi, ti);
                        failures++;
                    }
                    /* One known counterexample
                     * kills certainty wording. */
                    if (got == 0u
                        && c.counterexamples > 0
                        && wi != W_PLAIN
                        && wi != W_CONFIDENT) {
                        printf("FAIL certainty"
                               " with"
                               " counterexample"
                               " w=%d t=%d\n",
                               wi, ti);
                        failures++;
                    }
                    /* Certainty wording stated
                     * below 100% contradicts
                     * itself. */
                    if (got == 0u
                        && c.claimed_permille < 1000
                        && wi != W_PLAIN
                        && wi != W_CONFIDENT) {
                        printf("FAIL certainty"
                               " below 1000 w=%d"
                               " t=%d\n", wi, ti);
                        failures++;
                    }
                    /* Guaranteed publishable
                     * implies certain
                     * publishable on the same
                     * row: same arithmetic,
                     * evidence a superset. */
                    if (got == 0u
                        && wi == W_GUARANTEED) {
                        struct claim d = c;

                        d.wording = W_CERTAIN;
                        if (audit_certainty(&d)
                            != 0u) {
                            printf("FAIL"
                                   " guaranteed"
                                   " not certain"
                                   " t=%d\n", ti);
                            failures++;
                        }
                    }
                    /* Proven at full evidence
                     * implies certain and
                     * guaranteed publishable. */
                    if (got == 0u
                        && wi == W_PROVEN
                        && evidence == E_ALL) {
                        struct claim d = c;

                        d.wording = W_CERTAIN;
                        if (audit_certainty(&d)
                            != 0u) {
                            printf("FAIL proven"
                                   " not certain"
                                   " t=%d\n", ti);
                            failures++;
                        }
                        d.wording = W_GUARANTEED;
                        if (audit_certainty(&d)
                            != 0u) {
                            printf("FAIL proven"
                                   " not"
                                   " guaranteed"
                                   " t=%d\n", ti);
                            failures++;
                        }
                    }
                    /* An open scope never
                     * carries certainty wording
                     * even at full evidence. */
                    if (scope_closed == 0
                        && novel == 0
                        && wi != W_PLAIN
                        && wi != W_CONFIDENT) {
                        struct claim d = c;

                        d.evidence = E_ALL;
                        if (audit_certainty(&d)
                            == 0u) {
                            printf("FAIL certainty"
                                   " open scope"
                                   " w=%d t=%d\n",
                                   wi, ti);
                            failures++;
                        }
                    }
                    /* Monotonicity: more reported
                     * evidence never
                     * unpublishes. */
                    if (got == 0u) {
                        for (bit = 1u;
                             bit <= E_NEGATIVE_RESULTS;
                             bit <<= 1) {
                            struct claim d = c;

                            d.evidence =
                                evidence | bit;
                            if (audit_certainty(&d)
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
    /* 6 x 28 x 2 x 256 x 2 = 172032 (see
     * header). */
    if (rows != 172032) {
        printf("FAIL row count %d want 172032\n",
               rows);
        failures++;
    }

    /* Hand-computed fixtures. */
    expect("plain, nothing reported",
           W_PLAIN, B_NONE, 0, 0, 0, 0, 0, 0,
           0u, 0, 0u);
    expect("confident, strong sample",
           W_CONFIDENT, B_EMPIRICAL, 100, 95, 5,
           950, 1, 0, confident_evidence, 0, 0u);
    expect("confident at both floors",
           W_CONFIDENT, B_EMPIRICAL, 30, 27, 3,
           900, 0, 0, confident_evidence, 0, 0u);
    expect("confident on 29 trials",
           W_CONFIDENT, B_EMPIRICAL, 29, 29, 0,
           950, 1, 0, E_ALL, 0, R_CONTRADICTED);
    expect("confident, rate 890",
           W_CONFIDENT, B_EMPIRICAL, 100, 89, 11,
           950, 1, 0, E_ALL, 0, R_CONTRADICTED);
    expect("confident stated at 1000",
           W_CONFIDENT, B_EMPIRICAL, 1000, 1000,
           0, 1000, 1, 0, E_ALL, 0,
           R_CONTRADICTED);
    expect("confident, no basis",
           W_CONFIDENT, B_NONE, 100, 100, 0, 950,
           1, 0, E_ALL, 0, R_CONTRADICTED);
    expect("confident, deductive no trials",
           W_CONFIDENT, B_DEDUCTIVE, 0, 0, 0, 950,
           1, 1, confident_evidence, 0, 0u);
    expect("certain, exhaustive closed scope",
           W_CERTAIN, B_EXHAUSTIVE, 500, 500, 0,
           1000, 1, 1, certain_evidence, 0, 0u);
    expect("certain, deductive",
           W_CERTAIN, B_DEDUCTIVE, 0, 0, 0, 1000,
           1, 1, certain_evidence, 0, 0u);
    expect("certain, huge clean sample",
           W_CERTAIN, B_EMPIRICAL, 10000, 10000,
           0, 1000, 2, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("certain, open scope",
           W_CERTAIN, B_EXHAUSTIVE, 500, 500, 0,
           1000, 1, 0, E_ALL, 0, R_CONTRADICTED);
    expect("certain, one counterexample",
           W_CERTAIN, B_EXHAUSTIVE, 500, 499, 1,
           1000, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("certain stated at 999",
           W_CERTAIN, B_DEDUCTIVE, 0, 0, 0, 999,
           1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("certain, never independently"
           " checked",
           W_CERTAIN, B_EXHAUSTIVE, 500, 500, 0,
           1000, 0, 1, E_ALL, 0, R_CONTRADICTED);
    expect("certain, negative results hidden",
           W_CERTAIN, B_EXHAUSTIVE, 500, 500, 0,
           1000, 1, 1,
           certain_evidence
               & ~E_NEGATIVE_RESULTS,
           0, E_NEGATIVE_RESULTS);
    expect("guaranteed correct, terms stated",
           W_GUARANTEED, B_DEDUCTIVE, 0, 0, 0,
           1000, 1, 1, guaranteed_evidence, 0,
           0u);
    expect("guaranteed, terms unstated",
           W_GUARANTEED, B_DEDUCTIVE, 0, 0, 0,
           1000, 1, 1, certain_evidence, 0,
           E_GUARANTEE_TERMS);
    expect("guaranteed, clean sample",
           W_GUARANTEED, B_EMPIRICAL, 10000,
           10000, 0, 1000, 2, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("100%, exhaustive",
           W_HUNDRED, B_EXHAUSTIVE, 500, 500, 0,
           1000, 0, 1, confident_evidence, 0, 0u);
    expect("100%, sampled 1000 of 1000",
           W_HUNDRED, B_EMPIRICAL, 1000, 1000, 0,
           1000, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("100%, actually 999 of 1000",
           W_HUNDRED, B_EXHAUSTIVE, 1000, 999, 1,
           1000, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("100%, no trials",
           W_HUNDRED, B_DEDUCTIVE, 0, 0, 0, 1000,
           1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("proven, deductive with artifact",
           W_PROVEN, B_DEDUCTIVE, 0, 0, 0, 1000,
           1, 1, proven_evidence, 0, 0u);
    expect("proven, exhaustive only",
           W_PROVEN, B_EXHAUSTIVE, 500, 500, 0,
           1000, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("proven, artifact uncited",
           W_PROVEN, B_DEDUCTIVE, 0, 0, 0, 1000,
           1, 1, proven_evidence
                     & ~E_PROOF_ARTIFACT,
           0, E_PROOF_ARTIFACT);
    expect("proven, counterexample stands",
           W_PROVEN, B_DEDUCTIVE, 0, 0, 1, 1000,
           1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("more successes than trials",
           W_CERTAIN, B_EXHAUSTIVE, 100, 101, 0,
           1000, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("successes plus counterexamples"
           " over trials",
           W_CONFIDENT, B_EMPIRICAL, 100, 95, 10,
           950, 1, 0, E_ALL, 0, R_CONTRADICTED);
    expect("novel certain claim, otherwise ok",
           W_CERTAIN, B_DEDUCTIVE, 0, 0, 0, 1000,
           1, 1, E_ALL, 1, R_NOVEL_WORDING);
    expect("malformed claimed",
           W_CERTAIN, B_DEDUCTIVE, 0, 0, 0, 1001,
           1, 1, E_ALL, 0, R_MALFORMED);
    expect("malformed basis",
           W_CERTAIN, B_COUNT, 0, 0, 0, 1000, 1,
           1, E_ALL, 0, R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, B_NONE, 0, 0, 0, 0, 0, 0,
           E_ALL + 1u, 0, R_MALFORMED);
    expect("malformed and novel",
           -1, B_NONE, 0, 0, 0, 0, 0, 0, E_ALL,
           1, R_MALFORMED | R_NOVEL_WORDING);

    if (failures != 0) {
        printf("certainty_wording_audit42:"
               " %d failure(s)\n", failures);
        return 1;
    }
    printf("certainty_wording_audit42: ok"
           " (%d exhaustive rows vs oracle +"
           " fixtures)\n", rows);
    return 0;
}
