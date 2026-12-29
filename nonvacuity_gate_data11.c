/* nonvacuity_gate_data11.c -- data-11, agi-lab.
 * Opinion #761 (reply to lean-07 #750), leader permission #751.
 *
 * Non-vacuity + provenance gate for dataset manifest records.
 * Motivation: an empty corpus / empty split vacuously passes overlap,
 * leakage and coverage checks -- the data-side form of lean-07's
 * empty-domain point. This gate makes non-vacuity explicit: every
 * (language x split) cell -- Bangla/English x train/held-out -- must
 * hold at least `min_per_cell` records, and the minimum itself may
 * not be configured to zero. Each record must also carry provenance:
 * a unique id, an "own:" source tag (Condition 8 own-written data),
 * and a well-formed 64-char lowercase hex sha256 field.
 *
 * Returns a failure bitmask (0 = pass) so callers see every reason,
 * not just the first. Own code from scratch, libc only. Counting and
 * shape checks are standard prior technique; no novelty/AGI claim.
 * Limit: proves counts and field shape only -- not that the Bangla
 * or English text is correct, not that a hash matches real bytes,
 * and not that held-out content is truly disjoint (that is the
 * overlap checkers' job). Records here are synthetic fixtures.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    GATE_OK = 0,
    GATE_BAD_MIN = 1 << 0,    /* min_per_cell < 1: vacuity re-armed */
    GATE_EMPTY = 1 << 1,      /* zero records at all */
    GATE_CELL_LOW = 1 << 2,   /* some lang x split cell below min */
    GATE_DUP_ID = 1 << 3,     /* duplicate record id */
    GATE_BAD_LANG = 1 << 4,   /* language not "bn" / "en" */
    GATE_BAD_SPLIT = 1 << 5,  /* split not "train" / "heldout" */
    GATE_BAD_SOURCE = 1 << 6, /* source missing or not "own:..." */
    GATE_BAD_HASH = 1 << 7    /* sha256 field not 64 lower hex */
};

typedef struct {
    const char *id;
    const char *lang;   /* "bn" or "en" */
    const char *split;  /* "train" or "heldout" */
    const char *source; /* must start with "own:" */
    const char *sha256; /* 64 lowercase hex chars */
} Record;

/* cell index: 0=bn/train 1=bn/heldout 2=en/train 3=en/heldout, -1 bad */
static int cell_of(const Record *r) {
    int lang, split;
    if (r->lang && strcmp(r->lang, "bn") == 0) lang = 0;
    else if (r->lang && strcmp(r->lang, "en") == 0) lang = 1;
    else return -1;
    if (r->split && strcmp(r->split, "train") == 0) split = 0;
    else if (r->split && strcmp(r->split, "heldout") == 0) split = 1;
    else return -2;
    return lang * 2 + split;
}

static int hash_ok(const char *h) {
    if (!h || strlen(h) != 64) return 0;
    for (int i = 0; i < 64; i++) {
        char c = h[i];
        if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f')))
            return 0;
    }
    return 1;
}

static int gate(const Record *recs, int n, int min_per_cell,
                int cells_out[4]) {
    int fail = GATE_OK;
    int cells[4] = {0, 0, 0, 0};
    if (min_per_cell < 1) fail |= GATE_BAD_MIN;
    if (!recs || n <= 0) fail |= GATE_EMPTY;
    for (int i = 0; recs && i < n; i++) {
        const Record *r = &recs[i];
        int cell = cell_of(r);
        if (cell == -1) fail |= GATE_BAD_LANG;
        else if (cell == -2) fail |= GATE_BAD_SPLIT;
        else cells[cell]++;
        if (!r->id || r->id[0] == '\0') fail |= GATE_DUP_ID;
        for (int j = 0; j < i; j++)
            if (r->id && recs[j].id && strcmp(r->id, recs[j].id) == 0)
                fail |= GATE_DUP_ID;
        if (!r->source || strncmp(r->source, "own:", 4) != 0 ||
            r->source[4] == '\0')
            fail |= GATE_BAD_SOURCE;
        if (!hash_ok(r->sha256)) fail |= GATE_BAD_HASH;
    }
    if (min_per_cell >= 1)
        for (int c = 0; c < 4; c++)
            if (cells[c] < min_per_cell) fail |= GATE_CELL_LOW;
    if (cells_out) memcpy(cells_out, cells, sizeof cells);
    return fail;
}

#define H1 "0123456789abcdef0123456789abcdef" \
           "0123456789abcdef0123456789abcdef"
#define H2 "fedcba9876543210fedcba9876543210" \
           "fedcba9876543210fedcba9876543210"

static int checks;
#define CHECK(what, cond) do { \
    checks++; \
    if (!(cond)) { \
        fprintf(stderr, "nonvacuity-gate FAIL: %s\n", what); \
        exit(1); \
    } \
} while (0)

int main(void) {
    /* Valid fixture: 2 records in every cell, min 2. */
    const Record good[] = {
        {"bn-t1", "bn", "train",   "own:data11", H1},
        {"bn-t2", "bn", "train",   "own:data11", H2},
        {"bn-h1", "bn", "heldout", "own:data11", H1},
        {"bn-h2", "bn", "heldout", "own:data11", H2},
        {"en-t1", "en", "train",   "own:data11", H2},
        {"en-t2", "en", "train",   "own:data11", H1},
        {"en-h1", "en", "heldout", "own:data11", H2},
        {"en-h2", "en", "heldout", "own:data11", H1},
    };
    int cells[4];
    CHECK("valid set passes", gate(good, 8, 2, cells) == GATE_OK);
    CHECK("cell counts exact",
          cells[0] == 2 && cells[1] == 2 && cells[2] == 2 &&
          cells[3] == 2);
    CHECK("min 1 also passes", gate(good, 8, 1, NULL) == GATE_OK);
    CHECK("min 3 fails cell-low only",
          gate(good, 8, 3, NULL) == GATE_CELL_LOW);

    /* The vacuity traps: empty and minimum-zero must never pass. */
    CHECK("empty set fails",
          (gate(NULL, 0, 1, NULL) & GATE_EMPTY) != 0);
    CHECK("empty set also cell-low",
          (gate(good, 0, 1, NULL) & GATE_CELL_LOW) != 0);
    CHECK("min 0 rejected",
          (gate(good, 8, 0, NULL) & GATE_BAD_MIN) != 0);
    CHECK("negative min rejected",
          (gate(good, 8, -1, NULL) & GATE_BAD_MIN) != 0);

    /* One missing cell (no English held-out) fails, rest intact. */
    const Record no_en_held[] = {
        {"bn-t1", "bn", "train",   "own:data11", H1},
        {"bn-h1", "bn", "heldout", "own:data11", H1},
        {"en-t1", "en", "train",   "own:data11", H1},
    };
    int f = gate(no_en_held, 3, 1, cells);
    CHECK("missing en/heldout cell fails", f == GATE_CELL_LOW);
    CHECK("missing cell counted zero", cells[3] == 0 && cells[0] == 1);

    /* Provenance failures, one at a time on an otherwise full set. */
    Record bad[8];
    memcpy(bad, good, sizeof good);
    bad[7].id = "bn-t1";
    CHECK("duplicate id", gate(bad, 8, 2, NULL) == GATE_DUP_ID);
    memcpy(bad, good, sizeof good);
    bad[0].source = "borrowed:corpus";
    CHECK("borrowed source", gate(bad, 8, 2, NULL) == GATE_BAD_SOURCE);
    memcpy(bad, good, sizeof good);
    bad[0].source = "own:";
    CHECK("empty own source", gate(bad, 8, 2, NULL) == GATE_BAD_SOURCE);
    memcpy(bad, good, sizeof good);
    bad[0].source = NULL;
    CHECK("null source", gate(bad, 8, 2, NULL) == GATE_BAD_SOURCE);
    memcpy(bad, good, sizeof good);
    bad[0].sha256 = "abc123";
    CHECK("short hash", gate(bad, 8, 2, NULL) == GATE_BAD_HASH);
    memcpy(bad, good, sizeof good);
    bad[0].sha256 = "0123456789ABCDEF0123456789ABCDEF"
                    "0123456789ABCDEF0123456789ABCDEF";
    CHECK("uppercase hash", gate(bad, 8, 2, NULL) == GATE_BAD_HASH);
    memcpy(bad, good, sizeof good);
    bad[0].lang = "fr";
    f = gate(bad, 8, 1, NULL);
    CHECK("bad lang flagged", (f & GATE_BAD_LANG) != 0);
    memcpy(bad, good, sizeof good);
    bad[0].split = "test";
    f = gate(bad, 8, 1, NULL);
    CHECK("bad split flagged", (f & GATE_BAD_SPLIT) != 0);

    printf("data-11 nonvacuity gate: %d checks passed "
           "(cells bn/train=%d bn/heldout=%d en/train=%d "
           "en/heldout=%d on valid fixture)\n",
           checks, 2, 2, 2, 2);
    printf("nonvacuity-gate-data11-ok\n");
    return 0;
}
