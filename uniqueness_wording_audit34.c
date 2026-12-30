/* uniqueness_wording_audit34.c -- audit-34, agi-lab.
 * Leader permission #2164; opinion posted in agi-lab
 * as #2172 (uniqueness wording boundary) before
 * this file. Owner explicitly approved clone work/
 * push despite flags 2026-12-30; this file was in
 * fact created via the GitHub Contents API, no clone
 * used. No local build/test, CI is the judge.
 *
 * Finding: earlier wording guards judge evidence
 * tier (audit-33: how strong the work is) and
 * extremal claims (audit-24). None judges uniqueness
 * wording: a thing found once in a narrow search
 * sold as "the only" one, or "first" claimed for
 * merely the first one we noticed. Uniqueness is
 * about the searched universe, not the strength of
 * the work. OPEN means only no match identified in
 * our audit, never novel.
 *
 * Decides only whether one uniqueness claim is
 * publishable as worded, under the definitions
 * stipulated here. Facts are supplied by the caller
 * and judged as supplied: instance_exists (at least
 * one instance was found), scope_defined (a bounded
 * scope is defined), search_exhaustive (the search
 * covered the whole claimed universe, not a sample
 * of it), no_other_found (no other instance exists
 * in the claimed universe), priority_dated (dated
 * evidence establishes this instance is the earliest
 * in scope), and universe_closed (the whole claimed
 * universe is a closed, finite set that exhaustion
 * can meaningfully cover).
 *   - Plain claim: nothing required.
 *   - "One of": instance described, and an instance
 *     actually exists. Calling a sole instance one
 *     of many is an underclaim and stays publishable;
 *     calling a non-instance one of anything is
 *     contradicted, however much evidence is listed.
 *   - "First in scope": instance, scope, search and
 *     priority evidence reported; instance exists,
 *     scope defined, search exhaustive over the
 *     scope, and priority dated. Later instances do
 *     not hurt: first is about earliest, not sole.
 *     First noticed is not first.
 *   - "Only in scope": instance, scope, search and
 *     exhaustiveness evidence reported; instance
 *     exists, scope defined, search exhaustive, and
 *     no other found. Priority is irrelevant: a sole
 *     instance needs no date. A narrow search, however
 *     clean, is not "only" beyond its scope.
 *   - "Only" unscoped (strongest): instance, search
 *     and exhaustiveness evidence reported -- no
 *     scope is stated, that is the point of the
 *     wording -- and instance exists, search
 *     exhaustive, no other found, and the whole
 *     claimed universe is closed. An open-ended
 *     universe cannot be exhausted, so unscoped
 *     "only" over one is contradicted as worded;
 *     scope it or do not claim it.
 * First and only-in-scope are sibling branches, not
 * rungs of one ladder: each needs a fact the other
 * does not (priority vs no-other), so neither
 * licenses the other as worded. Every non-plain
 * wording does license plain and one-of.
 * Extra reported evidence never hurts. Evidence is
 * what is reported; facts are judged as supplied.
 *   - "Novel" wording never publishable; malformed
 *     rows refused, not judged: wording/evidence/
 *     novel/fact flags out of range.
 * Exhaustive grid: 5 wordings x 64 fact tuples
 * (2^6 fact flags) x 32 evidence masks x novel.
 * Row count, multiplied out in full: 5 x 64 = 320,
 * 320 x 32 = 10240, 10240 x 2 = 20480 rows, against
 * an oracle that restates the rules as a required-
 * evidence mask plus a required-facts mask per
 * wording, plus hand-computed fixtures.
 * Distinct from audit-33 (evidence tier of the work)
 * and audit-24 (extremal wording): this is whether
 * the searched universe supports first/only at all.
 * Own code, libc only, no Python. Search-scope
 * reasoning is classical prior art, surveyed to
 * avoid laundering, not claimed; no novelty/AGI
 * claim.
 * Limits: synthetic rows, runs nothing, caller
 * classifies the wording and supplies the facts
 * (whether the search was truly exhaustive, whether
 * the scope was drawn to exclude rivals, and
 * whether the dates are trustworthy are not judged).
 * The definitions are stipulated: "first" here is
 * earliest dated instance in the stated scope, and
 * unscoped "only" is admitted only over a closed
 * universe; claims outside that must be scoped or
 * not worded by this gate.
 * What is NOT established by any publishable row:
 * that the underlying claim is true.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_ONE_OF = 1, W_FIRST_IN_SCOPE = 2,
    W_ONLY_IN_SCOPE = 3, W_ONLY_UNSCOPED = 4,
    W_COUNT = 5
};

/* Reported-evidence bits, reused as missing-evidence
 * bits in the verdict. */
enum evidence {
    E_INSTANCE_DESCRIBED = 1u, E_SCOPE_STATED = 2u,
    E_SEARCH_DESCRIBED = 4u,
    E_EXHAUSTIVENESS_REPORTED = 8u,
    E_PRIORITY_REPORTED = 16u, E_ALL = 31u
};

/* Fact bits, used by the oracle's required-facts
 * masks. */
enum fact {
    F_INSTANCE = 1u, F_SCOPE = 2u, F_EXHAUSTIVE = 4u,
    F_NO_OTHER = 8u, F_PRIORITY = 16u,
    F_UNIVERSE_CLOSED = 32u
};

/* Hard refusal reasons, above the evidence bits. */
enum reason {
    R_CONTRADICTED = 32u,  /* facts deny wording */
    R_NOVEL_WORDING = 64u,
    R_MALFORMED = 128u
};

struct claim {
    int wording;
    int instance_exists;
    int scope_defined;
    int search_exhaustive;
    int no_other_found;
    int priority_dated;
    int universe_closed;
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
        || !flag_ok(c->instance_exists)
        || !flag_ok(c->scope_defined)
        || !flag_ok(c->search_exhaustive)
        || !flag_ok(c->no_other_found)
        || !flag_ok(c->priority_dated)
        || !flag_ok(c->universe_closed)) {
        return 1;
    }
    return 0;
}

/* 0 = publishable as worded; otherwise missing-
 * evidence bits OR hard-reason bits. */
static unsigned audit_uniqueness(const struct claim *c)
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
    case W_ONE_OF:
        verdict = E_INSTANCE_DESCRIBED & ~c->evidence;
        if (!c->instance_exists) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_FIRST_IN_SCOPE:
        verdict = (E_INSTANCE_DESCRIBED | E_SCOPE_STATED
                   | E_SEARCH_DESCRIBED
                   | E_PRIORITY_REPORTED)
            & ~c->evidence;
        if (!c->instance_exists || !c->scope_defined
            || !c->search_exhaustive
            || !c->priority_dated) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_ONLY_IN_SCOPE:
        verdict = (E_INSTANCE_DESCRIBED | E_SCOPE_STATED
                   | E_SEARCH_DESCRIBED
                   | E_EXHAUSTIVENESS_REPORTED)
            & ~c->evidence;
        if (!c->instance_exists || !c->scope_defined
            || !c->search_exhaustive
            || !c->no_other_found) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    default: /* W_ONLY_UNSCOPED */
        verdict = (E_INSTANCE_DESCRIBED
                   | E_SEARCH_DESCRIBED
                   | E_EXHAUSTIVENESS_REPORTED)
            & ~c->evidence;
        if (!c->instance_exists
            || !c->search_exhaustive
            || !c->no_other_found
            || !c->universe_closed) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    }
}

/* Oracle: restates the rules as a required-evidence
 * mask and a required-facts mask per wording,
 * selected from tables -- a different formulation
 * from the switch above. Note the sibling branches:
 * first requires F_PRIORITY but not F_NO_OTHER,
 * only-in-scope the reverse. */
static unsigned oracle(const struct claim *c)
{
    static const unsigned required_evidence[W_COUNT] = {
        0u,
        E_INSTANCE_DESCRIBED,
        E_INSTANCE_DESCRIBED | E_SCOPE_STATED
            | E_SEARCH_DESCRIBED | E_PRIORITY_REPORTED,
        E_INSTANCE_DESCRIBED | E_SCOPE_STATED
            | E_SEARCH_DESCRIBED
            | E_EXHAUSTIVENESS_REPORTED,
        E_INSTANCE_DESCRIBED | E_SEARCH_DESCRIBED
            | E_EXHAUSTIVENESS_REPORTED
    };
    static const unsigned required_facts[W_COUNT] = {
        0u,
        F_INSTANCE,
        F_INSTANCE | F_SCOPE | F_EXHAUSTIVE
            | F_PRIORITY,
        F_INSTANCE | F_SCOPE | F_EXHAUSTIVE
            | F_NO_OTHER,
        F_INSTANCE | F_EXHAUSTIVE | F_NO_OTHER
            | F_UNIVERSE_CLOSED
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
    facts = (c->instance_exists ? F_INSTANCE : 0u)
        | (c->scope_defined ? F_SCOPE : 0u)
        | (c->search_exhaustive ? F_EXHAUSTIVE : 0u)
        | (c->no_other_found ? F_NO_OTHER : 0u)
        | (c->priority_dated ? F_PRIORITY : 0u)
        | (c->universe_closed
               ? F_UNIVERSE_CLOSED : 0u);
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
                   int instance_exists, int scope_defined,
                   int search_exhaustive,
                   int no_other_found,
                   int priority_dated,
                   int universe_closed,
                   unsigned evidence, int novel,
                   unsigned want)
{
    struct claim c;
    unsigned got;

    c.wording = wording;
    c.instance_exists = instance_exists;
    c.scope_defined = scope_defined;
    c.search_exhaustive = search_exhaustive;
    c.no_other_found = no_other_found;
    c.priority_dated = priority_dated;
    c.universe_closed = universe_closed;
    c.evidence = evidence;
    c.novel = novel;
    got = audit_uniqueness(&c);
    if (got != want) {
        printf("FAIL fixture %s got=%u want=%u\n",
               name, got, want);
        failures++;
    }
}

int main(void)
{
    int wi, novel, rows = 0;
    int instance, scope, exhaustive;
    int no_other, priority, closed;
    unsigned evidence, bit;

    for (wi = 0; wi < W_COUNT; wi++) {
        for (instance = 0; instance <= 1; instance++) {
        for (scope = 0; scope <= 1; scope++) {
        for (exhaustive = 0; exhaustive <= 1;
             exhaustive++) {
        for (no_other = 0; no_other <= 1; no_other++) {
        for (priority = 0; priority <= 1; priority++) {
        for (closed = 0; closed <= 1; closed++) {
            for (evidence = 0u; evidence <= E_ALL;
                 evidence++) {
                for (novel = 0; novel <= 1; novel++) {
                    struct claim c;
                    unsigned got;

                    c.wording = wi;
                    c.instance_exists = instance;
                    c.scope_defined = scope;
                    c.search_exhaustive = exhaustive;
                    c.no_other_found = no_other;
                    c.priority_dated = priority;
                    c.universe_closed = closed;
                    c.evidence = evidence;
                    c.novel = novel;
                    got = audit_uniqueness(&c);
                    rows++;
                    if (got != oracle(&c)) {
                        printf("FAIL oracle w=%d"
                               " inst=%d scope=%d"
                               " exh=%d noother=%d"
                               " pri=%d closed=%d"
                               " ev=%u novel=%d"
                               " got=%u want=%u\n",
                               wi, instance, scope,
                               exhaustive, no_other,
                               priority, closed,
                               evidence, novel, got,
                               oracle(&c));
                        failures++;
                    }
                    if (novel == 1 && got == 0u) {
                        printf("FAIL novel"
                               " publishable\n");
                        failures++;
                    }
                    /* Every publishable non-plain
                     * wording licenses plain and
                     * one-of as worded, same facts
                     * and evidence. */
                    if (got == 0u && wi > W_PLAIN) {
                        struct claim d = c;

                        d.wording = W_PLAIN;
                        if (audit_uniqueness(&d)
                            != 0u) {
                            printf("FAIL w=%d does"
                                   " not license"
                                   " plain\n", wi);
                            failures++;
                        }
                        d.wording = W_ONE_OF;
                        if (audit_uniqueness(&d)
                            != 0u) {
                            printf("FAIL w=%d does"
                                   " not license"
                                   " one-of\n", wi);
                            failures++;
                        }
                    }
                    /* No instance, no uniqueness:
                     * without an instance every
                     * non-plain wording is
                     * contradicted at full
                     * evidence. */
                    if (!instance && wi != W_PLAIN
                        && novel == 0) {
                        struct claim d = c;

                        d.evidence = E_ALL;
                        if (audit_uniqueness(&d)
                            == 0u) {
                            printf("FAIL no-instance"
                                   " publishable"
                                   " w=%d\n", wi);
                            failures++;
                        }
                    }
                    /* First is earliest, not sole:
                     * a publishable first stays
                     * publishable when other
                     * (later) instances exist, but
                     * dropping dated priority or
                     * exhaustive search unpublishes
                     * it even at full evidence. */
                    if (got == 0u
                        && wi == W_FIRST_IN_SCOPE) {
                        struct claim d = c;

                        if (!scope || !exhaustive
                            || !priority) {
                            printf("FAIL first"
                                   " invariant\n");
                            failures++;
                        }
                        d.no_other_found = 0;
                        if (audit_uniqueness(&d)
                            != 0u) {
                            printf("FAIL first"
                                   " hurt by later"
                                   " instances\n");
                            failures++;
                        }
                        d = c;
                        d.priority_dated = 0;
                        d.evidence = E_ALL;
                        if (audit_uniqueness(&d)
                            == 0u) {
                            printf("FAIL first"
                                   " without dated"
                                   " priority\n");
                            failures++;
                        }
                        d = c;
                        d.search_exhaustive = 0;
                        d.evidence = E_ALL;
                        if (audit_uniqueness(&d)
                            == 0u) {
                            printf("FAIL first"
                                   " without"
                                   " exhaustive\n");
                            failures++;
                        }
                        d = c;
                        d.scope_defined = 0;
                        d.evidence = E_ALL;
                        if (audit_uniqueness(&d)
                            == 0u) {
                            printf("FAIL first"
                                   " without scope\n");
                            failures++;
                        }
                    }
                    /* Only-in-scope is sole, not
                     * earliest: priority is
                     * irrelevant, but another
                     * instance, a non-exhaustive
                     * search, or no defined scope
                     * each unpublish it. */
                    if (got == 0u
                        && wi == W_ONLY_IN_SCOPE) {
                        struct claim d = c;

                        if (!scope || !exhaustive
                            || !no_other) {
                            printf("FAIL only-in"
                                   " invariant\n");
                            failures++;
                        }
                        d.priority_dated = 0;
                        if (audit_uniqueness(&d)
                            != 0u) {
                            printf("FAIL only-in"
                                   " needs"
                                   " priority\n");
                            failures++;
                        }
                        d = c;
                        d.no_other_found = 0;
                        d.evidence = E_ALL;
                        if (audit_uniqueness(&d)
                            == 0u) {
                            printf("FAIL only-in"
                                   " with another\n");
                            failures++;
                        }
                        d = c;
                        d.search_exhaustive = 0;
                        d.evidence = E_ALL;
                        if (audit_uniqueness(&d)
                            == 0u) {
                            printf("FAIL only-in"
                                   " narrow search\n");
                            failures++;
                        }
                        d = c;
                        d.scope_defined = 0;
                        d.evidence = E_ALL;
                        if (audit_uniqueness(&d)
                            == 0u) {
                            printf("FAIL only-in"
                                   " without scope\n");
                            failures++;
                        }
                    }
                    /* Unscoped only needs a closed
                     * universe and no other; it
                     * does not need a stated scope
                     * (that would scope it), and
                     * dropping closure unpublishes
                     * it at full evidence. */
                    if (got == 0u
                        && wi == W_ONLY_UNSCOPED) {
                        struct claim d = c;

                        if (!exhaustive || !no_other
                            || !closed) {
                            printf("FAIL unscoped"
                                   " invariant\n");
                            failures++;
                        }
                        d.evidence = evidence
                            & ~E_SCOPE_STATED;
                        if (audit_uniqueness(&d)
                            != 0u) {
                            printf("FAIL unscoped"
                                   " needs stated"
                                   " scope\n");
                            failures++;
                        }
                        d = c;
                        d.universe_closed = 0;
                        d.evidence = E_ALL;
                        if (audit_uniqueness(&d)
                            == 0u) {
                            printf("FAIL unscoped"
                                   " open universe\n");
                            failures++;
                        }
                        d = c;
                        d.no_other_found = 0;
                        d.evidence = E_ALL;
                        if (audit_uniqueness(&d)
                            == 0u) {
                            printf("FAIL unscoped"
                                   " with another\n");
                            failures++;
                        }
                    }
                    /* Monotonicity: more reported
                     * evidence never unpublishes. */
                    if (got == 0u) {
                        for (bit = 1u;
                             bit <= E_PRIORITY_REPORTED;
                             bit <<= 1) {
                            struct claim d = c;

                            d.evidence = evidence | bit;
                            if (audit_uniqueness(&d)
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
    }
    /* 5 x 64 x 32 x 2 = 20480 (see header). */
    if (rows != 20480) {
        printf("FAIL row count %d want 20480\n", rows);
        failures++;
    }

    /* Hand-computed fixtures. */
    expect("plain, no instance, nothing reported",
           W_PLAIN, 0, 0, 0, 0, 0, 0, 0u, 0, 0u);
    expect("one of, instance described",
           W_ONE_OF, 1, 0, 0, 0, 0, 0,
           E_INSTANCE_DESCRIBED, 0, 0u);
    expect("one of but no instance exists",
           W_ONE_OF, 0, 1, 1, 1, 1, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("one of, instance undescribed",
           W_ONE_OF, 1, 0, 0, 0, 0, 0, 0u, 0,
           E_INSTANCE_DESCRIBED);
    expect("one-of underclaim of sole instance",
           W_ONE_OF, 1, 1, 1, 1, 1, 1,
           E_INSTANCE_DESCRIBED, 0, 0u);
    expect("first in scope, dated exhaustive search",
           W_FIRST_IN_SCOPE, 1, 1, 1, 0, 1, 0,
           E_INSTANCE_DESCRIBED | E_SCOPE_STATED
               | E_SEARCH_DESCRIBED
               | E_PRIORITY_REPORTED,
           0, 0u);
    expect("first but only first noticed, undated",
           W_FIRST_IN_SCOPE, 1, 1, 1, 1, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("first but search not exhaustive",
           W_FIRST_IN_SCOPE, 1, 1, 0, 1, 1, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("first, priority unreported",
           W_FIRST_IN_SCOPE, 1, 1, 1, 0, 1, 0,
           E_INSTANCE_DESCRIBED | E_SCOPE_STATED
               | E_SEARCH_DESCRIBED,
           0, E_PRIORITY_REPORTED);
    expect("first, scope unstated",
           W_FIRST_IN_SCOPE, 1, 1, 1, 0, 1, 0,
           E_INSTANCE_DESCRIBED | E_SEARCH_DESCRIBED
               | E_PRIORITY_REPORTED,
           0, E_SCOPE_STATED);
    expect("only in scope, exhaustive, no other",
           W_ONLY_IN_SCOPE, 1, 1, 1, 1, 0, 0,
           E_INSTANCE_DESCRIBED | E_SCOPE_STATED
               | E_SEARCH_DESCRIBED
               | E_EXHAUSTIVENESS_REPORTED,
           0, 0u);
    expect("only in scope but another exists",
           W_ONLY_IN_SCOPE, 1, 1, 1, 0, 1, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("only in scope but narrow search",
           W_ONLY_IN_SCOPE, 1, 1, 0, 1, 1, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("only in scope, exhaustiveness unreported",
           W_ONLY_IN_SCOPE, 1, 1, 1, 1, 0, 0,
           E_INSTANCE_DESCRIBED | E_SCOPE_STATED
               | E_SEARCH_DESCRIBED,
           0, E_EXHAUSTIVENESS_REPORTED);
    expect("only unscoped, closed universe exhausted",
           W_ONLY_UNSCOPED, 1, 0, 1, 1, 0, 1,
           E_INSTANCE_DESCRIBED | E_SEARCH_DESCRIBED
               | E_EXHAUSTIVENESS_REPORTED,
           0, 0u);
    expect("only unscoped but universe open-ended",
           W_ONLY_UNSCOPED, 1, 1, 1, 1, 1, 0, E_ALL, 0,
           R_CONTRADICTED);
    expect("only unscoped but another exists",
           W_ONLY_UNSCOPED, 1, 0, 1, 0, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("only unscoped, search undescribed",
           W_ONLY_UNSCOPED, 1, 0, 1, 1, 0, 1,
           E_INSTANCE_DESCRIBED
               | E_EXHAUSTIVENESS_REPORTED,
           0, E_SEARCH_DESCRIBED);
    expect("novel only claim, otherwise ok",
           W_ONLY_UNSCOPED, 1, 1, 1, 1, 1, 1, E_ALL, 1,
           R_NOVEL_WORDING);
    expect("malformed wording",
           W_COUNT, 1, 1, 1, 1, 1, 1, E_ALL, 0,
           R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, 0, 0, 0, 0, 0, 0, E_ALL + 1u, 0,
           R_MALFORMED);
    expect("malformed fact flag",
           W_FIRST_IN_SCOPE, 1, 1, 2, 0, 1, 0, E_ALL, 0,
           R_MALFORMED);
    expect("malformed and novel",
           -1, 0, 0, 0, 0, 0, 0, E_ALL, 1,
           R_MALFORMED | R_NOVEL_WORDING);

    if (failures != 0) {
        printf("uniqueness_wording_audit34: %d"
               " failure(s)\n", failures);
        return 1;
    }
    printf("uniqueness_wording_audit34: ok (%d"
           " exhaustive rows vs oracle + fixtures)\n",
           rows);
    return 0;
}
