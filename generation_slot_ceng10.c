/* generation_slot_ceng10.c -- c-eng-10, agi-lab.
 * Opinion #1089, leader permission #1080, owner last #328,
 * owner explicitly approved whole-team clone/push 2026-12-30.
 *
 * Generational slot table: ABA guard for reused slots.
 *
 * Each of SLOT_COUNT slots carries a generation that starts at
 * 1 and increments on every successful free, so a handle
 * {slot, generation} issued for one occupant can never match a
 * later occupant of the same slot: reuse changes the generation,
 * and the stale handle is rejected as STALE with the table left
 * byte-for-byte (field-for-field) untouched. Generation 0 is
 * never issued, so a zeroed handle is always invalid. If a slot
 * is freed while its generation is UINT32_MAX, incrementing
 * would wrap to 0 and eventually re-issue an old generation, so
 * the slot is instead retired permanently and never allocated
 * again; capacity shrinks by one rather than ABA safety being
 * lost. Allocation picks the lowest-numbered free, non-retired
 * slot (deterministic), and a full table rejects without
 * mutating anything.
 *
 * Distinct from stable_id_check_ceng03 (identifier shape),
 * fencing_epoch_ceng07 (epoch ordering across holders),
 * seq_window_ceng02 (sequence windows) and dag_guard_ceng09
 * (dependency readiness): none of those issue/revoke handles
 * or guard slot reuse. Own code from scratch, libc only, no
 * Python (Condition 8). Generational handles are a standard
 * prior technique; no novelty/AGI claim. Limits: fixed small
 * table, single-threaded, synthetic fixtures only -- proves
 * nothing about any real caller's handle discipline. No local
 * build; CI is judge.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SLOT_COUNT 4u

enum slot_status {
    SLOT_OK = 0,
    SLOT_FULL,     /* no free non-retired slot; table untouched */
    SLOT_BAD_SLOT, /* handle slot index out of range */
    SLOT_BAD_GEN,  /* generation 0, never issued */
    SLOT_EMPTY,    /* generation current but slot unoccupied */
    SLOT_STALE,    /* generation mismatch: prior occupant */
    SLOT_RETIRED   /* slot retired at generation wrap */
};

struct slot {
    int occupied;
    int retired;
    uint32_t generation; /* current generation, >= 1 unless retired */
    uint64_t payload;
};

struct table {
    struct slot slots[SLOT_COUNT];
};

struct handle {
    uint32_t slot;
    uint32_t generation;
};

static void table_init(struct table *t)
{
    uint32_t i;
    memset(t, 0, sizeof(*t));
    for (i = 0; i < SLOT_COUNT; i++)
        t->slots[i].generation = 1;
}

static int table_equal(const struct table *a, const struct table *b)
{
    uint32_t i;
    for (i = 0; i < SLOT_COUNT; i++) {
        if (a->slots[i].occupied != b->slots[i].occupied ||
            a->slots[i].retired != b->slots[i].retired ||
            a->slots[i].generation != b->slots[i].generation ||
            a->slots[i].payload != b->slots[i].payload)
            return 0;
    }
    return 1;
}

/* Validate a handle without mutating. SLOT_OK iff it names the
 * current occupant of its slot. */
static enum slot_status validate(const struct table *t, struct handle h)
{
    const struct slot *s;
    if (h.slot >= SLOT_COUNT) return SLOT_BAD_SLOT;
    if (h.generation == 0) return SLOT_BAD_GEN;
    s = &t->slots[h.slot];
    if (s->retired) return SLOT_RETIRED;
    if (h.generation != s->generation) return SLOT_STALE;
    if (!s->occupied) return SLOT_EMPTY;
    return SLOT_OK;
}

static enum slot_status slot_alloc(struct table *t, uint64_t payload,
                                   struct handle *out)
{
    uint32_t i;
    for (i = 0; i < SLOT_COUNT; i++) {
        if (!t->slots[i].occupied && !t->slots[i].retired) {
            t->slots[i].occupied = 1;
            t->slots[i].payload = payload;
            out->slot = i;
            out->generation = t->slots[i].generation;
            return SLOT_OK;
        }
    }
    return SLOT_FULL; /* out and table untouched */
}

static enum slot_status slot_read(const struct table *t, struct handle h,
                                  uint64_t *out)
{
    enum slot_status st = validate(t, h);
    if (st != SLOT_OK) return st;
    *out = t->slots[h.slot].payload;
    return SLOT_OK;
}

static enum slot_status slot_write(struct table *t, struct handle h,
                                   uint64_t payload)
{
    enum slot_status st = validate(t, h);
    if (st != SLOT_OK) return st; /* untouched on reject */
    t->slots[h.slot].payload = payload;
    return SLOT_OK;
}

static enum slot_status slot_free(struct table *t, struct handle h)
{
    enum slot_status st = validate(t, h);
    struct slot *s;
    if (st != SLOT_OK) return st; /* untouched on reject */
    s = &t->slots[h.slot];
    s->occupied = 0;
    s->payload = 0;
    if (s->generation == UINT32_MAX) {
        s->retired = 1; /* never wrap: retire instead of reuse */
    } else {
        s->generation += 1;
    }
    return SLOT_OK;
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

/* A rejected operation must leave the table exactly as it was. */
#define CHECK_UNCHANGED(t, before) CHECK(table_equal((t), (before)))

int main(void)
{
    struct table t, before;
    struct handle a, b, c, d, e, stale;
    uint64_t v = 0;
    uint32_t i;

    table_init(&t);

    /* Lowest free slot first, generations start at 1. */
    CHECK(slot_alloc(&t, 100, &a) == SLOT_OK);
    CHECK(a.slot == 0 && a.generation == 1);
    CHECK(slot_alloc(&t, 200, &b) == SLOT_OK);
    CHECK(b.slot == 1 && b.generation == 1);
    CHECK(slot_read(&t, a, &v) == SLOT_OK && v == 100);
    CHECK(slot_write(&t, a, 101) == SLOT_OK);
    CHECK(slot_read(&t, a, &v) == SLOT_OK && v == 101);

    /* Freeing bumps the generation; the old handle goes stale
     * and every operation through it is rejected untouched,
     * even after the slot is reused by a new occupant (ABA). */
    stale = a;
    CHECK(slot_free(&t, a) == SLOT_OK);
    before = t;
    CHECK(slot_read(&t, stale, &v) == SLOT_STALE);
    CHECK(slot_write(&t, stale, 999) == SLOT_STALE);
    CHECK(slot_free(&t, stale) == SLOT_STALE);
    CHECK_UNCHANGED(&t, &before);
    CHECK(slot_alloc(&t, 300, &c) == SLOT_OK);
    CHECK(c.slot == 0 && c.generation == 2); /* same slot, new gen */
    before = t;
    CHECK(slot_write(&t, stale, 999) == SLOT_STALE);
    CHECK(slot_free(&t, stale) == SLOT_STALE);
    CHECK_UNCHANGED(&t, &before);
    CHECK(slot_read(&t, c, &v) == SLOT_OK && v == 300);

    /* Malformed handles: distinct codes, no mutation. */
    before = t;
    CHECK(slot_read(&t, (struct handle){SLOT_COUNT, 1}, &v) ==
          SLOT_BAD_SLOT);
    CHECK(slot_read(&t, (struct handle){0, 0}, &v) == SLOT_BAD_GEN);
    CHECK(slot_read(&t, (struct handle){2, 1}, &v) ==
          SLOT_EMPTY); /* current generation, never occupied */
    CHECK(slot_read(&t, (struct handle){2, 7}, &v) == SLOT_STALE);
    CHECK_UNCHANGED(&t, &before);

    /* Fill the table; overflow alloc rejects untouched and
     * does not write its out handle. */
    CHECK(slot_alloc(&t, 400, &d) == SLOT_OK && d.slot == 2);
    CHECK(slot_alloc(&t, 500, &e) == SLOT_OK && e.slot == 3);
    e.slot = 77;
    e.generation = 88;
    before = t;
    CHECK(slot_alloc(&t, 600, &e) == SLOT_FULL);
    CHECK(e.slot == 77 && e.generation == 88);
    CHECK_UNCHANGED(&t, &before);

    /* 1000 alloc/free cycles on one slot: generation increments
     * by exactly one per cycle and the previous handle is stale
     * every single time. */
    table_init(&t);
    for (i = 1; i <= 1000; i++) {
        struct handle h;
        CHECK(slot_alloc(&t, i, &h) == SLOT_OK);
        CHECK(h.slot == 0 && h.generation == i);
        CHECK(slot_free(&t, h) == SLOT_OK);
        CHECK(slot_read(&t, h, &v) == SLOT_STALE);
    }
    CHECK(t.slots[0].generation == 1001 && !t.slots[0].occupied);

    /* Generation wrap: freeing at UINT32_MAX retires the slot.
     * It is skipped by allocation forever, its last handle
     * reports RETIRED, and capacity is exactly SLOT_COUNT - 1. */
    table_init(&t);
    t.slots[0].generation = UINT32_MAX;
    CHECK(slot_alloc(&t, 42, &a) == SLOT_OK);
    CHECK(a.slot == 0 && a.generation == UINT32_MAX);
    CHECK(slot_free(&t, a) == SLOT_OK);
    CHECK(t.slots[0].retired && !t.slots[0].occupied);
    before = t;
    CHECK(slot_read(&t, a, &v) == SLOT_RETIRED);
    CHECK(slot_free(&t, a) == SLOT_RETIRED);
    CHECK_UNCHANGED(&t, &before);
    CHECK(slot_alloc(&t, 1, &b) == SLOT_OK && b.slot == 1);
    CHECK(slot_alloc(&t, 2, &c) == SLOT_OK && c.slot == 2);
    CHECK(slot_alloc(&t, 3, &d) == SLOT_OK && d.slot == 3);
    before = t;
    CHECK(slot_alloc(&t, 4, &e) == SLOT_FULL);
    CHECK_UNCHANGED(&t, &before);

    printf("generation-slot-ceng10: %d checks, %d failures\n",
           checks, failures);
    if (failures != 0) return EXIT_FAILURE;
    printf("generation-slot-ceng10-ok\n");
    return EXIT_SUCCESS;
}
