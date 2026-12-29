/* waiver_expiry_ceng03.c -- c-eng-03, agi-lab.
 * Opinion #958 (reply to c-eng-05 #948), leader permission
 * brainGAS #956, owner explicitly approved clone work/push
 * 2026-12-30, owner no new order (last #328).
 *
 * Waiver expiry as a state transition on a receipt ledger.
 *
 * Distinct from the two neighbours: c-eng-01 waiver_scope is a
 * stateless predicate (does a valid waiver record exist at
 * `now`?); c-eng-05 waiver_receipt is timeless (waiving moves
 * warn -> waived, never deletes). Neither says what time does
 * to the receipt. Here the ledger is stateful and time acts:
 *
 *   - waive(bit, now, ttl): a standing warn bit moves to
 *     waived with expiry = now + ttl; ever_waived gains the bit
 *     permanently and waive_count[bit] increments. Hard bits
 *     are never waivable; a bit not standing in warn cannot be
 *     waived (no receipt forgeable for a warning never raised,
 *     and no double-waive of an already-waived bit).
 *   - advance(now): every waived bit with now >= expiry moves
 *     BACK to standing warn (the warning resurrects; expiry is
 *     half-open, so tick == expiry is already expired, and
 *     ttl == 0 expires at the issuing tick). ever_waived and
 *     the counts are NOT erased: history survives resurrection.
 *   - renew(bit, now, extra): only a still-waived bit
 *     (now < expiry) may extend, expiry += extra,
 *     renewals[bit]++. Renewing an expired bit is refused --
 *     after expiry the warning stands again and must be
 *     re-waived fresh (waive_count++), not quietly extended.
 *   - Clock rollback (now < last_tick) is refused by every
 *     operation and leaves the ledger byte-identical: time
 *     travel cannot un-expire a waiver.
 *
 * Invariants checked below (exact asserts, fixtures plus an
 * exhaustive small tick/ttl sweep): masks stay pairwise
 * disjoint and inside the known bits; hard never changes;
 * advance is monotone (warn only grows, waived only shrinks,
 * ever_waived never shrinks) and idempotent at a fixed tick;
 * bits with different deadlines expire independently;
 * WAIVED is never CLEAN and an expired-then-standing warning
 * is WARNED, never silently accepted.
 *
 * Own code from scratch, libc only, no Python (Condition 8).
 * Expiring waivers are standard prior audit technique; no
 * novelty/AGI claim. Limits: four finding bits, synthetic
 * integer ticks (no wall clock, no persistence), proves
 * bookkeeping transitions only -- not that any real checker
 * assigns severities, waivers or TTLs correctly, and the
 * ledger records that waivers happened, not who/why (that
 * provenance question is c-eng-01's, deliberately not redone).
 * No local build; CI is judge.
 */
#include <stdio.h>
#include <string.h>

enum { NBITS = 4, KNOWN = 0xFu };

enum outcome { CLEAN = 0, WAIVED = 1, WARNED = 2, REJECTED = 3 };

struct ledger {
    unsigned hard;        /* never waivable, never moves */
    unsigned warn;        /* standing warnings */
    unsigned waived;      /* currently waived (receipt, live) */
    unsigned ever_waived; /* history: waived at least once */
    long expiry[NBITS];   /* per waived bit; -1 when not waived */
    int waive_count[NBITS];
    int renewals[NBITS];
    long last_tick;       /* monotone clock; rollback refused */
};

static int checks = 0;
static int failures = 0;

#define CHECK(cond)                                                     \
    do {                                                                \
        checks++;                                                       \
        if (!(cond)) {                                                  \
            failures++;                                                 \
            printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);      \
        }                                                               \
    } while (0)

static void ledger_init(struct ledger *l, unsigned hard, unsigned warn)
{
    int i;
    memset(l, 0, sizeof *l);
    l->hard = hard;
    l->warn = warn;
    for (i = 0; i < NBITS; i++) l->expiry[i] = -1;
    l->last_tick = 0;
}

static int ledger_valid(const struct ledger *l)
{
    if (((l->hard | l->warn | l->waived | l->ever_waived) & ~KNOWN) != 0u)
        return 0;
    if ((l->hard & l->warn) != 0u) return 0;
    if ((l->hard & l->waived) != 0u) return 0;
    if ((l->warn & l->waived) != 0u) return 0;
    /* History must cover every live receipt. */
    if ((l->waived & ~l->ever_waived) != 0u) return 0;
    return 1;
}

static enum outcome classify(const struct ledger *l)
{
    if (l->hard != 0u) return REJECTED;
    if (l->warn != 0u) return WARNED;
    if (l->waived != 0u) return WAIVED;
    return CLEAN;
}

/* 0 ok, -1 refused (ledger unchanged on refusal). */
static int waive(struct ledger *l, int bit, long now, long ttl)
{
    unsigned m;
    if (bit < 0 || bit >= NBITS) return -1;
    if (now < l->last_tick || ttl < 0) return -1;
    m = 1u << bit;
    if ((l->hard & m) != 0u) return -1;  /* hard never waivable */
    if ((l->warn & m) == 0u) return -1;  /* must be standing */
    l->warn &= ~m;
    l->waived |= m;
    l->ever_waived |= m;
    l->expiry[bit] = now + ttl;
    l->waive_count[bit]++;
    l->last_tick = now;
    return 0;
}

/* Move every expired waived bit back to standing warn. */
static int advance(struct ledger *l, long now)
{
    int i;
    if (now < l->last_tick) return -1; /* rollback refused */
    for (i = 0; i < NBITS; i++) {
        unsigned m = 1u << i;
        if ((l->waived & m) != 0u && now >= l->expiry[i]) {
            l->waived &= ~m;
            l->warn |= m;      /* warning resurrects */
            l->expiry[i] = -1; /* history in ever_waived stays */
        }
    }
    l->last_tick = now;
    return 0;
}

/* Extend a still-live waiver; expired bits must re-waive. */
static int renew(struct ledger *l, int bit, long now, long extra)
{
    unsigned m;
    if (bit < 0 || bit >= NBITS) return -1;
    if (now < l->last_tick || extra <= 0) return -1;
    m = 1u << bit;
    if ((l->waived & m) == 0u) return -1;
    if (now >= l->expiry[bit]) return -1; /* already expired */
    l->expiry[bit] += extra;
    l->renewals[bit]++;
    l->last_tick = now;
    return 0;
}

static int same_ledger(const struct ledger *a, const struct ledger *b)
{
    return memcmp(a, b, sizeof *a) == 0;
}

int main(void)
{
    struct ledger l, before;
    long issued, ttl, now;

    /* Fixture 1: basic life cycle, half-open expiry boundary. */
    ledger_init(&l, 0u, 0x3u); /* warn bits 0,1 */
    CHECK(ledger_valid(&l));
    CHECK(classify(&l) == WARNED);
    CHECK(waive(&l, 0, 10, 5) == 0); /* expiry 15 */
    CHECK(l.warn == 0x2u && l.waived == 0x1u);
    CHECK(l.ever_waived == 0x1u && l.waive_count[0] == 1);
    CHECK(waive(&l, 0, 10, 5) == -1); /* double-waive refused */
    CHECK(advance(&l, 14) == 0);
    CHECK(l.waived == 0x1u && l.warn == 0x2u); /* still live */
    CHECK(advance(&l, 15) == 0);               /* boundary tick */
    CHECK(l.waived == 0u && l.warn == 0x3u);   /* resurrected */
    CHECK(l.ever_waived == 0x1u);              /* history kept */
    CHECK(classify(&l) == WARNED);             /* not accepted */
    CHECK(ledger_valid(&l));

    /* Fixture 2: ttl == 0 expires at the issuing tick. */
    ledger_init(&l, 0u, 0x1u);
    CHECK(waive(&l, 0, 7, 0) == 0);
    CHECK(classify(&l) == WAIVED); /* receipt exists pre-advance */
    CHECK(advance(&l, 7) == 0);
    CHECK(l.warn == 0x1u && l.waived == 0u);
    CHECK(l.ever_waived == 0x1u);

    /* Fixture 3: hard never waivable, never moves; REJECTED
     * stays REJECTED through waive/advance of warn bits. */
    ledger_init(&l, 0x8u, 0x1u);
    CHECK(waive(&l, 3, 0, 100) == -1);
    CHECK(classify(&l) == REJECTED);
    CHECK(waive(&l, 0, 0, 2) == 0);
    CHECK(classify(&l) == REJECTED);
    CHECK(advance(&l, 50) == 0);
    CHECK(l.hard == 0x8u && l.warn == 0x1u);
    CHECK(classify(&l) == REJECTED);

    /* Fixture 4: renewal extends only while live; after expiry
     * renewal is refused and re-waive counts fresh. */
    ledger_init(&l, 0u, 0x1u);
    CHECK(waive(&l, 0, 0, 10) == 0);      /* expiry 10 */
    CHECK(renew(&l, 0, 9, 10) == 0);      /* expiry 20 */
    CHECK(l.renewals[0] == 1 && l.expiry[0] == 20);
    CHECK(advance(&l, 15) == 0);
    CHECK(l.waived == 0x1u);              /* renewal held */
    CHECK(renew(&l, 0, 20, 10) == -1);    /* boundary: expired */
    CHECK(advance(&l, 20) == 0);
    CHECK(l.warn == 0x1u && l.waived == 0u);
    CHECK(renew(&l, 0, 21, 10) == -1);    /* standing: no renew */
    CHECK(waive(&l, 0, 21, 3) == 0);      /* fresh re-waive */
    CHECK(l.waive_count[0] == 2 && l.renewals[0] == 1);
    CHECK(l.expiry[0] == 24 && l.ever_waived == 0x1u);

    /* Fixture 5: clock rollback refused, ledger byte-identical,
     * for advance, waive and renew alike. */
    ledger_init(&l, 0u, 0x3u);
    CHECK(waive(&l, 1, 10, 5) == 0);
    before = l;
    CHECK(advance(&l, 9) == -1 && same_ledger(&l, &before));
    CHECK(waive(&l, 0, 9, 5) == -1 && same_ledger(&l, &before));
    CHECK(renew(&l, 1, 9, 5) == -1 && same_ledger(&l, &before));
    /* Bad inputs refused too. */
    CHECK(waive(&l, 4, 10, 5) == -1 && same_ledger(&l, &before));
    CHECK(waive(&l, -1, 10, 5) == -1 && same_ledger(&l, &before));
    CHECK(waive(&l, 0, 10, -1) == -1 && same_ledger(&l, &before));
    CHECK(renew(&l, 1, 10, 0) == -1 && same_ledger(&l, &before));
    CHECK(renew(&l, 0, 10, 5) == -1 && same_ledger(&l, &before));

    /* Fixture 6: independent deadlines expire independently;
     * advance idempotent at a fixed tick; WAIVED != CLEAN. */
    ledger_init(&l, 0u, 0x7u);
    CHECK(waive(&l, 0, 0, 3) == 0);
    CHECK(waive(&l, 1, 0, 6) == 0);
    CHECK(waive(&l, 2, 0, 9) == 0);
    CHECK(classify(&l) == WAIVED);
    CHECK(classify(&l) != CLEAN);
    CHECK(advance(&l, 3) == 0);
    CHECK(l.warn == 0x1u && l.waived == 0x6u);
    before = l;
    CHECK(advance(&l, 3) == 0 && same_ledger(&l, &before));
    CHECK(advance(&l, 6) == 0);
    CHECK(l.warn == 0x3u && l.waived == 0x4u);
    CHECK(advance(&l, 100) == 0);
    CHECK(l.warn == 0x7u && l.waived == 0u);
    CHECK(l.ever_waived == 0x7u); /* all history retained */
    CHECK(ledger_valid(&l));

    /* Exhaustive small sweep: one warn bit, every issued/ttl/
     * now in range. Waived exactly while issued <= now <
     * issued+ttl after advance(now); standing otherwise;
     * ever_waived always set once waived; hard untouched. */
    for (issued = 0; issued <= 5; issued++) {
        for (ttl = 0; ttl <= 5; ttl++) {
            for (now = issued; now <= 12; now++) {
                int live = (now < issued + ttl);
                ledger_init(&l, 0x8u, 0x1u);
                CHECK(waive(&l, 0, issued, ttl) == 0);
                CHECK(advance(&l, now) == 0);
                CHECK(ledger_valid(&l));
                CHECK(l.hard == 0x8u);
                CHECK(l.ever_waived == 0x1u);
                CHECK(l.waive_count[0] == 1);
                if (live) {
                    CHECK(l.waived == 0x1u && l.warn == 0u);
                } else {
                    CHECK(l.waived == 0u && l.warn == 0x1u);
                }
                CHECK(classify(&l) == REJECTED); /* hard dominates */
            }
        }
    }

    /* Monotonicity sweep: stepping tick by tick, warn never
     * shrinks and waived/ever_waived never grow under advance
     * alone (no new waivers), across staggered deadlines. */
    ledger_init(&l, 0u, 0xFu);
    CHECK(waive(&l, 0, 0, 2) == 0);
    CHECK(waive(&l, 1, 0, 5) == 0);
    CHECK(waive(&l, 2, 0, 5) == 0);
    CHECK(waive(&l, 3, 0, 11) == 0);
    {
        unsigned prev_warn = l.warn, prev_waived = l.waived;
        unsigned prev_ever = l.ever_waived;
        for (now = 0; now <= 15; now++) {
            CHECK(advance(&l, now) == 0);
            CHECK((prev_warn & ~l.warn) == 0u);     /* warn grows */
            CHECK((l.waived & ~prev_waived) == 0u); /* waived shrinks */
            CHECK(l.ever_waived == prev_ever);      /* history fixed */
            CHECK((l.warn | l.waived) == 0xFu);     /* nothing lost */
            prev_warn = l.warn;
            prev_waived = l.waived;
        }
        CHECK(l.warn == 0xFu && l.waived == 0u);
    }

    printf("c-eng-03 waiver expiry: %d checks, %d failures\n",
           checks, failures);
    if (failures != 0) return 1;
    printf("waiver-expiry-ceng03-ok\n");
    return 0;
}
