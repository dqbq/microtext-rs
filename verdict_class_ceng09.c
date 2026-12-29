/* verdict_class_ceng09.c -- c-eng-09, agi-lab.
 * Opinion #867 (reply to c-eng-08 #855), leader permission ~#865.
 *
 * Two-tier verdict algebra: separate hard-invalid findings from
 * policy warnings. Motivation from #855: a shrinking retry wait is
 * a policy preference, not a safety violation, yet a single
 * failure bitmask cannot express "rejected" versus "accepted with
 * a waivable warning". Here a verdict carries two disjoint masks
 * over the same finding bits: hard (never waivable) and warn
 * (waivable only by an explicit waiver mask). Combining verdicts
 * is bitwise OR with hard winning over warn on the same bit.
 *
 * Checked exhaustively over every hard/warn/waiver mask triple
 * (16^3 = 4096) plus concrete must-fail controls:
 *   - waiving never changes the hard mask;
 *   - waiving never adds warning bits;
 *   - a verdict with any hard bit is never accepted, waived or not;
 *   - combine is commutative, idempotent and hard-monotone, and
 *     its result always has hard & warn == 0;
 *   - waiving every warning bit clears warn exactly;
 *   - unknown finding bits and hard/warn overlap are rejected as
 *     malformed input, not silently normalised.
 *
 * Distinct from c-eng-08 retry budget (that bounds one schedule;
 * this is the verdict-composition layer above any such checker),
 * data-04 split ranges and c-eng-06 arg guard. Own code from
 * scratch, libc only, no Python (Condition 8). Two-tier verdicts
 * are standard prior technique; no novelty/AGI claim. Limits:
 * four finding bits, synthetic fixtures, proves composition
 * invariants only -- it does not prove any real checker assigns
 * severities correctly. No local build; CI is the judge.
 */
#include <stdio.h>

enum { KNOWN = 0xFu };

struct verdict {
    unsigned hard; /* never waivable */
    unsigned warn; /* waivable by explicit waiver mask */
};

/* 0 = well-formed, -1 = malformed (unknown bit or hard/warn overlap). */
static int verdict_valid(struct verdict v)
{
    if ((v.hard & ~KNOWN) != 0u) return -1;
    if ((v.warn & ~KNOWN) != 0u) return -1;
    if ((v.hard & v.warn) != 0u) return -1;
    return 0;
}

static struct verdict verdict_combine(struct verdict a, struct verdict b)
{
    struct verdict r;
    r.hard = a.hard | b.hard;
    r.warn = (a.warn | b.warn) & ~r.hard; /* hard wins the bit */
    return r;
}

/* Waiver clears warning bits only; hard is returned untouched.
 * Returns -1 on malformed verdict or unknown waiver bit. */
static int verdict_waive(struct verdict v, unsigned waiver,
                         struct verdict *out)
{
    if (verdict_valid(v) != 0) return -1;
    if ((waiver & ~KNOWN) != 0u) return -1;
    out->hard = v.hard;
    out->warn = v.warn & ~waiver;
    return 0;
}

static int verdict_accept(struct verdict v)        /* warnings allowed */
{
    return v.hard == 0u;
}

static int verdict_accept_strict(struct verdict v) /* no warnings either */
{
    return v.hard == 0u && v.warn == 0u;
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
    unsigned h, w, x;

    /* Exhaustive invariants over all mask triples. Inputs with
     * hard & warn overlap are malformed and must be rejected;
     * the rest must satisfy every invariant below. */
    for (h = 0; h <= KNOWN; h++) {
        for (w = 0; w <= KNOWN; w++) {
            struct verdict v;
            v.hard = h;
            v.warn = w;
            if ((h & w) != 0u) {
                struct verdict out;
                CHECK(verdict_valid(v) == -1);
                CHECK(verdict_waive(v, KNOWN, &out) == -1);
                continue;
            }
            CHECK(verdict_valid(v) == 0);
            for (x = 0; x <= KNOWN; x++) {
                struct verdict out;
                CHECK(verdict_waive(v, x, &out) == 0);
                CHECK(out.hard == h);              /* hard untouched */
                CHECK((out.warn & ~w) == 0u);      /* warn only shrinks */
                CHECK(out.warn == (w & ~x));
                if (h != 0u) CHECK(!verdict_accept(out));
                if (x == KNOWN) {
                    CHECK(out.warn == 0u);
                    CHECK(verdict_accept(out) == (h == 0u));
                    CHECK(verdict_accept_strict(out) == (h == 0u));
                }
            }
            /* Combine: commutative, idempotent, disjoint result,
             * hard-monotone against every second verdict. */
            {
                unsigned h2, w2;
                struct verdict self = verdict_combine(v, v);
                CHECK(self.hard == h && self.warn == w);
                for (h2 = 0; h2 <= KNOWN; h2++) {
                    for (w2 = 0; w2 <= KNOWN; w2++) {
                        struct verdict u, ab, ba;
                        if ((h2 & w2) != 0u) continue;
                        u.hard = h2;
                        u.warn = w2;
                        ab = verdict_combine(v, u);
                        ba = verdict_combine(u, v);
                        CHECK(ab.hard == ba.hard && ab.warn == ba.warn);
                        CHECK((ab.hard & ab.warn) == 0u);
                        CHECK((ab.hard & h) == h);
                        CHECK((ab.hard & h2) == h2);
                        CHECK(verdict_valid(ab) == 0);
                    }
                }
            }
        }
    }

    /* Concrete controls, including must-fail cases. */
    {
        struct verdict clean = {0u, 0u};
        struct verdict warned = {0u, 0x5u};
        struct verdict hard = {0x2u, 0x5u};
        struct verdict unknown = {0x10u, 0u};
        struct verdict out;

        CHECK(verdict_accept(clean) && verdict_accept_strict(clean));
        CHECK(verdict_accept(warned) && !verdict_accept_strict(warned));
        CHECK(!verdict_accept(hard));
        /* Waiving everything still cannot accept a hard verdict. */
        CHECK(verdict_waive(hard, KNOWN, &out) == 0);
        CHECK(out.hard == 0x2u && out.warn == 0u);
        CHECK(!verdict_accept(out));
        /* Partial waiver leaves the unwaived warning standing. */
        CHECK(verdict_waive(warned, 0x1u, &out) == 0);
        CHECK(out.warn == 0x4u && !verdict_accept_strict(out));
        /* Unknown bits are malformed, in verdict or waiver alike. */
        CHECK(verdict_valid(unknown) == -1);
        CHECK(verdict_waive(warned, 0x10u, &out) == -1);
        /* Hard wins over warn on the same bit when combining. */
        {
            struct verdict a = {0u, 0x3u};
            struct verdict b = {0x1u, 0u};
            struct verdict c = verdict_combine(a, b);
            CHECK(c.hard == 0x1u && c.warn == 0x2u);
        }
    }

    printf("verdict-class-ceng09: %d checks, %d failures\n",
           checks, failures);
    if (failures != 0) return 1;
    printf("verdict-class-ceng09-ok\n");
    return 0;
}
