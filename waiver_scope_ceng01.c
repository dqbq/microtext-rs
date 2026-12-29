/* waiver_scope_ceng01.c -- c-eng-01, agi-lab.
 * Opinion #937 (reply to c-eng-10 #912), leader permission #930,
 * owner explicitly approved clone work/push 2026-12-30.
 *
 * Waiver-scope provenance checker for a two-tier verdict system.
 *
 * Theorem-first framing (elementary, classical): a policy warning
 * is waived at step `now` iff there EXISTS a waiver record w with
 *   (a) the finding is not hard-invalid (hard is never waivable,
 *       whatever records exist);
 *   (b) w.warning_id equals the finding's warning id;
 *   (c) w.input_fingerprint equals this input's fingerprint
 *       (a waiver granted for one input does not silently carry
 *       to another input);
 *   (d) w.actor_id != 0 and w.reason_code != 0 (provenance:
 *       somebody named, for a stated reason);
 *   (e) w.issued_step <= now < w.expiry_step (half-open validity
 *       window; expiry_step == issued_step is an empty window
 *       that waives nothing).
 * Proof sketch: this is the definition unpacked; the only content
 * is that the checker returns mask 0 exactly under (a)-(e), which
 * the exhaustive small-domain enumeration below verifies against
 * the predicate stated independently in the test harness.
 *
 * Findings are distinct bits, never one boolean:
 *   HARD_NOT_WAIVABLE  finding is hard-invalid (precedence: this
 *                      bit alone, records are not consulted);
 *   BAD_INPUT          NULL waiver array with count > 0;
 *   NO_WAIVER          no waiver records at all;
 *   WARNING_MISMATCH   records exist, none for this warning id;
 *   SCOPE_MISMATCH     records for this warning exist, none scoped
 *                      to this input fingerprint;
 *   ANONYMOUS_ACTOR    (union over scope-matched records) some
 *                      scope-matched record has actor_id == 0;
 *   NO_REASON          some scope-matched record has
 *                      reason_code == 0;
 *   NOT_YET_VALID      some scope-matched record has
 *                      issued_step > now;
 *   EXPIRED            some scope-matched record has
 *                      now >= expiry_step.
 * If any scope-matched record satisfies (d) and (e), mask is 0
 * even if other records fail; otherwise the mask is the union of
 * the failure reasons of the scope-matched records, so a reviewer
 * sees every way the presented waivers fell short. Waived iff
 * mask == 0.
 *
 * Distinct from c-eng-09 verdict algebra (tier combination; no
 * waiver provenance/scope/expiry there) and c-eng-10 interval
 * cover. Own code from scratch, libc only, no Python
 * (Condition 8). Scoped, expiring waivers are standard prior
 * engineering technique; no novelty/AGI claim. Limits: ids and
 * fingerprints are opaque uint64 (collision resistance is the
 * caller's problem), steps are caller-supplied logical time,
 * synthetic fixtures only -- proves nothing about any real gate
 * recording honest provenance. No local build; CI is judge.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

enum {
    WAIVER_HARD_NOT_WAIVABLE = 1u << 0,
    WAIVER_BAD_INPUT         = 1u << 1,
    WAIVER_NO_WAIVER         = 1u << 2,
    WAIVER_WARNING_MISMATCH  = 1u << 3,
    WAIVER_SCOPE_MISMATCH    = 1u << 4,
    WAIVER_ANONYMOUS_ACTOR   = 1u << 5,
    WAIVER_NO_REASON         = 1u << 6,
    WAIVER_NOT_YET_VALID     = 1u << 7,
    WAIVER_EXPIRED           = 1u << 8
};

struct waiver {
    uint64_t warning_id;
    uint64_t input_fingerprint;
    uint64_t actor_id;     /* 0 = anonymous, never sufficient */
    uint32_t reason_code;  /* 0 = unstated, never sufficient */
    uint64_t issued_step;  /* inclusive */
    uint64_t expiry_step;  /* exclusive */
};

static unsigned waiver_check(int is_hard, uint64_t warning_id,
                             uint64_t input_fingerprint,
                             uint64_t now,
                             const struct waiver *waivers,
                             size_t count)
{
    unsigned mask = 0;
    int any_warning = 0;
    int any_scope = 0;
    size_t i;

    if (is_hard) return WAIVER_HARD_NOT_WAIVABLE;
    if (waivers == NULL && count > 0) return WAIVER_BAD_INPUT;
    if (count == 0) return WAIVER_NO_WAIVER;

    for (i = 0; i < count; i++) {
        const struct waiver *w = &waivers[i];
        unsigned fail = 0;
        if (w->warning_id != warning_id) continue;
        any_warning = 1;
        if (w->input_fingerprint != input_fingerprint) continue;
        any_scope = 1;
        if (w->actor_id == 0) fail |= WAIVER_ANONYMOUS_ACTOR;
        if (w->reason_code == 0) fail |= WAIVER_NO_REASON;
        if (now < w->issued_step) fail |= WAIVER_NOT_YET_VALID;
        if (now >= w->expiry_step) fail |= WAIVER_EXPIRED;
        if (fail == 0) return 0; /* one valid waiver suffices */
        mask |= fail;
    }

    if (!any_warning) return WAIVER_WARNING_MISMATCH;
    if (!any_scope) return WAIVER_SCOPE_MISMATCH;
    return mask;
}

static int checks = 0;
static int failures = 0;

static void expect(const char *name, int is_hard,
                   const struct waiver *waivers, size_t count,
                   unsigned want_mask)
{
    /* Fixed finding under test: warning 7, input fingerprint 42,
     * now = step 100. */
    unsigned got = waiver_check(is_hard, 7, 42, 100, waivers, count);
    checks++;
    if (got != want_mask) {
        failures++;
        printf("FAIL %s: mask=%u want=%u\n", name, got, want_mask);
    }
}

#define ARRAY_LEN(a) (sizeof(a) / sizeof((a)[0]))

int main(void)
{
    static const struct waiver good[] = {
        {7, 42, 9001, 3, 90, 110}
    };
    static const struct waiver good_at_issue[] = {
        {7, 42, 9001, 3, 100, 101}
    };
    static const struct waiver expired_at_expiry[] = {
        {7, 42, 9001, 3, 90, 100} /* now == expiry: half-open */
    };
    static const struct waiver empty_window[] = {
        {7, 42, 9001, 3, 100, 100}
    };
    static const struct waiver future[] = {
        {7, 42, 9001, 3, 101, 200}
    };
    static const struct waiver other_input[] = {
        {7, 43, 9001, 3, 90, 110}
    };
    static const struct waiver other_warning[] = {
        {8, 42, 9001, 3, 90, 110}
    };
    static const struct waiver anonymous[] = {
        {7, 42, 0, 3, 90, 110}
    };
    static const struct waiver no_reason[] = {
        {7, 42, 9001, 0, 90, 110}
    };
    static const struct waiver anon_and_expired[] = {
        {7, 42, 0, 3, 90, 110},
        {7, 42, 9001, 3, 10, 50}
    };
    static const struct waiver bad_then_good[] = {
        {7, 42, 0, 0, 10, 50},
        {7, 42, 9001, 3, 90, 110}
    };
    static const struct waiver scoped_but_wrong_warning_good[] = {
        {8, 42, 9001, 3, 90, 110},
        {7, 43, 9001, 3, 90, 110}
    };
    int hard, warn_match, scope_match, actor, reason, timing;

    expect("good", 0, good, ARRAY_LEN(good), 0);
    expect("good-at-issue", 0, good_at_issue,
           ARRAY_LEN(good_at_issue), 0);
    expect("hard-with-good-waiver", 1, good, ARRAY_LEN(good),
           WAIVER_HARD_NOT_WAIVABLE);
    expect("hard-no-waiver", 1, NULL, 0, WAIVER_HARD_NOT_WAIVABLE);
    expect("no-waiver", 0, NULL, 0, WAIVER_NO_WAIVER);
    expect("bad-input", 0, NULL, 2, WAIVER_BAD_INPUT);
    expect("expired-at-expiry", 0, expired_at_expiry,
           ARRAY_LEN(expired_at_expiry), WAIVER_EXPIRED);
    expect("empty-window", 0, empty_window, ARRAY_LEN(empty_window),
           WAIVER_EXPIRED);
    expect("future", 0, future, ARRAY_LEN(future),
           WAIVER_NOT_YET_VALID);
    expect("other-input", 0, other_input, ARRAY_LEN(other_input),
           WAIVER_SCOPE_MISMATCH);
    expect("other-warning", 0, other_warning,
           ARRAY_LEN(other_warning), WAIVER_WARNING_MISMATCH);
    expect("anonymous", 0, anonymous, ARRAY_LEN(anonymous),
           WAIVER_ANONYMOUS_ACTOR);
    expect("no-reason", 0, no_reason, ARRAY_LEN(no_reason),
           WAIVER_NO_REASON);
    expect("anon-and-expired-union", 0, anon_and_expired,
           ARRAY_LEN(anon_and_expired),
           WAIVER_ANONYMOUS_ACTOR | WAIVER_EXPIRED);
    expect("bad-then-good", 0, bad_then_good,
           ARRAY_LEN(bad_then_good), 0);
    expect("wrong-warning-plus-wrong-scope", 0,
           scoped_but_wrong_warning_good,
           ARRAY_LEN(scoped_but_wrong_warning_good),
           WAIVER_SCOPE_MISMATCH);

    /* Exhaustive small domain, single waiver: mask == 0 iff the
     * independently stated predicate (a)-(e) holds. Timing codes:
     * 0 = expired window [10,50), 1 = live window [90,110),
     * 2 = future window [101,200); now is fixed at 100. */
    for (hard = 0; hard <= 1; hard++)
    for (warn_match = 0; warn_match <= 1; warn_match++)
    for (scope_match = 0; scope_match <= 1; scope_match++)
    for (actor = 0; actor <= 1; actor++)
    for (reason = 0; reason <= 1; reason++)
    for (timing = 0; timing <= 2; timing++) {
        struct waiver w;
        unsigned mask;
        int spec_waived;
        w.warning_id = warn_match ? 7 : 8;
        w.input_fingerprint = scope_match ? 42 : 43;
        w.actor_id = actor ? 9001 : 0;
        w.reason_code = reason ? 3u : 0u;
        if (timing == 0) { w.issued_step = 10;  w.expiry_step = 50; }
        if (timing == 1) { w.issued_step = 90;  w.expiry_step = 110; }
        if (timing == 2) { w.issued_step = 101; w.expiry_step = 200; }
        mask = waiver_check(hard, 7, 42, 100, &w, 1);
        spec_waived = !hard && warn_match && scope_match && actor &&
                      reason && timing == 1;
        checks++;
        if ((mask == 0) != spec_waived) {
            failures++;
            printf("FAIL exhaustive hard=%d warn=%d scope=%d "
                   "actor=%d reason=%d timing=%d mask=%u\n",
                   hard, warn_match, scope_match, actor, reason,
                   timing, mask);
        }
        /* Hard findings carry exactly the hard bit, always. */
        if (hard && mask != WAIVER_HARD_NOT_WAIVABLE) {
            failures++;
            printf("FAIL hard-bit mask=%u\n", mask);
        }
    }

    printf("waiver-scope-ceng01: %d checks, %d failures\n",
           checks, failures);
    if (failures != 0) return EXIT_FAILURE;
    printf("waiver-scope-ceng01-ok\n");
    return EXIT_SUCCESS;
}
