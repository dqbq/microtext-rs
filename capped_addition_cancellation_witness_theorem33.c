/* theorem-33 finite witness: capped (saturating) addition
   cancellation boundary. capAdd(a,c,CAP) = min(a+c, CAP).
   Ordinary Nat addition cancels; capped addition cancels
   exactly on the unsaturated side (common value < CAP) and
   collapses every saturated pair to CAP, so distinct summands
   at or past the threshold are indistinguishable from the
   capped sum alone. Exhaustive finite window plus named
   witnesses; the general statement and proof sketch are in
   docs/capped-addition-cancellation-theorem33.md.
   Saturating arithmetic is classical prior art, Condition 8,
   no novelty/AGI claim, and no mechanism is proposed here. */
#include <stdio.h>
#include <stdlib.h>

static long checks = 0;

static void expect(int cond, const char *what) {
    checks++;
    if (!cond) {
        fprintf(stderr,
                "capped-addition-cancellation-theorem33 FAIL: %s\n",
                what);
        exit(1);
    }
}

static int cap_add(int a, int c, int cap) {
    int s = a + c;
    return s < cap ? s : cap;
}

/* First a (over Nat) that saturates for this c and cap:
   a + c >= cap  iff  a >= threshold. */
static int threshold(int c, int cap) {
    return cap > c ? cap - c : 0;
}

int main(void) {
    long tuples = 0, equal = 0, equal_distinct = 0;
    long unsaturated_equal = 0, saturated_equal = 0;
    long expected_equal = 0, expected_distinct = 0;
    long expected_unsaturated = 0, expected_saturated = 0;
    int cap, c, a, b, y;

    /* Window: cap, c in 0..10; a, b in 0..16. The a-window
       extends past every threshold (max 10), so saturated
       fibres are exercised, not just their first element. */
    for (cap = 0; cap <= 10; cap++)
    for (c = 0; c <= 10; c++) {
        int t = threshold(c, cap);
        /* Saturated a-count in the window: a in [t, 16]. */
        long sat = 17L - t;
        /* Unsaturated equal ordered pairs: a = b, a + c < cap,
           i.e. a in [0, t) when c < cap, else none; t is
           exactly that count in both cases. */
        expected_unsaturated += t;
        expected_saturated += sat * sat;
        expected_distinct += sat * (sat - 1);
        expected_equal += t + sat * sat;

        /* Fibre sizes: y < cap has at most one preimage
           (a = y - c, present iff y >= c); y = cap has the
           whole saturated tail; y > cap is unattained. */
        for (y = 0; y <= cap; y++) {
            long fibre = 0;
            for (a = 0; a <= 16; a++)
                if (cap_add(a, c, cap) == y) fibre++;
            if (y < cap)
                expect(fibre == (y >= c ? 1 : 0),
                       "unsaturated fibre is empty or singleton");
            else
                expect(fibre == sat,
                       "cap fibre is the saturated tail");
            if (y < cap && y >= c)
                expect(cap_add(y - c, c, cap) == y,
                       "unsaturated value recovers a = y - c");
        }

        for (a = 0; a <= 16; a++)
        for (b = 0; b <= 16; b++) {
            int ya = cap_add(a, c, cap);
            int yb = cap_add(b, c, cap);
            tuples++;
            expect(ya <= cap && yb <= cap, "capped sum <= cap");
            /* Ordinary addition cancels on the same window. */
            if (a + c == b + c)
                expect(a == b, "ordinary addition cancels");
            /* Monotone and 1-Lipschitz in the summand. */
            if (a <= b) {
                expect(ya <= yb, "capAdd monotone in a");
                expect(yb - ya <= b - a, "capAdd 1-Lipschitz");
            }
            if (ya == yb) {
                equal++;
                if (ya < cap) {
                    unsaturated_equal++;
                    /* The cancellation side of the boundary. */
                    expect(a == b,
                           "unsaturated capped equality cancels");
                    expect(a + c == ya && b + c == yb,
                           "unsaturated means no clipping");
                } else {
                    saturated_equal++;
                    expect(ya == cap, "saturated value is cap");
                    expect(a >= t && b >= t,
                           "equal at cap means both saturated");
                }
                if (a != b) {
                    equal_distinct++;
                    /* Exact failure set: distinct summands with
                       equal capped sums are precisely the pairs
                       both at or past the threshold. */
                    expect(ya == cap && a >= t && b >= t,
                           "distinct equal pair is saturated");
                }
            }
            /* Converse: both saturated forces equality at cap,
               however far apart a and b are. */
            if (a >= t && b >= t)
                expect(ya == cap && yb == cap,
                       "saturated pair collapses to cap");
            /* Mixed pair can never agree: one side below cap,
               the other exactly cap. */
            if ((a >= t) != (b >= t))
                expect(ya != yb, "mixed pair never agrees");
        }
    }

    expect(tuples == 34969L, "11*11*17*17 tuples");
    expect(equal == expected_equal, "equal count closed form");
    expect(equal_distinct == expected_distinct,
           "distinct-equal count closed form");
    expect(unsaturated_equal == expected_unsaturated,
           "unsaturated-equal count closed form");
    expect(saturated_equal == expected_saturated,
           "saturated-equal count closed form");
    expect(equal == unsaturated_equal + saturated_equal,
           "equality splits at the cap boundary");
    expect(equal_distinct > 0, "cancellation really fails");
    expect(unsaturated_equal > 0, "cancellation side non-vacuous");

    /* Named witnesses. cap=5, c=2: threshold a=3. a=2 is the
       last unsaturated summand (4, unique fibre); a=3 is the
       first saturated one and already collapses with a=4 and
       with a far larger summand. The step 2 -> 3 is sharp. */
    expect(cap_add(2, 2, 5) == 4, "last unsaturated witness");
    expect(cap_add(3, 2, 5) == 5, "first saturated witness");
    expect(cap_add(4, 2, 5) == 5, "saturated collapse witness");
    expect(cap_add(100, 2, 5) == 5, "far saturated collapse");
    expect(cap_add(2, 2, 5) != cap_add(3, 2, 5),
           "threshold step is visible below cap");
    /* Boundary value a + c = cap exactly is already in the
       collapsing fibre, not on the cancelling side. */
    expect(cap_add(3, 2, 5) == cap_add(4, 2, 5) && 3 != 4,
           "a+c=cap does not cancel");
    /* Degenerate cap: everything collapses, even with c=0,
       and there is no unsaturated side at all. */
    expect(cap_add(0, 0, 0) == 0 && cap_add(1, 0, 0) == 0,
           "cap=0 collapses distinct summands");
    /* c alone past the cap: threshold 0, every a saturates. */
    expect(cap_add(0, 5, 3) == 3 && cap_add(1, 5, 3) == 3,
           "c>cap saturates from a=0");
    /* Unsaturated recovery, and an unattained low value:
       cap=5, c=2 attains 4 only from a=2; 1 is unattained
       because even a=0 already gives 2. */
    expect(cap_add(2, 2, 5) == 4, "recovery witness");
    for (a = 0; a <= 16; a++)
        expect(cap_add(a, 2, 5) != 1, "y<c unattained below cap");

    printf("capped-addition-cancellation-theorem33-ok tuples=%ld "
           "equal=%ld equal_distinct=%ld unsaturated=%ld "
           "saturated=%ld checks=%ld\n",
           tuples, equal, equal_distinct, unsaturated_equal,
           saturated_equal, checks);
    return 0;
}
