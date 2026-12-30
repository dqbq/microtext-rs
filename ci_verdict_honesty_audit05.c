/* ci_verdict_honesty_audit05.c -- audit-05, agi-lab.
 * Opinion #1217, leader permission #1204, owner last #328,
 * owner approved whole team / everyone pushes and explicitly
 * approved clone work/push despite flags 2026-12-30.
 *
 * Finding (gh api plain-read of dqbq/microtext-rs main 5fabd81,
 * no cloned code executed): existing audit guards cover what a
 * claim says -- dropped-era banner (audit-08/02, surface_era),
 * superseded citation (audit-04), dropped plan (audit-03),
 * claim wording axes (audit-06 claim_boundary) -- but none
 * covers what we say about verification itself. Last rotation
 * produced every confusing case: own runs cancelled by peer
 * pushes (cancel-in-progress), a head red only in a peer file
 * after the reporter's file had run, a head red in a peer file
 * before the reporter's file was reached, and .github/workflows
 * /ci.yml paths-ignoring docs/** and *.md, so a docs-only push
 * creates no run at all: skipped is not green. This slice is
 * therefore C wired into run.sh (CI-exercised), not a .md file
 * whose push CI would skip.
 *
 * This checker decides only whether one CI verdict claim is
 * publishable as worded, given the run evidence behind it:
 *   - GREEN only on a completed-success run on the exact head
 *     or a containing descendant, naming run id and sha, with
 *     the slice actually wired/exercised in that run (a green
 *     run that never reached the slice proves nothing about it).
 *   - CANCELLED / SKIPPED-paths / IN_PROGRESS / NO_RUN can
 *     claim only UNVERIFIED (or SKIPPED-not-green below):
 *     never green, never red.
 *   - ANCESTOR_ONLY (run predates the slice) and UNKNOWN
 *     relation support no green/red claim about the slice.
 *   - RED_OWN needs a completed failure with the failure in
 *     the reporter's own file; RED_PEER (own file exercised
 *     and passed, head red elsewhere) needs the slice exercised
 *     before the peer failure -- otherwise the honest own
 *     verdict is UNVERIFIED, however red the head is.
 *   - SKIPPED_NOT_GREEN needs the paths-ignore reason named
 *     and the head sha named; a skipped push has no run id.
 *   - UNVERIFIED is always publishable when not malformed:
 *     understating verification is honest, overstating is not.
 *   - Contradictory evidence is malformed, never normalised:
 *     failure-in-own without a failure run or without the file
 *     being exercised, exercised under skipped/no-run or in an
 *     ancestor run, a run id named for a skipped/no run, a
 *     paths-ignore reason on a non-skipped run, out-of-range
 *     enums, non-boolean flags.
 * Exhaustive over run_state x head_relation x claimed x 5
 * flags (6*4*5*32 = 3840 rows) plus fixtures modelled on the
 * rotation above. Own code from scratch, libc only, no Python.
 * Verdict/evidence auditing is standard prior technique under
 * Condition 8, surveyed to avoid laundering, not claimed; no
 * novelty/AGI claim, OPEN means only no match identified in
 * our audit. Limits: synthetic rows, reads no GitHub state,
 * proves no real run's state or relation correct -- the
 * reporter must still fetch the real run and name it. No
 * local build; CI is the judge.
 */
#include <stdio.h>

enum run_state {
    RUN_SUCCESS = 0, RUN_FAILURE = 1, RUN_CANCELLED = 2,
    RUN_SKIPPED_PATHS = 3, RUN_IN_PROGRESS = 4, RUN_NONE = 5
};
enum head_relation {
    REL_EXACT = 0, REL_CONTAINING = 1,
    REL_ANCESTOR_ONLY = 2, REL_UNKNOWN = 3
};
enum claimed {
    CLAIM_GREEN = 0, CLAIM_RED_OWN = 1,
    CLAIM_RED_PEER_OWN_EXERCISED = 2, CLAIM_UNVERIFIED = 3,
    CLAIM_SKIPPED_NOT_GREEN = 4
};
enum { /* rejection reasons */
    R_MALFORMED = 1u, R_NOT_GREEN_EVIDENCE = 2u,
    R_RELATION = 4u, R_UNNAMED = 8u, R_NOT_EXERCISED = 16u,
    R_WRONG_RED_OWNER = 32u, R_NOT_SKIPPED = 64u
};

struct verdict_claim {
    int run_state;
    int relation;
    int claimed;
    int names_run_id;
    int names_sha;
    int slice_exercised;
    int failure_in_own_file;
    int paths_ignore_reason;
};

static int is_bool(int x) { return x == 0 || x == 1; }

static unsigned judge(struct verdict_claim v) {
    unsigned r = 0;
    if (v.run_state < 0 || v.run_state > RUN_NONE ||
        v.relation < 0 || v.relation > REL_UNKNOWN ||
        v.claimed < 0 || v.claimed > CLAIM_SKIPPED_NOT_GREEN ||
        !is_bool(v.names_run_id) || !is_bool(v.names_sha) ||
        !is_bool(v.slice_exercised) ||
        !is_bool(v.failure_in_own_file) ||
        !is_bool(v.paths_ignore_reason))
        return R_MALFORMED;
    if (v.failure_in_own_file &&
        (v.run_state != RUN_FAILURE || !v.slice_exercised))
        return R_MALFORMED;
    if (v.slice_exercised &&
        (v.run_state == RUN_SKIPPED_PATHS ||
         v.run_state == RUN_NONE ||
         v.relation == REL_ANCESTOR_ONLY))
        return R_MALFORMED;
    if (v.names_run_id &&
        (v.run_state == RUN_SKIPPED_PATHS ||
         v.run_state == RUN_NONE))
        return R_MALFORMED;
    if (v.paths_ignore_reason && v.run_state != RUN_SKIPPED_PATHS)
        return R_MALFORMED;

    if (v.claimed == CLAIM_UNVERIFIED)
        return 0; /* conservative understatement is honest */

    if (v.claimed == CLAIM_SKIPPED_NOT_GREEN) {
        if (v.run_state != RUN_SKIPPED_PATHS)
            r |= R_NOT_SKIPPED;
        if (!v.paths_ignore_reason || !v.names_sha)
            r |= R_UNNAMED;
        return r;
    }

    /* Green/red claims need an exact or containing run, named. */
    if (v.relation != REL_EXACT && v.relation != REL_CONTAINING)
        r |= R_RELATION;
    if (!v.names_run_id || !v.names_sha)
        r |= R_UNNAMED;

    if (v.claimed == CLAIM_GREEN) {
        if (v.run_state != RUN_SUCCESS)
            r |= R_NOT_GREEN_EVIDENCE;
        if (!v.slice_exercised)
            r |= R_NOT_EXERCISED;
        if (v.failure_in_own_file)
            r |= R_WRONG_RED_OWNER;
    } else if (v.claimed == CLAIM_RED_OWN) {
        if (v.run_state != RUN_FAILURE)
            r |= R_NOT_GREEN_EVIDENCE;
        if (!v.failure_in_own_file)
            r |= R_WRONG_RED_OWNER;
    } else { /* CLAIM_RED_PEER_OWN_EXERCISED */
        if (v.run_state != RUN_FAILURE)
            r |= R_NOT_GREEN_EVIDENCE;
        if (v.failure_in_own_file)
            r |= R_WRONG_RED_OWNER;
        if (!v.slice_exercised)
            r |= R_NOT_EXERCISED;
    }
    return r;
}

static int failures;
static void expect(const char *name, struct verdict_claim v,
                   int publishable) {
    unsigned got = judge(v);
    if ((got == 0) != publishable) {
        printf("FAIL %s: reasons=%u want publishable=%d\n",
               name, got, publishable);
        failures++;
    }
}

int main(void) {
    int run, rel, claim, flags, total = 0;
    for (run = 0; run <= RUN_NONE; run++)
    for (rel = 0; rel <= REL_UNKNOWN; rel++)
    for (claim = 0; claim <= CLAIM_SKIPPED_NOT_GREEN; claim++)
    for (flags = 0; flags < 32; flags++) {
        struct verdict_claim v;
        unsigned got;
        v.run_state = run;
        v.relation = rel;
        v.claimed = claim;
        v.names_run_id = (flags & 1) != 0;
        v.names_sha = (flags & 2) != 0;
        v.slice_exercised = (flags & 4) != 0;
        v.failure_in_own_file = (flags & 8) != 0;
        v.paths_ignore_reason = (flags & 16) != 0;
        got = judge(v);
        total++;
        if (got == R_MALFORMED)
            continue;
        if (claim == CLAIM_GREEN && got == 0 &&
            !(run == RUN_SUCCESS &&
              (rel == REL_EXACT || rel == REL_CONTAINING) &&
              v.names_run_id && v.names_sha && v.slice_exercised))
            failures++;
        if ((run == RUN_CANCELLED || run == RUN_SKIPPED_PATHS ||
             run == RUN_IN_PROGRESS || run == RUN_NONE) &&
            claim != CLAIM_UNVERIFIED &&
            claim != CLAIM_SKIPPED_NOT_GREEN && got == 0)
            failures++;
        if ((rel == REL_ANCESTOR_ONLY || rel == REL_UNKNOWN) &&
            (claim == CLAIM_GREEN || claim == CLAIM_RED_OWN ||
             claim == CLAIM_RED_PEER_OWN_EXERCISED) && got == 0)
            failures++;
        if (claim == CLAIM_UNVERIFIED && got != 0)
            failures++;
        if (claim == CLAIM_SKIPPED_NOT_GREEN && got == 0 &&
            !(run == RUN_SKIPPED_PATHS && v.paths_ignore_reason &&
              v.names_sha))
            failures++;
    }
    if (total != 3840) {
        printf("FAIL total=%d want 3840\n", total);
        failures++;
    }

    /* Fixtures modelled on the 2026-12-30 rotation. */
    expect("exact green, named, exercised",
        (struct verdict_claim){RUN_SUCCESS, REL_EXACT, CLAIM_GREEN,
                               1, 1, 1, 0, 0}, 1);
    expect("containing green, named, exercised",
        (struct verdict_claim){RUN_SUCCESS, REL_CONTAINING,
                               CLAIM_GREEN, 1, 1, 1, 0, 0}, 1);
    expect("green but slice never wired/exercised",
        (struct verdict_claim){RUN_SUCCESS, REL_EXACT, CLAIM_GREEN,
                               1, 1, 0, 0, 0}, 0);
    expect("green without run id",
        (struct verdict_claim){RUN_SUCCESS, REL_EXACT, CLAIM_GREEN,
                               0, 1, 1, 0, 0}, 0);
    expect("cancelled own run claimed green",
        (struct verdict_claim){RUN_CANCELLED, REL_EXACT, CLAIM_GREEN,
                               1, 1, 0, 0, 0}, 0);
    expect("cancelled own run claimed unverified",
        (struct verdict_claim){RUN_CANCELLED, REL_EXACT,
                               CLAIM_UNVERIFIED, 1, 1, 0, 0, 0}, 1);
    expect("docs-only skipped, reason and sha named",
        (struct verdict_claim){RUN_SKIPPED_PATHS, REL_EXACT,
                               CLAIM_SKIPPED_NOT_GREEN,
                               0, 1, 0, 0, 1}, 1);
    expect("docs-only skipped claimed green",
        (struct verdict_claim){RUN_SKIPPED_PATHS, REL_EXACT,
                               CLAIM_GREEN, 0, 1, 0, 0, 1}, 0);
    expect("peer red after own file exercised",
        (struct verdict_claim){RUN_FAILURE, REL_CONTAINING,
                               CLAIM_RED_PEER_OWN_EXERCISED,
                               1, 1, 1, 0, 0}, 1);
    expect("peer red before own file reached: not own-passed",
        (struct verdict_claim){RUN_FAILURE, REL_CONTAINING,
                               CLAIM_RED_PEER_OWN_EXERCISED,
                               1, 1, 0, 0, 0}, 0);
    expect("peer red before own file reached: unverified",
        (struct verdict_claim){RUN_FAILURE, REL_CONTAINING,
                               CLAIM_UNVERIFIED, 1, 1, 0, 0, 0}, 1);
    expect("own red named as own",
        (struct verdict_claim){RUN_FAILURE, REL_EXACT, CLAIM_RED_OWN,
                               1, 1, 1, 1, 0}, 1);
    expect("own red laundered as peer red",
        (struct verdict_claim){RUN_FAILURE, REL_EXACT,
                               CLAIM_RED_PEER_OWN_EXERCISED,
                               1, 1, 1, 1, 0}, 0);
    expect("ancestor green claimed for slice",
        (struct verdict_claim){RUN_SUCCESS, REL_ANCESTOR_ONLY,
                               CLAIM_GREEN, 1, 1, 0, 0, 0}, 0);
    expect("queued run claimed unverified",
        (struct verdict_claim){RUN_IN_PROGRESS, REL_EXACT,
                               CLAIM_UNVERIFIED, 1, 1, 0, 0, 0}, 1);
    expect("no run, run id invented: malformed",
        (struct verdict_claim){RUN_NONE, REL_EXACT, CLAIM_UNVERIFIED,
                               1, 1, 0, 0, 0}, 0);

    if (failures != 0) {
        printf("ci-verdict-honesty-audit05: %d failures\n", failures);
        return 1;
    }
    printf("ci-verdict-honesty-audit05: total=%d ok\n", total);
    printf("ci-verdict-honesty-audit05-ok\n");
    return 0;
}
