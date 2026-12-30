/* audit-03: dropped-era plan guard.
 * A prior mechanism (Condition 8) may appear only as labelled
 * history or avoid-only survey; presented as a current plan it is
 * rejected, and history/avoid-only authorises no implementation.
 * An own mechanism presented as current needs its own
 * novelty-registry row first. "Novel" wording is never publishable:
 * OPEN means only no match identified in our audit.
 * Synthetic rows only; reads no file. Prior technique, not claimed. */
#include <stdio.h>

enum verdict { V_OK = 0, V_REJECT = 1, V_MALFORMED = 2 };

struct row {
    int prior;               /* mechanism made before (Condition 8) */
    int presented_current;   /* shown as live plan / candidate */
    int labelled_history;    /* explicitly marked dropped-era history */
    int labelled_avoid_only; /* explicitly marked avoid-only survey */
    int has_novelty_row;     /* own novelty-registry row exists */
    int claims_novel;        /* wording claims novelty */
    int claims_authorisation;/* wording authorises implementation */
};

static int is_bool(int x) { return x == 0 || x == 1; }

static enum verdict judge(struct row r) {
    if (!is_bool(r.prior) || !is_bool(r.presented_current) ||
        !is_bool(r.labelled_history) || !is_bool(r.labelled_avoid_only) ||
        !is_bool(r.has_novelty_row) || !is_bool(r.claims_novel) ||
        !is_bool(r.claims_authorisation))
        return V_MALFORMED;
    if (r.labelled_history && r.labelled_avoid_only)
        return V_MALFORMED; /* ambiguous disposition */
    if (r.presented_current && (r.labelled_history || r.labelled_avoid_only))
        return V_MALFORMED; /* live plan cannot also be history/avoid-only */
    if (r.claims_novel)
        return V_REJECT; /* OPEN is not novelty, for any row */
    if (r.prior) {
        if (r.presented_current)
            return V_REJECT; /* dropped mechanism as live plan */
        if (!r.labelled_history && !r.labelled_avoid_only)
            return V_REJECT; /* unlabelled dropped material */
        if (r.claims_authorisation)
            return V_REJECT; /* history/avoid-only authorises nothing */
        return V_OK;
    }
    if (r.presented_current && !r.has_novelty_row)
        return V_REJECT; /* own mechanism needs its row first */
    return V_OK;
}

static int failures;
static void expect(const char *name, struct row r, enum verdict want) {
    enum verdict got = judge(r);
    if (got != want) {
        printf("FAIL %s: got %d want %d\n", name, (int)got, (int)want);
        failures++;
    }
}

int main(void) {
    /* DAM-on-Adam / int4 / fused softmax-SiLU as live plan: reject,
       even with a novelty row bolted on. */
    expect("prior-current", (struct row){1,1,0,0,0,0,1}, V_REJECT);
    expect("prior-current-row", (struct row){1,1,0,0,1,0,1}, V_REJECT);
    expect("prior-unlabelled", (struct row){1,0,0,0,0,0,0}, V_REJECT);
    expect("prior-history", (struct row){1,0,1,0,0,0,0}, V_OK);
    expect("prior-avoid", (struct row){1,0,0,1,0,0,0}, V_OK);
    expect("prior-history-authorises", (struct row){1,0,1,0,0,0,1}, V_REJECT);
    expect("prior-avoid-authorises", (struct row){1,0,0,1,0,0,1}, V_REJECT);
    expect("prior-history-novel", (struct row){1,0,1,0,0,1,0}, V_REJECT);
    /* Own mechanism: row first, no novel wording. */
    expect("own-current-no-row", (struct row){0,1,0,0,0,0,1}, V_REJECT);
    expect("own-current-row", (struct row){0,1,0,0,1,0,1}, V_OK);
    expect("own-current-row-novel", (struct row){0,1,0,0,1,1,1}, V_REJECT);
    expect("own-note", (struct row){0,0,0,0,0,0,0}, V_OK);
    /* Malformed shapes. */
    expect("both-labels", (struct row){1,0,1,1,0,0,0}, V_MALFORMED);
    expect("current-and-history", (struct row){1,1,1,0,0,0,0}, V_MALFORMED);
    expect("current-and-avoid", (struct row){0,1,0,1,1,0,0}, V_MALFORMED);
    expect("non-bool", (struct row){2,0,1,0,0,0,0}, V_MALFORMED);
    expect("negative", (struct row){0,0,0,0,0,-1,0}, V_MALFORMED);
    if (failures) { printf("dropped_plan_audit03: %d failures\n", failures); return 1; }
    printf("dropped_plan_audit03: ok\n");
    return 0;
}
