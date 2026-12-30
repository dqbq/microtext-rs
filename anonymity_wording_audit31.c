/* anonymity_wording_audit31.c -- audit-31, agi-lab.
 * Leader permission #2042, owner explicitly approved
 * clone work/push despite flags 2026-12-30. Opinion
 * posted in agi-lab as #2061 before this file. Clone
 * was execution-risk flagged, so this is published
 * via the plain-read GitHub API route; no repo code
 * run locally, no local build/test, CI is the judge.
 *
 * Finding: earlier wording guards judge maturity
 * (audit-30), sampling (audit-29), significance
 * (audit-19) and the like. None judges identity
 * wording: a dataset with a stable pseudonym and a
 * retained linkage key sold as "anonymous", raw
 * records sold as "aggregate-only", or identified
 * records released publicly under a "confidential"
 * label. OPEN means only no match identified in
 * our audit, never novel.
 *
 * Decides only whether one identity-family claim is
 * publishable as worded. Facts are supplied by the
 * caller and judged as supplied: direct identifiers
 * in the release, a stable pseudonym per person, a
 * linkage key retained anywhere, raw (record-level)
 * records released, public release, and min_group
 * (size of the smallest released group/cell, or of
 * the smallest quasi-identifier equivalence class
 * for record-level releases).
 *   - Plain claim: nothing required.
 *   - "Confidential": access-control evidence, and
 *     not publicly released. Direct identifiers may
 *     be present -- that is what confidentiality is
 *     for -- but confidentiality is not anonymity.
 *   - "Aggregate-only": small-cell-suppression
 *     evidence; no raw records, no direct
 *     identifiers, min_group >= 5. One released
 *     record or one tiny cell contradicts it however
 *     much evidence is reported.
 *   - "De-identified": quasi-identifier-reduction
 *     and re-identification-assessment evidence; no
 *     direct identifiers. A stable pseudonym or a
 *     retained linkage key may remain, which is
 *     exactly why de-identified is not anonymous.
 *   - "Pseudonymous": key-separation evidence; a
 *     stable pseudonym actually present and no
 *     direct identifiers in the release. Without a
 *     pseudonym the wording is false, not weaker.
 *   - "Anonymous": re-identification-assessment and
 *     small-cell-suppression evidence; no direct
 *     identifiers, no stable pseudonym, no retained
 *     linkage key, min_group >= 5. Any one of those
 *     three identity handles contradicts anonymity
 *     at any evidence level: pseudonymous,
 *     de-identified, aggregate and confidential are
 *     weaker, different claims, never synonyms.
 * Extra reported evidence never hurts. Evidence is
 * what is reported; facts are judged as supplied.
 *   - "Novel" wording never publishable; malformed
 *     rows refused, not judged: wording/evidence/
 *     novel/fact flags out of range, min_group
 *     outside 0..1000000.
 * Exhaustive grid: 6 wordings x 64 fact tuples
 * (2^5 fact flags x min_group in {1,5}) x 32
 * evidence masks x novel. Row count, multiplied
 * out in full: 6 x 64 = 384, 384 x 32 = 12288,
 * 12288 x 2 = 24576 rows, against an oracle that
 * restates the rules as a required-evidence mask
 * plus fact predicates, plus hand-computed
 * fixtures.
 * Distinct from audit-30 (maturity ladder of the
 * result), audit-29 (sample vs population) and
 * audit-06 (claim boundary/scope widening): this
 * is which identity handles may survive under each
 * identity wording. Own code, libc only, no
 * Python. Anonymisation, pseudonymisation,
 * de-identification and small-cell suppression are
 * classical prior art, surveyed to avoid
 * laundering, not claimed; no novelty/AGI claim.
 * Limits: synthetic rows, reads no dataset or
 * registry, caller classifies the wording and
 * supplies the facts (whether a claimed suppression
 * was done correctly, whether quasi-identifiers
 * were truly reduced, and whether a linkage key
 * exists undisclosed are not judged). Wording and
 * fact invariants only; what is NOT established by
 * any publishable row: that nobody can in fact be
 * re-identified.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_CONFIDENTIAL = 1, W_AGGREGATE = 2,
    W_DEIDENTIFIED = 3, W_PSEUDONYMOUS = 4,
    W_ANONYMOUS = 5, W_COUNT = 6
};

/* Reported-evidence bits, reused as missing-evidence
 * bits in the verdict. */
enum evidence {
    E_ACCESS_CONTROL = 1u, E_SMALL_CELL_SUPPRESSION = 2u,
    E_REID_ASSESSMENT = 4u, E_QUASI_REDUCTION = 8u,
    E_KEY_SEPARATION = 16u, E_ALL = 31u
};

/* Hard refusal reasons, above the evidence bits. */
enum reason {
    R_CONTRADICTED = 32u,  /* facts deny wording */
    R_NOVEL_WORDING = 64u,
    R_MALFORMED = 128u
};

#define MIN_GROUP_FLOOR 5L

struct claim {
    int wording;
    int direct_ids;
    int stable_pseudonym;
    int linkage_key;
    int raw_records;
    int public_release;
    long min_group;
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
        || !flag_ok(c->direct_ids)
        || !flag_ok(c->stable_pseudonym)
        || !flag_ok(c->linkage_key)
        || !flag_ok(c->raw_records)
        || !flag_ok(c->public_release)
        || c->min_group < 0
        || c->min_group > 1000000L) {
        return 1;
    }
    return 0;
}

/* 0 = publishable as worded; otherwise missing-evidence
 * bits OR hard-reason bits. */
static unsigned audit_anonymity(const struct claim *c)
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
    case W_CONFIDENTIAL:
        verdict = E_ACCESS_CONTROL & ~c->evidence;
        if (c->public_release) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_AGGREGATE:
        verdict = E_SMALL_CELL_SUPPRESSION & ~c->evidence;
        if (c->raw_records || c->direct_ids
            || c->min_group < MIN_GROUP_FLOOR) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_DEIDENTIFIED:
        verdict = (E_QUASI_REDUCTION | E_REID_ASSESSMENT)
            & ~c->evidence;
        if (c->direct_ids) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_PSEUDONYMOUS:
        verdict = E_KEY_SEPARATION & ~c->evidence;
        if (c->direct_ids || !c->stable_pseudonym) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    default: /* W_ANONYMOUS */
        verdict = (E_REID_ASSESSMENT
                   | E_SMALL_CELL_SUPPRESSION)
            & ~c->evidence;
        if (c->direct_ids || c->stable_pseudonym
            || c->linkage_key
            || c->min_group < MIN_GROUP_FLOOR) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    }
}

/* Oracle: restates the rules as a required-evidence
 * mask per wording plus fact predicates. */
static unsigned oracle(const struct claim *c)
{
    static const unsigned required[W_COUNT] = {
        0u,
        E_ACCESS_CONTROL,
        E_SMALL_CELL_SUPPRESSION,
        E_QUASI_REDUCTION | E_REID_ASSESSMENT,
        E_KEY_SEPARATION,
        E_REID_ASSESSMENT | E_SMALL_CELL_SUPPRESSION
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
    case W_CONFIDENTIAL:
        holds = !c->public_release;
        break;
    case W_AGGREGATE:
        holds = !c->raw_records && !c->direct_ids
            && c->min_group >= MIN_GROUP_FLOOR;
        break;
    case W_DEIDENTIFIED:
        holds = !c->direct_ids;
        break;
    case W_PSEUDONYMOUS:
        holds = !c->direct_ids && c->stable_pseudonym;
        break;
    case W_ANONYMOUS:
        holds = !c->direct_ids && !c->stable_pseudonym
            && !c->linkage_key
            && c->min_group >= MIN_GROUP_FLOOR;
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
                   int direct_ids, int stable_pseudonym,
                   int linkage_key, int raw_records,
                   int public_release, long min_group,
                   unsigned evidence, int novel,
                   unsigned want)
{
    struct claim c;
    unsigned got;

    c.wording = wording;
    c.direct_ids = direct_ids;
    c.stable_pseudonym = stable_pseudonym;
    c.linkage_key = linkage_key;
    c.raw_records = raw_records;
    c.public_release = public_release;
    c.min_group = min_group;
    c.evidence = evidence;
    c.novel = novel;
    got = audit_anonymity(&c);
    if (got != want) {
        printf("FAIL fixture %s got=%u want=%u\n",
               name, got, want);
        failures++;
    }
}

int main(void)
{
    static const long group_sizes[2] = {1, 5};
    int wi, novel, rows = 0;
    int direct, pseudo, linkage, raw, public_rel, gi;
    unsigned evidence, bit;

    for (wi = 0; wi < W_COUNT; wi++) {
        for (direct = 0; direct <= 1; direct++) {
        for (pseudo = 0; pseudo <= 1; pseudo++) {
        for (linkage = 0; linkage <= 1; linkage++) {
        for (raw = 0; raw <= 1; raw++) {
        for (public_rel = 0; public_rel <= 1;
             public_rel++) {
        for (gi = 0; gi < 2; gi++) {
            for (evidence = 0u; evidence <= E_ALL;
                 evidence++) {
                for (novel = 0; novel <= 1; novel++) {
                    struct claim c;
                    unsigned got;

                    c.wording = wi;
                    c.direct_ids = direct;
                    c.stable_pseudonym = pseudo;
                    c.linkage_key = linkage;
                    c.raw_records = raw;
                    c.public_release = public_rel;
                    c.min_group = group_sizes[gi];
                    c.evidence = evidence;
                    c.novel = novel;
                    got = audit_anonymity(&c);
                    rows++;
                    if (got != oracle(&c)) {
                        printf("FAIL oracle w=%d"
                               " d=%d p=%d l=%d r=%d"
                               " pub=%d g=%ld ev=%u"
                               " novel=%d got=%u"
                               " want=%u\n",
                               wi, direct, pseudo,
                               linkage, raw, public_rel,
                               c.min_group, evidence,
                               novel, got, oracle(&c));
                        failures++;
                    }
                    if (novel == 1 && got == 0u) {
                        printf("FAIL novel"
                               " publishable\n");
                        failures++;
                    }
                    /* Anonymous is the top rung:
                     * publishable anonymous, with
                     * quasi-reduction also reported,
                     * licenses de-identified. */
                    if (got == 0u
                        && wi == W_ANONYMOUS) {
                        struct claim d = c;

                        d.wording = W_DEIDENTIFIED;
                        d.evidence = evidence
                            | E_QUASI_REDUCTION;
                        if (audit_anonymity(&d) != 0u) {
                            printf("FAIL anonymous"
                                   " implies"
                                   " deidentified\n");
                            failures++;
                        }
                        if (direct || pseudo
                            || linkage) {
                            printf("FAIL anonymous"
                                   " invariant\n");
                            failures++;
                        }
                    }
                    /* Pseudonymous is never
                     * anonymous: a stable pseudonym
                     * blocks the stronger wording
                     * even with every evidence bit
                     * reported. */
                    if (got == 0u
                        && wi == W_PSEUDONYMOUS) {
                        struct claim d = c;

                        d.wording = W_ANONYMOUS;
                        d.evidence = E_ALL;
                        if (audit_anonymity(&d) == 0u) {
                            printf("FAIL pseudonymous"
                                   " sold as"
                                   " anonymous\n");
                            failures++;
                        }
                    }
                    /* Aggregate-only publishable,
                     * with quasi-reduction and
                     * re-identification assessment
                     * also reported, licenses
                     * de-identified. */
                    if (got == 0u
                        && wi == W_AGGREGATE) {
                        struct claim d = c;

                        d.wording = W_DEIDENTIFIED;
                        d.evidence = evidence
                            | E_QUASI_REDUCTION
                            | E_REID_ASSESSMENT;
                        if (audit_anonymity(&d) != 0u) {
                            printf("FAIL aggregate"
                                   " implies"
                                   " deidentified\n");
                            failures++;
                        }
                        if (raw || direct) {
                            printf("FAIL aggregate"
                                   " invariant\n");
                            failures++;
                        }
                    }
                    /* Confidentiality is not
                     * anonymity, and a public
                     * release contradicts
                     * confidential outright. */
                    if (got == 0u
                        && wi == W_CONFIDENTIAL) {
                        struct claim d = c;

                        d.public_release = 1;
                        d.evidence = E_ALL;
                        if (audit_anonymity(&d) == 0u) {
                            printf("FAIL confidential"
                                   " public\n");
                            failures++;
                        }
                    }
                    /* Direct identifiers block
                     * every identity wording except
                     * confidential, at full
                     * evidence. */
                    if (direct && wi != W_PLAIN
                        && wi != W_CONFIDENTIAL
                        && novel == 0) {
                        struct claim d = c;

                        d.evidence = E_ALL;
                        if (audit_anonymity(&d) == 0u) {
                            printf("FAIL direct ids"
                                   " publishable"
                                   " w=%d\n", wi);
                            failures++;
                        }
                    }
                    /* Monotonicity: more reported
                     * evidence never unpublishes. */
                    if (got == 0u) {
                        for (bit = 1u;
                             bit <= E_KEY_SEPARATION;
                             bit <<= 1) {
                            struct claim d = c;

                            d.evidence = evidence | bit;
                            if (audit_anonymity(&d)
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
    /* 6 x 64 x 32 x 2 = 24576 (see header). */
    if (rows != 24576) {
        printf("FAIL row count %d want 24576\n", rows);
        failures++;
    }

    /* Hand-computed fixtures. */
    expect("plain, identified and public",
           W_PLAIN, 1, 0, 1, 1, 1, 1, 0u, 0, 0u);
    expect("confidential identified, access controlled",
           W_CONFIDENTIAL, 1, 0, 1, 1, 0, 1,
           E_ACCESS_CONTROL, 0, 0u);
    expect("confidential but publicly released",
           W_CONFIDENTIAL, 1, 0, 1, 1, 1, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("confidential, access control unreported",
           W_CONFIDENTIAL, 1, 0, 1, 1, 0, 1, 0u, 0,
           E_ACCESS_CONTROL);
    expect("aggregate-only, suppressed, groups of five",
           W_AGGREGATE, 0, 0, 1, 0, 1, 5,
           E_SMALL_CELL_SUPPRESSION, 0, 0u);
    expect("aggregate-only but raw records released",
           W_AGGREGATE, 0, 0, 0, 1, 1, 5, E_ALL, 0,
           R_CONTRADICTED);
    expect("aggregate-only with a cell of one",
           W_AGGREGATE, 0, 0, 0, 0, 1, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("aggregate-only, suppression unreported",
           W_AGGREGATE, 0, 0, 0, 0, 1, 5, 0u, 0,
           E_SMALL_CELL_SUPPRESSION);
    expect("de-identified, pseudonym and key remain",
           W_DEIDENTIFIED, 0, 1, 1, 1, 0, 1,
           E_QUASI_REDUCTION | E_REID_ASSESSMENT, 0, 0u);
    expect("de-identified but direct ids present",
           W_DEIDENTIFIED, 1, 0, 0, 1, 0, 5, E_ALL, 0,
           R_CONTRADICTED);
    expect("de-identified, re-id assessment missing",
           W_DEIDENTIFIED, 0, 1, 1, 1, 0, 5,
           E_QUASI_REDUCTION, 0, E_REID_ASSESSMENT);
    expect("pseudonymous, key separated",
           W_PSEUDONYMOUS, 0, 1, 1, 1, 0, 1,
           E_KEY_SEPARATION, 0, 0u);
    expect("pseudonymous with no pseudonym",
           W_PSEUDONYMOUS, 0, 0, 0, 1, 0, 5, E_ALL, 0,
           R_CONTRADICTED);
    expect("pseudonymous sold as anonymous",
           W_ANONYMOUS, 0, 1, 1, 1, 1, 5, E_ALL, 0,
           R_CONTRADICTED);
    expect("anonymous, no identity handle survives",
           W_ANONYMOUS, 0, 0, 0, 0, 1, 5,
           E_REID_ASSESSMENT | E_SMALL_CELL_SUPPRESSION,
           0, 0u);
    expect("anonymous but linkage key retained",
           W_ANONYMOUS, 0, 0, 1, 0, 1, 5, E_ALL, 0,
           R_CONTRADICTED);
    expect("anonymous with equivalence class of one",
           W_ANONYMOUS, 0, 0, 0, 1, 1, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("anonymous, suppression unreported",
           W_ANONYMOUS, 0, 0, 0, 0, 1, 5,
           E_REID_ASSESSMENT, 0,
           E_SMALL_CELL_SUPPRESSION);
    expect("novel anonymous claim, otherwise correct",
           W_ANONYMOUS, 0, 0, 0, 0, 1, 5, E_ALL, 1,
           R_NOVEL_WORDING);
    expect("malformed wording",
           W_COUNT, 0, 0, 0, 0, 1, 5, E_ALL, 0,
           R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, 0, 0, 0, 0, 1, 5, E_ALL + 1u, 0,
           R_MALFORMED);
    expect("malformed fact flag",
           W_ANONYMOUS, 0, 0, 2, 0, 1, 5, E_ALL, 0,
           R_MALFORMED);
    expect("negative min_group refused",
           W_AGGREGATE, 0, 0, 0, 0, 1, -1, E_ALL, 0,
           R_MALFORMED);
    expect("malformed and novel",
           -1, 0, 0, 0, 0, 1, 5, E_ALL, 1,
           R_MALFORMED | R_NOVEL_WORDING);

    if (failures != 0) {
        printf("anonymity_wording_audit31: %d"
               " failure(s)\n", failures);
        return 1;
    }
    printf("anonymity_wording_audit31: ok (%d"
           " exhaustive rows vs oracle + fixtures)\n",
           rows);
    return 0;
}
