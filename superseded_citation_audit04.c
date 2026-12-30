/* superseded_citation_audit04.c -- audit-04, agi-lab.
 * Opinion #1180, leader permission #1169, owner approved whole
 * team / everyone pushes and explicitly approved clone work/push
 * despite flags 2026-12-30.
 *
 * Finding (docs/audit-04-stale-rows-followup.md): registry rows
 * N-3/N-4 and C-009 stayed readable as current after later
 * verdicts superseded them, with no successor pointer and no
 * date/reason on the old row, and a dependent row (N-4, "if
 * N-2/N-3 survive") kept its live wording while its dependency
 * changed underneath it. Existing guards do not cover this:
 * audit-06 claim_boundary checks wording axes on one row,
 * audit-03 dropped_plan checks prior-as-current plans, audit-02
 * registry_coverage checks row existence, audit-10
 * rule_precedence checks AGENTS.md rules -- none checks a
 * citation of a changed row, or a live dependent of one.
 *
 * This checker encodes only that citation decision:
 *   - A SUPERSEDED/RETIRED/SUSPENDED row cited as current
 *     support is rejected; history citation is the only form.
 *   - Any citation of a non-current row needs date/reason;
 *     a SUPERSEDED row additionally needs a successor pointer,
 *     so the verdict change stays traceable.
 *   - A live dependent of a non-current row is rejected until
 *     re-audited after the change; re-audit cures the
 *     dependency, never a stale-as-current citation.
 *   - A citation never authorises implementation (Condition 8:
 *     that needs an own-invented definition, its own novelty
 *     row, and leader permission -- none granted here).
 *   - "Novel" wording is never publishable: OPEN means only
 *     no match identified in our audit.
 *   - UNKNOWN status is rejected (audit first); a successor
 *     pointer on a CURRENT row, out-of-range status, and
 *     non-boolean flags are malformed, never normalised.
 * Exhaustive over status x 7 flags (5*128 = 640 rows) plus
 * fixtures modelled on N-3/N-4/C-003. Own code, libc only, no
 * Python. Citation auditing is standard prior technique under
 * Condition 8, surveyed to avoid laundering, not claimed; no
 * novelty/AGI claim. Limits: synthetic rows, reads no registry
 * file, proves no real row's status correct. No local build;
 * CI is the judge.
 */
#include <stdio.h>

enum status {
    S_CURRENT = 0, S_SUPERSEDED = 1, S_RETIRED = 2,
    S_SUSPENDED = 3, S_UNKNOWN = 4
};
enum { /* rejection reasons */
    R_MALFORMED = 1u, R_STALE_AS_CURRENT = 2u,
    R_UNTRACEABLE = 4u, R_DEPENDENCY_INVALIDATED = 8u,
    R_CITATION_AUTHORISES = 16u, R_NOVEL_WORDING = 32u,
    R_UNKNOWN_STATUS = 64u
};

struct citation {
    int status;             /* target row status */
    int cited_as_current;   /* cited as live support, not history */
    int authorises_impl;    /* citation claimed as build licence */
    int successor_pointer;  /* points to the superseding verdict */
    int date_reason;        /* change dated with reason recorded */
    int dependent_live;     /* citing row is a live dependent */
    int reaudit_after;      /* dependent re-audited post-change */
    int claims_novel;       /* wording claims novelty */
};

static int is_bool(int x) { return x == 0 || x == 1; }

/* 0 = citation publishable; otherwise a mask of R_* reasons. */
static unsigned audit_citation(struct citation c)
{
    unsigned r = 0u;
    if (c.status < S_CURRENT || c.status > S_UNKNOWN ||
        !is_bool(c.cited_as_current) || !is_bool(c.authorises_impl) ||
        !is_bool(c.successor_pointer) || !is_bool(c.date_reason) ||
        !is_bool(c.dependent_live) || !is_bool(c.reaudit_after) ||
        !is_bool(c.claims_novel))
        return R_MALFORMED;
    if (c.status == S_CURRENT && c.successor_pointer)
        return R_MALFORMED; /* current row has no successor yet */
    if (c.status == S_UNKNOWN)
        r |= R_UNKNOWN_STATUS;
    if (c.status != S_CURRENT) {
        if (c.cited_as_current)
            r |= R_STALE_AS_CURRENT;
        if (!c.date_reason ||
            (c.status == S_SUPERSEDED && !c.successor_pointer))
            r |= R_UNTRACEABLE;
        if (c.dependent_live && !c.reaudit_after)
            r |= R_DEPENDENCY_INVALIDATED;
    }
    if (c.authorises_impl)
        r |= R_CITATION_AUTHORISES;
    if (c.claims_novel)
        r |= R_NOVEL_WORDING;
    return r;
}

static int checks = 0, failures = 0;
#define CHECK(cond) do { checks++; if (!(cond)) { failures++; \
    printf("FAIL line %d: %s\n", __LINE__, #cond); } } while (0)

int main(void)
{
    int s, cur, auth, succ, dr, dep, re, nov;
    struct citation c;

    /* Exhaustive: every status/flag combination. */
    for (s = 0; s <= S_UNKNOWN; s++)
    for (cur = 0; cur <= 1; cur++)
    for (auth = 0; auth <= 1; auth++)
    for (succ = 0; succ <= 1; succ++)
    for (dr = 0; dr <= 1; dr++)
    for (dep = 0; dep <= 1; dep++)
    for (re = 0; re <= 1; re++)
    for (nov = 0; nov <= 1; nov++) {
        unsigned r;
        c = (struct citation){s, cur, auth, succ, dr, dep, re, nov};
        r = audit_citation(c);
        if (r == 0u) {
            /* Publishable implies every guard held. */
            CHECK(!auth && !nov);
            if (s == S_CURRENT) {
                CHECK(!succ);
            } else {
                CHECK(s != S_UNKNOWN);
                CHECK(!cur && dr);
                CHECK(s != S_SUPERSEDED || succ);
                CHECK(!dep || re);
            }
        }
        /* Each single defect alone is always caught. */
        if (auth) CHECK((r & (R_CITATION_AUTHORISES | R_MALFORMED)) != 0u);
        if (nov) CHECK((r & (R_NOVEL_WORDING | R_MALFORMED)) != 0u);
        if (s != S_CURRENT && cur)
            CHECK((r & (R_STALE_AS_CURRENT | R_MALFORMED)) != 0u);
        if (s == S_UNKNOWN)
            CHECK((r & (R_UNKNOWN_STATUS | R_MALFORMED)) != 0u);
    }

    /* N-3 stale row cited as current, live dependent N-4 not
       re-audited: stale, untraceable, dependency invalidated. */
    c = (struct citation){S_SUPERSEDED, 1, 0, 0, 0, 1, 0, 0};
    CHECK(audit_citation(c) == (R_STALE_AS_CURRENT | R_UNTRACEABLE |
                                R_DEPENDENCY_INVALIDATED));
    /* Same row as traced history, dependent re-audited: ok. */
    c = (struct citation){S_SUPERSEDED, 0, 0, 1, 1, 1, 1, 0};
    CHECK(audit_citation(c) == 0u);
    /* Re-audit never cures citing the stale row as current. */
    c = (struct citation){S_SUPERSEDED, 1, 0, 1, 1, 1, 1, 0};
    CHECK(audit_citation(c) == R_STALE_AS_CURRENT);
    /* Successor pointer without date/reason: untraceable. */
    c = (struct citation){S_SUPERSEDED, 0, 0, 1, 0, 0, 0, 0};
    CHECK(audit_citation(c) == R_UNTRACEABLE);
    /* Retired row as dated history: ok; as licence: rejected. */
    c = (struct citation){S_RETIRED, 0, 0, 0, 1, 0, 0, 0};
    CHECK(audit_citation(c) == 0u);
    c.authorises_impl = 1;
    CHECK(audit_citation(c) == R_CITATION_AUTHORISES);
    /* C-003 shape: suspended dependency, live dependent, dated
       history citation but no re-audit: dependency only. */
    c = (struct citation){S_SUSPENDED, 0, 0, 0, 1, 1, 0, 0};
    CHECK(audit_citation(c) == R_DEPENDENCY_INVALIDATED);
    c.reaudit_after = 1;
    CHECK(audit_citation(c) == 0u);
    /* Current row cited as current support: ok. */
    c = (struct citation){S_CURRENT, 1, 0, 0, 0, 1, 0, 0};
    CHECK(audit_citation(c) == 0u);
    /* Current row with a successor pointer: malformed. */
    c.successor_pointer = 1;
    CHECK(audit_citation(c) == R_MALFORMED);
    /* Novel wording on an otherwise clean citation: rejected. */
    c = (struct citation){S_CURRENT, 1, 0, 0, 0, 0, 0, 1};
    CHECK(audit_citation(c) == R_NOVEL_WORDING);
    /* Unknown status, even as dated history: audit first. */
    c = (struct citation){S_UNKNOWN, 0, 0, 0, 1, 0, 0, 0};
    CHECK(audit_citation(c) == R_UNKNOWN_STATUS);
    /* Malformed shapes never normalised. */
    c = (struct citation){S_CURRENT, 2, 0, 0, 0, 0, 0, 0};
    CHECK(audit_citation(c) == R_MALFORMED);
    c = (struct citation){99, 0, 0, 0, 0, 0, 0, 0};
    CHECK(audit_citation(c) == R_MALFORMED);
    c = (struct citation){S_RETIRED, 0, 0, 0, -1, 0, 0, 0};
    CHECK(audit_citation(c) == R_MALFORMED);

    if (failures) {
        printf("superseded_citation_audit04: %d/%d failures\n",
               failures, checks);
        return 1;
    }
    printf("superseded_citation_audit04: ok (%d checks)\n", checks);
    return 0;
}
