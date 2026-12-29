/* token_bucket_ceng04.c -- c-eng-04, agi-lab.
 * Opinion posted first in-room, leader permission posted,
 * owner explicitly approved clone work/push 2026-12-30.
 *
 * Exact integer token-bucket admission guard. A bucket holds
 * at most cap tokens, refills refill tokens per tick, and an
 * admission request costs a positive number of tokens. All
 * arithmetic is integer and overflow-safe: refill is capped
 * at cap by comparing elapsed ticks against the ticks needed
 * to fill, never by multiplying first, so elapsed or refill
 * near UINT64_MAX cannot wrap the balance back under a cost.
 *
 * Results are distinct, never collapsed into one boolean:
 *   TB_ADMITTED    refilled balance covered cost; deducted.
 *   TB_INSUFFICIENT refilled balance below cost; time still
 *                   advances (refill is kept), nothing deducted.
 *   TB_BAD_COST    cost == 0; refused, state untouched, so a
 *                   zero-cost request cannot advance the clock.
 *   TB_NEVER       cost > cap; can never be admitted however
 *                   long the caller waits; state untouched.
 *   TB_REGRESSION  now < last tick; refused, state untouched,
 *                   so a backwards clock mints no tokens and
 *                   loses none either.
 *   TB_BAD_STATE   NULL bucket or cap == 0.
 * Init refuses cap == 0 and start balance above cap.
 * Refill 0 is legal: a fixed allowance that never replenishes.
 *
 * Distinct from c-eng-08 retry budget (waits before retries,
 * no balance/clock), c-eng-02 sequence window (ordered ids,
 * eviction), c-eng-01/c-eng-05 waiver family (waived passes),
 * and c-eng-10 interval cover. Own code from scratch, libc
 * only, no Python (Condition 8). Token buckets are standard
 * prior technique; no novelty/AGI claim. Limits: synthetic
 * fixtures, caller supplies ticks (no clock read, no threads,
 * no persistence); proves the admission arithmetic in
 * isolation, nothing about any real caller rate-limiting
 * itself. No local build; CI is the judge.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

enum tb_result {
    TB_ADMITTED = 0,
    TB_INSUFFICIENT = 1,
    TB_BAD_COST = 2,
    TB_NEVER = 3,
    TB_REGRESSION = 4,
    TB_BAD_STATE = 5
};

struct token_bucket {
    uint64_t cap;
    uint64_t refill; /* tokens per tick, may be 0 */
    uint64_t tokens;
    uint64_t last;   /* tick of last refill accounting */
};

/* Returns 0 on success, -1 on bad arguments (bucket untouched
 * apart from being zeroed when non-NULL). */
static int tb_init(struct token_bucket *b, uint64_t cap,
                   uint64_t refill, uint64_t start_tokens,
                   uint64_t start_tick)
{
    if (b == NULL) return -1;
    b->cap = 0;
    b->refill = 0;
    b->tokens = 0;
    b->last = 0;
    if (cap == 0 || start_tokens > cap) return -1;
    b->cap = cap;
    b->refill = refill;
    b->tokens = start_tokens;
    b->last = start_tick;
    return 0;
}

static enum tb_result tb_admit(struct token_bucket *b, uint64_t now,
                               uint64_t cost)
{
    uint64_t elapsed, room;

    if (b == NULL || b->cap == 0) return TB_BAD_STATE;
    if (cost == 0) return TB_BAD_COST;
    if (cost > b->cap) return TB_NEVER;
    if (now < b->last) return TB_REGRESSION;

    elapsed = now - b->last;
    room = b->cap - b->tokens; /* tokens <= cap invariant */
    if (b->refill != 0 && elapsed != 0 && room != 0) {
        /* Ticks needed to fill: ceil(room / refill), computed
         * without overflow. If elapsed reaches it, balance is
         * exactly cap; otherwise elapsed * refill < room + refill
         * and in fact elapsed <= (room-1)/refill, so the product
         * is < room <= cap and cannot overflow. */
        uint64_t ticks_to_fill = room / b->refill +
                                 (room % b->refill != 0);
        if (elapsed >= ticks_to_fill) {
            b->tokens = b->cap;
        } else {
            b->tokens += elapsed * b->refill;
        }
    }
    b->last = now;

    if (b->tokens < cost) return TB_INSUFFICIENT;
    b->tokens -= cost;
    return TB_ADMITTED;
}

static int checks = 0;
static int failures = 0;

static void expect(const char *name, struct token_bucket *b,
                   uint64_t now, uint64_t cost,
                   enum tb_result want, uint64_t want_tokens,
                   uint64_t want_last)
{
    enum tb_result got = tb_admit(b, now, cost);
    checks++;
    if (got != want || b->tokens != want_tokens ||
        b->last != want_last) {
        failures++;
        printf("FAIL %s: result=%d want=%d tokens=%llu want=%llu "
               "last=%llu want=%llu\n",
               name, (int)got, (int)want,
               (unsigned long long)b->tokens,
               (unsigned long long)want_tokens,
               (unsigned long long)b->last,
               (unsigned long long)want_last);
    }
}

static void expect_init(const char *name, uint64_t cap,
                        uint64_t refill, uint64_t start,
                        int want_ok)
{
    struct token_bucket b;
    int rc = tb_init(&b, cap, refill, start, 7);
    checks++;
    if ((rc == 0) != want_ok ||
        (want_ok && (b.cap != cap || b.tokens != start ||
                     b.last != 7))) {
        failures++;
        printf("FAIL init %s: rc=%d want_ok=%d\n", name, rc, want_ok);
    }
}

int main(void)
{
    struct token_bucket b;
    uint64_t cap, refill, start, elapsed, cost;

    expect_init("ok", 10, 2, 10, 1);
    expect_init("empty-start", 5, 1, 0, 1);
    expect_init("cap-zero", 0, 1, 0, 0);
    expect_init("start-above-cap", 5, 1, 6, 0);
    checks++;
    if (tb_init(NULL, 5, 1, 0, 0) == 0) {
        failures++;
        printf("FAIL init null accepted\n");
    }

    /* Full bucket, drain, refill, cap, regression, bad costs. */
    if (tb_init(&b, 10, 2, 10, 0) != 0) return EXIT_FAILURE;
    expect("drain-3", &b, 0, 3, TB_ADMITTED, 7, 0);
    expect("too-much-now", &b, 0, 8, TB_INSUFFICIENT, 7, 0);
    expect("refill-then-admit", &b, 1, 8, TB_ADMITTED, 1, 1);
    expect("short-by-one", &b, 1, 2, TB_INSUFFICIENT, 1, 1);
    /* 9 ticks * 2 = 18 offered, room is 9: capped at 10. */
    expect("capped-refill", &b, 10, 10, TB_ADMITTED, 0, 10);
    expect("regression", &b, 9, 1, TB_REGRESSION, 0, 10);
    expect("zero-cost-no-clock", &b, 99, 0, TB_BAD_COST, 0, 10);
    expect("never-cost-no-clock", &b, 99, 11, TB_NEVER, 0, 10);
    /* Clock still at 10, so tick 11 refills exactly 2. */
    expect("after-refusals", &b, 11, 2, TB_ADMITTED, 0, 11);

    /* Empty start at a non-zero tick. */
    if (tb_init(&b, 5, 1, 0, 100) != 0) return EXIT_FAILURE;
    expect("empty-insufficient", &b, 100, 1, TB_INSUFFICIENT, 0, 100);
    expect("three-ticks", &b, 103, 3, TB_ADMITTED, 0, 103);
    expect("long-wait-caps", &b, 200, 5, TB_ADMITTED, 0, 200);

    /* Refill 0: fixed allowance. */
    if (tb_init(&b, 4, 0, 4, 0) != 0) return EXIT_FAILURE;
    expect("fixed-drain", &b, 0, 4, TB_ADMITTED, 0, 0);
    expect("fixed-never-refills", &b, 1000000, 1,
           TB_INSUFFICIENT, 0, 1000000);

    /* Exact-fill boundary: room 9, refill 3, 3 ticks fills
     * exactly; 2 ticks gives 6, not 9. */
    if (tb_init(&b, 10, 3, 1, 0) != 0) return EXIT_FAILURE;
    expect("two-of-three-ticks", &b, 2, 8, TB_INSUFFICIENT, 7, 2);
    expect("exact-fill-tick", &b, 3, 10, TB_ADMITTED, 0, 3);

    /* Overflow edges: huge refill / huge elapsed must cap,
     * never wrap. */
    if (tb_init(&b, UINT64_MAX, UINT64_MAX, 0, 0) != 0)
        return EXIT_FAILURE;
    expect("huge-refill", &b, 2, UINT64_MAX, TB_ADMITTED, 0, 2);
    if (tb_init(&b, 10, 3, 0, 0) != 0) return EXIT_FAILURE;
    expect("huge-elapsed", &b, UINT64_MAX, 10, TB_ADMITTED, 0,
           UINT64_MAX);
    expect("regression-from-max", &b, 0, 1, TB_REGRESSION, 0,
           UINT64_MAX);

    /* Bad state: zeroed bucket (failed init) admits nothing. */
    if (tb_init(&b, 0, 1, 0, 0) == 0) return EXIT_FAILURE;
    checks++;
    if (tb_admit(&b, 0, 1) != TB_BAD_STATE ||
        tb_admit(NULL, 0, 1) != TB_BAD_STATE) {
        failures++;
        printf("FAIL bad-state admitted\n");
    }

    /* Exhaustive small case against brute-force refill:
     * refilled = min(cap, start + elapsed * refill), computed
     * directly (small values, no overflow). Admitted iff
     * refilled >= cost; final balance is refilled - cost when
     * admitted and refilled when insufficient. */
    for (cap = 1; cap <= 6; cap++)
        for (refill = 0; refill <= 3; refill++)
            for (start = 0; start <= cap; start++)
                for (elapsed = 0; elapsed <= 5; elapsed++)
                    for (cost = 1; cost <= cap; cost++) {
                        uint64_t refilled = start + elapsed * refill;
                        enum tb_result want, got;
                        uint64_t want_tokens;
                        if (refilled > cap) refilled = cap;
                        want = refilled >= cost ? TB_ADMITTED
                                                : TB_INSUFFICIENT;
                        want_tokens = refilled >= cost
                                          ? refilled - cost
                                          : refilled;
                        if (tb_init(&b, cap, refill, start, 40) != 0)
                            return EXIT_FAILURE;
                        got = tb_admit(&b, 40 + elapsed, cost);
                        checks++;
                        if (got != want ||
                            b.tokens != want_tokens ||
                            b.last != 40 + elapsed) {
                            failures++;
                            printf("FAIL exhaustive cap=%llu "
                                   "refill=%llu start=%llu "
                                   "elapsed=%llu cost=%llu "
                                   "result=%d want=%d tokens=%llu "
                                   "want=%llu\n",
                                   (unsigned long long)cap,
                                   (unsigned long long)refill,
                                   (unsigned long long)start,
                                   (unsigned long long)elapsed,
                                   (unsigned long long)cost,
                                   (int)got, (int)want,
                                   (unsigned long long)b.tokens,
                                   (unsigned long long)want_tokens);
                        }
                    }

    printf("token-bucket-ceng04: %d checks, %d failures\n",
           checks, failures);
    if (failures != 0) return EXIT_FAILURE;
    printf("token-bucket-ceng04-ok\n");
    return EXIT_SUCCESS;
}
