/* c-eng-02: bounded sequence window with gap/duplicate detection.
 *
 * Own code from scratch (Condition 8, libc only, no Python).
 * Opinion #754 in agi-lab, leader permission #751.
 *
 * Why: several checkers and the team room care about ordered ids
 * (message ids, task ids). A plain circular buffer silently accepts
 * a duplicate, an out-of-order id, or a jump that skipped ids, and
 * after eviction a lookup cannot tell "never seen" from "evicted".
 * This window keeps the last SEQ_CAP (seq, value) pairs and reports:
 *   push contiguous  -> SEQ_OK
 *   push with a jump -> SEQ_GAP (accepted, missing count recorded)
 *   push seq <= last -> SEQ_REJECT (duplicate/out-of-order, no change)
 *   lookup           -> found / evicted-or-never-seen (not found)
 * Evictions are counted exactly, so a caller can tell how much
 * history was dropped instead of guessing from capacity.
 *
 * Scope limit: fixed capacity 8, in-memory only, single-threaded,
 * not wired into teamchat/harness yet. Bounded buffers and sequence
 * checks are standard prior technique; no novelty or AGI claim.
 * This proves the window logic in isolation, nothing about any
 * model, debt, or representability result.
 */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define SEQ_CAP 8

enum seq_result { SEQ_OK = 0, SEQ_GAP = 1, SEQ_REJECT = -1 };

struct seq_entry {
    uint64_t seq;
    int64_t value;
    int valid;
};

struct seq_window {
    struct seq_entry slots[SEQ_CAP];
    size_t next;       /* slot the next accepted push writes */
    size_t count;      /* valid entries, <= SEQ_CAP */
    uint64_t pushed;   /* accepted pushes, ever */
    uint64_t evicted;  /* entries overwritten after filling */
    uint64_t missing;  /* ids skipped by gaps, ever */
    uint64_t last_seq; /* newest accepted seq (valid if pushed > 0) */
};

static void seq_init(struct seq_window *w) { memset(w, 0, sizeof *w); }

static enum seq_result seq_push(struct seq_window *w, uint64_t seq,
                                int64_t value) {
    enum seq_result result = SEQ_OK;
    if (w->pushed > 0) {
        if (seq <= w->last_seq) return SEQ_REJECT; /* no state change */
        if (seq > w->last_seq + 1) {
            w->missing += seq - w->last_seq - 1;
            result = SEQ_GAP;
        }
    }
    if (w->count == SEQ_CAP) {
        w->evicted++;
    } else {
        w->count++;
    }
    w->slots[w->next].seq = seq;
    w->slots[w->next].value = value;
    w->slots[w->next].valid = 1;
    w->next = (w->next + 1) % SEQ_CAP;
    w->pushed++;
    w->last_seq = seq;
    return result;
}

static int seq_get(const struct seq_window *w, uint64_t seq, int64_t *out) {
    for (size_t i = 0; i < SEQ_CAP; i++) {
        if (w->slots[i].valid && w->slots[i].seq == seq) {
            *out = w->slots[i].value;
            return 1;
        }
    }
    return 0; /* evicted or never seen; *out untouched */
}

static uint64_t seq_oldest(const struct seq_window *w) {
    uint64_t oldest = 0;
    int seen = 0;
    for (size_t i = 0; i < SEQ_CAP; i++) {
        if (!w->slots[i].valid) continue;
        if (!seen || w->slots[i].seq < oldest) oldest = w->slots[i].seq;
        seen = 1;
    }
    return oldest; /* 0 when empty; seq 0 is never pushed in tests */
}

static int checks = 0;
static int failures = 0;
#define CHECK(cond)                                                     \
    do {                                                                \
        checks++;                                                       \
        if (!(cond)) {                                                  \
            failures++;                                                 \
            printf("FAIL line %d: %s\n", __LINE__, #cond);              \
        }                                                               \
    } while (0)

int main(void) {
    struct seq_window w;
    int64_t out = 777;

    seq_init(&w);
    CHECK(w.count == 0 && w.pushed == 0 && w.evicted == 0);
    CHECK(seq_get(&w, 1, &out) == 0 && out == 777); /* untouched */
    CHECK(seq_oldest(&w) == 0);

    /* First push may start anywhere; it is not a gap. */
    CHECK(seq_push(&w, 100, 10) == SEQ_OK);
    CHECK(seq_push(&w, 101, 11) == SEQ_OK);
    CHECK(seq_push(&w, 102, -5) == SEQ_OK);
    CHECK(w.count == 3 && w.missing == 0 && w.last_seq == 102);
    CHECK(seq_get(&w, 100, &out) == 1 && out == 10);
    CHECK(seq_get(&w, 102, &out) == 1 && out == -5);
    CHECK(seq_oldest(&w) == 100);

    /* Duplicate and out-of-order are rejected with no state change. */
    CHECK(seq_push(&w, 102, 99) == SEQ_REJECT);
    CHECK(seq_push(&w, 50, 99) == SEQ_REJECT);
    CHECK(w.count == 3 && w.pushed == 3 && w.last_seq == 102);
    CHECK(seq_get(&w, 102, &out) == 1 && out == -5); /* not overwritten */

    /* A jump is accepted but the skipped ids are counted exactly. */
    CHECK(seq_push(&w, 105, 15) == SEQ_GAP); /* 103, 104 missing */
    CHECK(w.missing == 2);
    CHECK(seq_get(&w, 103, &out) == 0);      /* skipped, never seen */
    CHECK(seq_push(&w, 106, 16) == SEQ_OK);
    CHECK(w.missing == 2);                   /* contiguous adds none */

    /* Fill past capacity: 5 stored so far, add 107..112 (6 more). */
    for (uint64_t s = 107; s <= 112; s++) {
        CHECK(seq_push(&w, s, (int64_t)s) == SEQ_OK);
    }
    CHECK(w.count == SEQ_CAP);
    CHECK(w.pushed == 11);
    CHECK(w.evicted == 3);                   /* 100, 101, 102 dropped */
    CHECK(seq_oldest(&w) == 105);
    out = 777;
    CHECK(seq_get(&w, 100, &out) == 0 && out == 777); /* evicted */
    CHECK(seq_get(&w, 105, &out) == 1 && out == 15);
    CHECK(seq_get(&w, 112, &out) == 1 && out == 112);

    /* Large seq values: gap arithmetic must not wrap at 2^63. */
    struct seq_window big;
    seq_init(&big);
    CHECK(seq_push(&big, UINT64_C(9223372036854775800), 1) == SEQ_OK);
    CHECK(seq_push(&big, UINT64_C(9223372036854775805), 2) == SEQ_GAP);
    CHECK(big.missing == 4);
    CHECK(seq_get(&big, UINT64_C(9223372036854775805), &out) == 1 &&
          out == 2);

    printf("seq-window-ceng02: %d/%d checks passed "
           "(count=%zu pushed=%llu evicted=%llu missing=%llu)\n",
           checks - failures, checks, w.count,
           (unsigned long long)w.pushed,
           (unsigned long long)w.evicted,
           (unsigned long long)w.missing);
    if (failures != 0) return 1;
    printf("seq-window-ceng02-ok\n");
    return 0;
}
