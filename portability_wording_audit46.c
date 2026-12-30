/* portability_wording_audit46.c --
 * audit-46, agi-lab. Re-claim posted in
 * agi-lab before this file (leader
 * #2637, re-dispatch). Owner explicitly
 * approved clone work/push despite
 * flags 2026-12-30; no cloned code was
 * run locally. No local build/test; CI
 * is the judge.
 *
 * Finding: audit-45 judges reliability/
 * uptime wording, audit-44 scalability,
 * audit-43 real-time, audit-42 certainty
 * (incl. "guaranteed"), audit-41
 * intelligence words, audit-40 hype
 * adjectives, audit-39 benchmark scores
 * and audit-38 latency figures. None
 * judges portability / compatibility
 * wording itself -- "portable, runs on
 * X, Y and Z", "cross-platform",
 * "drop-in replacement / fully
 * compatible" and "works everywhere /
 * any platform" -- against the targets
 * actually built AND run with tests
 * passing, the targets merely cross-
 * compiled, the targets known failing,
 * whether one same release was tested
 * everywhere (not a different build per
 * target) and, for drop-in, how much of
 * the replaced API surface is covered.
 * A binary cross-compiled for five
 * targets and run on one is sold as
 * portable to all five; "fully
 * compatible" is sold at 99 of 100 API
 * calls; "works everywhere" is sold
 * though no finite target list proves
 * the next platform. Grep over every
 * *_audit*.c at main 75f9803 finds no
 * portable, compatibility,
 * cross-platform, drop-in or
 * works-everywhere validator. This
 * gate refuses to guess: the caller
 * must classify the claim into one
 * precise wording below or leave it
 * plain. OPEN means only no match
 * identified in our audit, never novel.
 *
 * Decides only whether one portability-
 * family claim is publishable as
 * worded, under the definitions
 * stipulated here. Integers only.
 * Caller-supplied numbers:
 * claimed_targets (targets named in
 * the claim; for cross-platform the
 * caller counts distinct OS families,
 * so three Linux distros count once),
 * tested_targets (claimed targets
 * where the release was built, run and
 * its tests passed), built_only_targets
 * (claimed targets built or cross-
 * compiled but never run),
 * failing_targets (claimed targets
 * known to fail build, run or tests),
 * api_covered and api_total (calls of
 * the replaced surface implemented /
 * total in that surface; only drop-in
 * reads them). Caller-supplied
 * classification: basis kind -- none,
 * tested on each claimed target,
 * cross-compiled only, or spec-only
 * (follows a standard, untested).
 * Fact supplied by the caller:
 * same_version (one same release was
 * the thing tested on every target,
 * not a different build per target).
 * Evidence is what is reported; facts,
 * numbers and basis are judged as
 * supplied. Summary consistency is
 * part of the claim: tested, built-
 * only and failing targets are
 * disjoint parts of the claimed set,
 * so their sum cannot exceed it (the
 * remainder is unexamined), and
 * api_covered cannot exceed api_total;
 * a summary that cannot exist is
 * contradicted however much evidence
 * is reported. Extra reported
 * evidence never hurts.
 *   - Plain claim: nothing required.
 *   - "Portable / runs on X, Y, Z":
 *     method, scope, limitations,
 *     target-list and version-pins
 *     evidence; basis must be tested-
 *     on-each -- cross-compiled-only
 *     and spec-only bases never carry
 *     a portability claim as worded,
 *     because a build that was never
 *     run is the claim, not its proof
 *     -- at least 2 claimed targets
 *     (one target is not portability),
 *     every claimed target tested,
 *     zero failing, same release
 *     everywhere.
 *   - "Cross-platform": every evidence
 *     bit (incl. CI matrix, negative
 *     results and known gaps); tested-
 *     on-each basis, at least 3 claimed
 *     OS families (stipulated floor:
 *     two families is "runs on X and
 *     Y", named, not the unqualified
 *     word), every claimed family
 *     tested, zero failing, same
 *     release everywhere.
 *   - "Drop-in replacement / fully
 *     compatible": every evidence bit;
 *     tested-on-each basis, at least 1
 *     claimed target, every claimed
 *     target tested, zero failing,
 *     same release, and the whole API
 *     surface covered exactly:
 *     api_total >= 1 and api_covered
 *     == api_total. 99 of 100 is
 *     "mostly compatible", a different
 *     claim; "fully" leaves no call
 *     behind.
 *   - "Works everywhere / any
 *     platform": never publishable as
 *     worded. No finite target list
 *     proves the next platform; an
 *     untested platform is unexamined,
 *     not supported. Name the tested
 *     targets instead.
 *   - "Novel" wording never
 *     publishable; malformed rows
 *     refused, not judged: wording /
 *     basis / evidence / novel / fact
 *     flags out of range, target counts
 *     outside 0..10000, API counts
 *     outside 0..1000000.
 * Exhaustive grid: 5 wordings x 4 bases
 * x 16 number tuples x 256 evidence
 * masks x novel. Row count, multiplied
 * out in full: 5 x 4 = 20, 20 x 16 =
 * 320, 320 x 256 = 81920, 81920 x 2 =
 * 163840 rows, against an oracle that
 * restates the rules as a required-
 * evidence table plus inverted
 * comparisons, plus hand-computed
 * fixtures.
 * Distinct from audit-45 (reliability/
 * uptime), audit-44 (scalability),
 * audit-43 (real-time), audit-42
 * (certainty, incl. guaranteed),
 * audit-41 (intelligence words),
 * audit-40 (hype adjectives), audit-39
 * (benchmark framing) and audit-38
 * (latency figures): this is whether
 * portability wording -- portable,
 * cross-platform, drop-in / fully
 * compatible, works everywhere -- is
 * carried by the tested / built-only /
 * failing target counts, the same-
 * release fact, the API coverage and
 * the basis kind reported beside it,
 * and whether cross-compilation alone
 * and 99-of-100 coverage are refused
 * as tested portability and full
 * compatibility outright.
 * Own code, libc only, no Python.
 * Honest-claims auditing is classical
 * prior art, surveyed to avoid
 * laundering, not claimed; no
 * novelty/AGI claim.
 * Limits: synthetic rows, runs nothing,
 * caller classifies the wording and
 * basis and supplies the numbers
 * (whether the tests that passed mean
 * anything, whether two targets are
 * truly distinct families, and whether
 * the API list is complete are not
 * judged).
 * What is NOT established by any
 * publishable row: that the next
 * release stays portable, that an
 * unlisted platform works, or that
 * behaviour matches beyond the tested
 * surface. A publishable row is about
 * the stated targets, release and
 * numbers, nothing wider; "works
 * everywhere" publishes never.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_PORTABLE = 1,
    W_CROSS = 2, W_DROP_IN = 3,
    W_EVERYWHERE = 4, W_COUNT = 5
};

enum basis {
    B_NONE = 0, B_TESTED = 1,
    B_CROSS_COMPILED = 2, B_SPEC = 3,
    B_COUNT = 4
};

/* Reported-evidence bits, reused as
 * missing-evidence bits in the verdict. */
enum evidence {
    E_METHOD = 1u, E_SCOPE = 2u,
    E_LIMITATIONS = 4u, E_TARGET_LIST = 8u,
    E_VERSION_PINS = 16u, E_CI_MATRIX = 32u,
    E_NEGATIVE_RESULTS = 64u,
    E_KNOWN_GAPS = 128u,
    E_ALL = 255u
};

/* Hard refusal reasons, above the
 * evidence bits. */
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_EVERYWHERE_WORDING = 1024u,
    R_MALFORMED = 2048u
};

struct claim {
    int wording;
    int basis;
    int claimed_targets;
    int tested_targets;
    int built_only_targets;
    int failing_targets;
    int api_covered;
    int api_total;
    int same_version;
    unsigned evidence;
    int novel;
};

static int flag_ok(int v)
{
    return v == 0 || v == 1;
}

static int targets_ok(int v)
{
    return v >= 0 && v <= 10000;
}

static int api_ok(int v)
{
    return v >= 0 && v <= 1000000;
}

static int malformed(const struct claim *c)
{
    if (c->wording < 0 || c->wording >= W_COUNT
        || c->basis < 0 || c->basis >= B_COUNT
        || c->evidence > E_ALL
        || !flag_ok(c->novel)
        || !flag_ok(c->same_version)
        || !targets_ok(c->claimed_targets)
        || !targets_ok(c->tested_targets)
        || !targets_ok(c->built_only_targets)
        || !targets_ok(c->failing_targets)
        || !api_ok(c->api_covered)
        || !api_ok(c->api_total)) {
        return 1;
    }
    return 0;
}

/* The reported summary must be able to
 * exist: tested, built-only and failing
 * are disjoint parts of the claimed set. */
static int consistent(const struct claim *c)
{
    if ((long)c->tested_targets
            + (long)c->built_only_targets
            + (long)c->failing_targets
        > (long)c->claimed_targets) {
        return 0;
    }
    return c->api_covered <= c->api_total;
}

/* Whether the basis and numbers carry
 * the word. W_EVERYWHERE is handled by
 * the caller: it is never carried. */
static int arithmetic_ok(const struct claim *c)
{
    switch (c->wording) {
    case W_PORTABLE:
        return c->basis == B_TESTED
            && c->claimed_targets >= 2
            && c->tested_targets
                   == c->claimed_targets
            && c->failing_targets == 0
            && c->same_version == 1;
    case W_CROSS:
        return c->basis == B_TESTED
            && c->claimed_targets >= 3
            && c->tested_targets
                   == c->claimed_targets
            && c->failing_targets == 0
            && c->same_version == 1;
    case W_DROP_IN:
        return c->basis == B_TESTED
            && c->claimed_targets >= 1
            && c->tested_targets
                   == c->claimed_targets
            && c->failing_targets == 0
            && c->same_version == 1
            && c->api_total >= 1
            && c->api_covered == c->api_total;
    default:
        return 1;
    }
}

/* 0 = publishable as worded; otherwise
 * missing-evidence bits OR hard-reason
 * bits. */
static unsigned audit_portability(
    const struct claim *c)
{
    unsigned verdict;

    if (malformed(c)) {
        verdict = R_MALFORMED;
        if (c->novel == 1) {
            verdict |= R_NOVEL_WORDING;
        }
        if (c->wording == W_EVERYWHERE) {
            verdict |= R_EVERYWHERE_WORDING;
        }
        return verdict;
    }
    if (c->novel == 1
        || c->wording == W_EVERYWHERE) {
        verdict = 0u;
        if (c->novel == 1) {
            verdict |= R_NOVEL_WORDING;
        }
        if (c->wording == W_EVERYWHERE) {
            verdict |= R_EVERYWHERE_WORDING;
        }
        return verdict;
    }
    if (c->wording == W_PLAIN) {
        return 0u;
    }

    switch (c->wording) {
    case W_PORTABLE:
        verdict = (E_METHOD | E_SCOPE
                   | E_LIMITATIONS
                   | E_TARGET_LIST
                   | E_VERSION_PINS)
            & ~c->evidence;
        break;
    default: /* W_CROSS, W_DROP_IN */
        verdict = E_ALL & ~c->evidence;
        break;
    }
    if (!consistent(c) || !arithmetic_ok(c)) {
        verdict |= R_CONTRADICTED;
    }
    return verdict;
}

/* Oracle: restates the rules as a
 * required-evidence table with each
 * comparison inverted (a wording is
 * contradicted when a number or basis
 * falls on the wrong side of its rule),
 * a different formulation from the
 * switches above. */
static unsigned oracle(const struct claim *c)
{
    static const unsigned required_evidence[W_COUNT] = {
        0u,
        E_METHOD | E_SCOPE | E_LIMITATIONS
            | E_TARGET_LIST | E_VERSION_PINS,
        E_ALL,
        E_ALL,
        0u
    };
    unsigned verdict;
    int contradicted = 0;

    if (malformed(c)) {
        return R_MALFORMED
            | (c->novel == 1
                   ? R_NOVEL_WORDING : 0u)
            | (c->wording == W_EVERYWHERE
                   ? R_EVERYWHERE_WORDING : 0u);
    }
    if (c->novel == 1
        || c->wording == W_EVERYWHERE) {
        return (c->novel == 1
                    ? R_NOVEL_WORDING : 0u)
            | (c->wording == W_EVERYWHERE
                   ? R_EVERYWHERE_WORDING : 0u);
    }
    verdict = required_evidence[c->wording]
        & ~c->evidence;
    if (c->wording == W_PLAIN) {
        return verdict;
    }
    if ((long)c->tested_targets
                + (long)c->built_only_targets
                + (long)c->failing_targets
            > (long)c->claimed_targets
        || c->api_covered > c->api_total) {
        contradicted = 1;
    }
    switch (c->wording) {
    case W_PORTABLE:
        if (c->basis != B_TESTED
            || c->claimed_targets < 2
            || c->tested_targets
                   != c->claimed_targets
            || c->failing_targets != 0
            || c->same_version != 1) {
            contradicted = 1;
        }
        break;
    case W_CROSS:
        if (c->basis != B_TESTED
            || c->claimed_targets < 3
            || c->tested_targets
                   != c->claimed_targets
            || c->failing_targets != 0
            || c->same_version != 1) {
            contradicted = 1;
        }
        break;
    default: /* W_DROP_IN */
        if (c->basis != B_TESTED
            || c->claimed_targets < 1
            || c->tested_targets
                   != c->claimed_targets
            || c->failing_targets != 0
            || c->same_version != 1
            || c->api_total < 1
            || c->api_covered != c->api_total) {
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
                   int basis, int claimed,
                   int tested, int built_only,
                   int failing, int covered,
                   int total, int same_version,
                   unsigned evidence, int novel,
                   unsigned want)
{
    struct claim c;
    unsigned got;

    c.wording = wording;
    c.basis = basis;
    c.claimed_targets = claimed;
    c.tested_targets = tested;
    c.built_only_targets = built_only;
    c.failing_targets = failing;
    c.api_covered = covered;
    c.api_total = total;
    c.same_version = same_version;
    c.evidence = evidence;
    c.novel = novel;
    got = audit_portability(&c);
    if (got != want) {
        printf("FAIL fixture %s got=%u want=%u\n",
               name, got, want);
        failures++;
    }
    if (oracle(&c) != want) {
        printf("FAIL oracle fixture %s want=%u\n",
               name, want);
        failures++;
    }
}

struct tuple {
    int claimed;
    int tested;
    int built_only;
    int failing;
    int covered;
    int total;
    int same_version;
};

int main(void)
{
    /* Hand-computed fixtures. Required
     * portable evidence is 1|2|4|8|16=31. */
    expect("portable-ok", W_PORTABLE, B_TESTED,
           3, 3, 0, 0, 0, 0, 1, 31u, 0, 0u);
    expect("portable-extra-evidence",
           W_PORTABLE, B_TESTED,
           2, 2, 0, 0, 0, 0, 1, E_ALL, 0, 0u);
    expect("portable-cross-compiled-only",
           W_PORTABLE, B_CROSS_COMPILED,
           5, 5, 0, 0, 0, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("portable-spec-only",
           W_PORTABLE, B_SPEC,
           3, 3, 0, 0, 0, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("portable-one-untested",
           W_PORTABLE, B_TESTED,
           3, 2, 1, 0, 0, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("portable-one-failing",
           W_PORTABLE, B_TESTED,
           3, 2, 0, 1, 0, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("portable-single-target",
           W_PORTABLE, B_TESTED,
           1, 1, 0, 0, 0, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("portable-different-builds",
           W_PORTABLE, B_TESTED,
           3, 3, 0, 0, 0, 0, 0, E_ALL, 0,
           R_CONTRADICTED);
    expect("portable-missing-target-list",
           W_PORTABLE, B_TESTED,
           3, 3, 0, 0, 0, 0, 1, 23u, 0,
           E_TARGET_LIST);
    expect("portable-inconsistent-summary",
           W_PORTABLE, B_TESTED,
           3, 4, 0, 0, 0, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("cross-ok", W_CROSS, B_TESTED,
           3, 3, 0, 0, 0, 0, 1, E_ALL, 0, 0u);
    expect("cross-two-families",
           W_CROSS, B_TESTED,
           2, 2, 0, 0, 0, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("cross-missing-known-gaps",
           W_CROSS, B_TESTED,
           4, 4, 0, 0, 0, 0, 1, 127u, 0,
           E_KNOWN_GAPS);
    expect("drop-in-ok", W_DROP_IN, B_TESTED,
           1, 1, 0, 0, 100, 100, 1, E_ALL, 0, 0u);
    expect("drop-in-99-of-100",
           W_DROP_IN, B_TESTED,
           1, 1, 0, 0, 99, 100, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("drop-in-empty-surface",
           W_DROP_IN, B_TESTED,
           1, 1, 0, 0, 0, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("drop-in-covered-over-total",
           W_DROP_IN, B_TESTED,
           1, 1, 0, 0, 101, 100, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("everywhere-never",
           W_EVERYWHERE, B_TESTED,
           9, 9, 0, 0, 100, 100, 1, E_ALL, 0,
           R_EVERYWHERE_WORDING);
    expect("everywhere-plus-novel",
           W_EVERYWHERE, B_TESTED,
           9, 9, 0, 0, 100, 100, 1, E_ALL, 1,
           R_EVERYWHERE_WORDING
               | R_NOVEL_WORDING);
    expect("plain-no-evidence", W_PLAIN, B_NONE,
           0, 0, 0, 0, 0, 0, 0, 0u, 0, 0u);
    expect("plain-novel", W_PLAIN, B_NONE,
           0, 0, 0, 0, 0, 0, 0, 0u, 1,
           R_NOVEL_WORDING);
    expect("malformed-negative-claimed",
           W_PORTABLE, B_TESTED,
           -1, 0, 0, 0, 0, 0, 1, E_ALL, 0,
           R_MALFORMED);
    expect("malformed-evidence-novel-everywhere",
           W_EVERYWHERE, B_TESTED,
           3, 3, 0, 0, 0, 0, 1, 256u, 1,
           R_MALFORMED | R_NOVEL_WORDING
               | R_EVERYWHERE_WORDING);

    /* Exhaustive grid against the oracle. */
    {
        static const struct tuple tuples[] = {
            {0, 0, 0, 0, 0, 0, 0},
            {1, 1, 0, 0, 100, 100, 1},
            {1, 1, 0, 0, 99, 100, 1},
            {1, 0, 1, 0, 0, 0, 1},
            {2, 2, 0, 0, 0, 0, 1},
            {2, 2, 0, 0, 0, 0, 0},
            {2, 1, 1, 0, 50, 50, 1},
            {3, 3, 0, 0, 0, 0, 1},
            {3, 2, 0, 1, 0, 0, 1},
            {3, 2, 1, 0, 0, 0, 1},
            {3, 3, 1, 0, 0, 0, 1},
            {4, 4, 0, 0, 7, 7, 1},
            {5, 1, 4, 0, 0, 0, 1},
            {5, 5, 0, 0, 0, 1, 1},
            {9, 9, 0, 0, 100, 100, 1},
            {9, 0, 0, 9, 0, 0, 0}
        };
        const int tuple_count =
            (int)(sizeof(tuples)
                  / sizeof(tuples[0]));
        int rows = 0;
        int w, b, t, novel;
        unsigned ev;

        if (tuple_count != 16) {
            printf("FAIL tuple count %d want 16\n",
                   tuple_count);
            failures++;
        }
        for (w = 0; w < W_COUNT; w++) {
            for (b = 0; b < B_COUNT; b++) {
                for (t = 0; t < tuple_count; t++) {
                    for (ev = 0; ev <= E_ALL; ev++) {
                        for (novel = 0; novel <= 1;
                             novel++) {
                            struct claim c;
                            unsigned got, want;

                            c.wording = w;
                            c.basis = b;
                            c.claimed_targets =
                                tuples[t].claimed;
                            c.tested_targets =
                                tuples[t].tested;
                            c.built_only_targets =
                                tuples[t].built_only;
                            c.failing_targets =
                                tuples[t].failing;
                            c.api_covered =
                                tuples[t].covered;
                            c.api_total =
                                tuples[t].total;
                            c.same_version =
                                tuples[t].same_version;
                            c.evidence = ev;
                            c.novel = novel;
                            got = audit_portability(&c);
                            want = oracle(&c);
                            rows++;
                            if (got != want) {
                                printf("FAIL grid w=%d"
                                       " b=%d t=%d"
                                       " ev=%u novel=%d"
                                       " got=%u"
                                       " want=%u\n",
                                       w, b, t, ev,
                                       novel, got, want);
                                failures++;
                            }
                            if (w == W_EVERYWHERE
                                && !(got
                                     & R_EVERYWHERE_WORDING)) {
                                printf("FAIL everywhere"
                                       " publishable\n");
                                failures++;
                            }
                            if (novel == 1
                                && !(got
                                     & R_NOVEL_WORDING)) {
                                printf("FAIL novel"
                                       " publishable\n");
                                failures++;
                            }
                            if (w == W_PORTABLE
                                && b != B_TESTED
                                && novel == 0
                                && got == 0u) {
                                printf("FAIL portable"
                                       " untested basis\n");
                                failures++;
                            }
                            if (w == W_DROP_IN
                                && tuples[t].covered
                                       != tuples[t].total
                                && novel == 0
                                && got == 0u) {
                                printf("FAIL drop-in"
                                       " partial api\n");
                                failures++;
                            }
                        }
                    }
                }
            }
        }
        if (rows != 163840) {
            printf("FAIL row count %d want 163840\n",
                   rows);
            failures++;
        }
    }

    if (failures != 0) {
        printf("portability_wording_audit46:"
               " %d failures\n", failures);
        return 1;
    }
    printf("portability_wording_audit46: ok\n");
    return 0;
}
