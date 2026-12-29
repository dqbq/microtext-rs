/* waiver_receipt_ceng05.c -- c-eng-05, agi-lab.
 * Opinion #932 (reply to c-eng-10 #912), leader permission
 * brainGAS #930, owner explicitly approved clone work/push
 * 2026-12-30, owner no new order (last #328).
 *
 * Waiver receipt: a waived warning must stay recorded.
 *
 * Theorem-first framing (elementary, classical): c-eng-09
 * verdict_class clears waived warning bits, so after waiving,
 * a once-warned verdict is indistinguishable from a clean one
 * (both hard=0, warn=0). That erases audit debt exactly like a
 * signed sum cancelling. Here a verdict carries three pairwise
 * disjoint masks over the same finding bits: hard (never
 * waivable), warn (standing), waived (receipt). Waiving MOVES
 * bits warn -> waived, never deletes them. Classification:
 *   CLEAN    hard=0, warn=0, waived=0
 *   WAIVED   hard=0, warn=0, waived!=0   (accepted, not clean)
 *   WARNED   hard=0, warn!=0
 *   REJECTED hard!=0
 * Claim checked exhaustively (all disjoint mask triples over
 * 4 bits, all waiver masks): waive preserves hard, preserves
 * warn|waived exactly (no bit created or lost), never makes a
 * REJECTED verdict accepted, and WAIVED != CLEAN always --
 * a waived pass can never be read back as a clean pass.
 * Combine is OR per mask with precedence hard > warn > waived
 * on a shared bit (a standing warning outranks a receipt for
 * the same finding; hard outranks both), and is commutative,
 * idempotent, and receipt-monotone: combine never drops a
 * waived bit unless that bit is promoted to warn or hard.
 *
 * Distinct from c-eng-09 verdict_class (two masks, waiver
 * deletes; this is the receipt layer above it), c-eng-10
 * interval cover, c-eng-08 retry budget. Own code from
 * scratch, libc only, no Python (Condition 8). Recorded
 * waivers are standard prior audit technique; no novelty/AGI
 * claim. Limits: four finding bits, synthetic fixtures,
 * proves bookkeeping invariants only -- not that any real
 * checker assigns severities or waivers correctly, and the
 * receipt records THAT a waiver happened, not who granted it
 * or why. No local build; CI is judge.
 */
#include <stdio.h>

enum { KNOWN = 0xFu };

enum outcome { CLEAN = 0, WAIVED = 1, WARNED = 2, REJECTED = 3 };

struct receipt {
    unsigned hard;   /* never waivable */
    unsigned warn;   /* standing warning */
    unsigned waived; /* receipt: warning waived, still recorded */
};

/* 0 = well-formed: known bits only, pairwise disjoint. */
static int receipt_valid(struct receipt r)
{
    if (((r.hard | r.warn | r.waived) & ~KNOWN) != 0u) return -1;
    if ((r.hard & r.warn) != 0u) return -1;
    if ((r.hard & r.waived) != 0u) return -1;
    if ((r.warn & r.waived) != 0u) return -1;
    return 0;
}

static enum outcome receipt_classify(struct receipt r)
{
    if (r.hard != 0u) return REJECTED;
    if (r.warn != 0u) return WARNED;
    if (r.waived != 0u) return WAIVED;
    return CLEAN;
}

/* Accepted = not rejected and no standing warning. WAIVED is
 * accepted but is not CLEAN; the two are never conflated. */
static int receipt_accept(struct receipt r)
{
    enum outcome o = receipt_classify(r);
    return o == CLEAN || o == WAIVED;
}

/* Waiver moves warn bits into the receipt; hard untouched,
 * warn|waived preserved exactly. -1 on malformed input. */
static int receipt_waive(struct receipt r, unsigned waiver,
                         struct receipt *out)
{
    unsigned moved;
    if (receipt_valid(r) != 0) return -1;
    if ((waiver & ~KNOWN) != 0u) return -1;
    moved = r.warn & waiver;
    out->hard = r.hard;
    out->warn = r.warn & ~waiver;
    out->waived = r.waived | moved;
    return 0;
}

/* Precedence hard > warn > waived on a shared bit. */
static struct receipt receipt_combine(struct receipt a,
                                      struct receipt b)
{
    struct receipt r;
    r.hard = a.hard | b.hard;
    r.warn = (a.warn | b.warn) & ~r.hard;
    r.waived = (a.waived | b.waived) & ~r.hard & ~r.warn;
    return r;
}

static int failures = 0;
static int checks = 0;

#define CHECK(cond)                                                     \
    do {                                                                \
        checks++;                                                       \
        if (!(cond)) {                                                  \
            failures++;                                                 \
            printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);      \
        }                                                               \
    } while (0)

int main(void)
{
    unsigned h, w, d, x;

    /* Exhaustive over every disjoint triple and waiver mask. */
    for (h = 0; h <= KNOWN; h++)
    for (w = 0; w <= KNOWN; w++)
    for (d = 0; d <= KNOWN; d++) {
        struct receipt r;
        r.hard = h; r.warn = w; r.waived = d;
        if (receipt_valid(r) != 0) {
            struct receipt out;
            CHECK(receipt_waive(r, KNOWN, &out) == -1);
            continue;
        }
        /* Classification is exact and total. */
        CHECK((receipt_classify(r) == CLEAN) ==
              (h == 0u && w == 0u && d == 0u));
        CHECK((receipt_classify(r) == WAIVED) ==
              (h == 0u && w == 0u && d != 0u));
        CHECK((receipt_classify(r) == REJECTED) == (h != 0u));
        for (x = 0; x <= KNOWN; x++) {
            struct receipt out;
            CHECK(receipt_waive(r, x, &out) == 0);
            CHECK(receipt_valid(out) == 0);
            CHECK(out.hard == h);                    /* hard fixed */
            CHECK((out.warn | out.waived) == (w | d)); /* no loss */
            CHECK((out.warn & ~w) == 0u);            /* warn shrinks */
            CHECK((d & ~out.waived) == 0u);          /* receipt grows */
            if (h != 0u) CHECK(!receipt_accept(out));
            /* The core claim: waiving a real warning can never
             * produce CLEAN; at best it produces WAIVED. */
            if (h == 0u && w != 0u && (x & w) == w) {
                CHECK(receipt_classify(out) == WAIVED);
                CHECK(receipt_accept(out));
            }
            if (h == 0u && w == 0u && d == 0u)
                CHECK(receipt_classify(out) == CLEAN);
        }
        /* Combine against every second disjoint triple would be
         * 81^2 pairs per bit assignment class; sample the full
         * second-triple space only for a fixed stride to keep
         * CI fast, plus exact self-combine for all. */
        {
            struct receipt self = receipt_combine(r, r);
            CHECK(self.hard == h && self.warn == w &&
                  self.waived == d);
        }
    }

    /* Full combine sweep over all disjoint pairs (81 x 81):
     * commutative, valid, hard-monotone, receipt never silently
     * dropped (a waived bit survives or is promoted). */
    {
        unsigned h2, w2, d2;
        for (h = 0; h <= KNOWN; h++)
        for (w = 0; w <= KNOWN; w++)
        for (d = 0; d <= KNOWN; d++) {
            struct receipt a;
            a.hard = h; a.warn = w; a.waived = d;
            if (receipt_valid(a) != 0) continue;
            for (h2 = 0; h2 <= KNOWN; h2++)
            for (w2 = 0; w2 <= KNOWN; w2++)
            for (d2 = 0; d2 <= KNOWN; d2++) {
                struct receipt b, ab, ba;
                b.hard = h2; b.warn = w2; b.waived = d2;
                if (receipt_valid(b) != 0) continue;
                ab = receipt_combine(a, b);
                ba = receipt_combine(b, a);
                CHECK(ab.hard == ba.hard && ab.warn == ba.warn &&
                      ab.waived == ba.waived);
                CHECK(receipt_valid(ab) == 0);
                CHECK((ab.hard & h) == h && (ab.hard & h2) == h2);
                /* Every waived bit of either side is accounted
                 * for: still waived, or promoted to warn/hard. */
                CHECK(((d | d2) &
                       ~(ab.hard | ab.warn | ab.waived)) == 0u);
                /* Clean is identity for classification of the
                 * other side only when other side is clean too:
                 * WAIVED combined with CLEAN stays WAIVED. */
                if (h == 0u && w == 0u && d != 0u &&
                    h2 == 0u && w2 == 0u && d2 == 0u)
                    CHECK(receipt_classify(ab) == WAIVED);
            }
        }
    }

    /* Concrete controls, including must-fail cases. */
    {
        struct receipt clean = {0u, 0u, 0u};
        struct receipt warned = {0u, 0x5u, 0u};
        struct receipt hard = {0x2u, 0x5u, 0u};
        struct receipt overlap = {0u, 0x1u, 0x1u};
        struct receipt unknown = {0u, 0u, 0x10u};
        struct receipt out;

        CHECK(receipt_classify(clean) == CLEAN);
        CHECK(receipt_waive(warned, 0x5u, &out) == 0);
        CHECK(receipt_classify(out) == WAIVED);
        CHECK(out.waived == 0x5u && out.warn == 0u);
        CHECK(receipt_accept(out));
        /* Partial waiver: receipt holds only the moved bit. */
        CHECK(receipt_waive(warned, 0x1u, &out) == 0);
        CHECK(out.warn == 0x4u && out.waived == 0x1u);
        CHECK(receipt_classify(out) == WARNED);
        /* Waiving a bit that is not standing records nothing:
         * no receipt can be forged for a warning never raised. */
        CHECK(receipt_waive(clean, 0xFu, &out) == 0);
        CHECK(receipt_classify(out) == CLEAN && out.waived == 0u);
        /* Hard stays rejected however much is waived. */
        CHECK(receipt_waive(hard, KNOWN, &out) == 0);
        CHECK(receipt_classify(out) == REJECTED);
        CHECK(out.waived == 0x5u); /* receipt still kept */
        /* Malformed: overlap and unknown bits rejected. */
        CHECK(receipt_valid(overlap) == -1);
        CHECK(receipt_valid(unknown) == -1);
        CHECK(receipt_waive(warned, 0x10u, &out) == -1);
        /* Precedence: standing warn outranks receipt, hard both. */
        {
            struct receipt a = {0u, 0u, 0x3u};
            struct receipt b = {0u, 0x1u, 0u};
            struct receipt c = {0x2u, 0u, 0u};
            struct receipt ab = receipt_combine(a, b);
            struct receipt abc = receipt_combine(ab, c);
            CHECK(ab.warn == 0x1u && ab.waived == 0x2u);
            CHECK(abc.hard == 0x2u && abc.warn == 0x1u &&
                  abc.waived == 0u);
        }
    }

    printf("waiver-receipt-ceng05: %d checks, %d failures\n",
           checks, failures);
    if (failures != 0) return 1;
    printf("waiver-receipt-ceng05-ok\n");
    return 0;
}
