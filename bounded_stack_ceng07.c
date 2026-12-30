/* bounded_stack_ceng07.c -- bounded LIFO stack (c-eng-07).
 *
 * Leader permission #1295, opinion #1305 in agi-lab.
 *
 * Why: a fixed-capacity stack needs explicit answers at both ends.
 * Pushing onto a full stack and popping an empty one are refusals,
 * not silent drops or reads of stale slots.  This primitive makes
 * both refusals return false with the stack and the caller's
 * out-parameter untouched, so an ignored return value cannot
 * corrupt state or leak a stale value.
 *
 * Invariants (checked by bs_valid, asserted throughout the tests):
 *   1 <= cap <= BS_CAP_MAX, depth <= cap.
 *   The top value is buf[depth - 1] when depth > 0; slots at or
 *   above depth hold no live value and are never read.
 *   depth == 0 is the canonical empty state; bs_clear returns to it
 *   without changing cap.
 *
 * Hand-written C11, no dependencies.  Stacks are a standard, prior
 * technique: no novelty claim is made (Condition 8), and no AGI
 * claim either.  CI is the judge; no local build was run.
 */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#define BS_CAP_MAX 64u

typedef struct {
    int64_t buf[BS_CAP_MAX];
    size_t cap;
    size_t depth;
} BoundedStack;

static bool bs_valid(const BoundedStack *s)
{
    return s != NULL && s->cap >= 1u && s->cap <= BS_CAP_MAX
        && s->depth <= s->cap;
}

static bool bs_init(BoundedStack *s, size_t cap)
{
    if (s == NULL || cap < 1u || cap > BS_CAP_MAX) {
        return false;
    }
    s->cap = cap;
    s->depth = 0u;
    for (size_t i = 0u; i < BS_CAP_MAX; i++) {
        s->buf[i] = 0;
    }
    return true;
}

static bool bs_push(BoundedStack *s, int64_t value)
{
    if (!bs_valid(s) || s->depth == s->cap) {
        return false;
    }
    s->buf[s->depth] = value;
    s->depth++;
    return true;
}

static bool bs_pop(BoundedStack *s, int64_t *out)
{
    if (!bs_valid(s) || out == NULL || s->depth == 0u) {
        return false;
    }
    s->depth--;
    *out = s->buf[s->depth];
    s->buf[s->depth] = 0;
    return true;
}

static bool bs_peek(const BoundedStack *s, int64_t *out)
{
    if (!bs_valid(s) || out == NULL || s->depth == 0u) {
        return false;
    }
    *out = s->buf[s->depth - 1u];
    return true;
}

static bool bs_clear(BoundedStack *s)
{
    if (!bs_valid(s)) {
        return false;
    }
    for (size_t i = 0u; i < s->depth; i++) {
        s->buf[i] = 0;
    }
    s->depth = 0u;
    return true;
}

static int failures = 0;

static void expect(bool cond, const char *what)
{
    if (!cond) {
        failures++;
        printf("FAIL: %s\n", what);
    }
}

int main(void)
{
    BoundedStack s;
    int64_t out = 777;

    /* Init refusals leave a usable stack untouched. */
    expect(bs_init(&s, 3u), "init cap 3");
    expect(!bs_init(&s, 0u), "init cap 0 refused");
    expect(!bs_init(&s, BS_CAP_MAX + 1u), "init over max refused");
    expect(!bs_init(NULL, 3u), "init NULL refused");
    expect(s.cap == 3u && s.depth == 0u, "failed init untouched");

    /* Empty end: pop and peek refuse, out untouched. */
    expect(!bs_pop(&s, &out) && out == 777, "pop empty refused");
    expect(!bs_peek(&s, &out) && out == 777, "peek empty refused");
    expect(!bs_pop(&s, NULL), "pop NULL out refused");
    expect(!bs_push(NULL, 1), "push NULL refused");

    /* LIFO order, peek does not consume. */
    expect(bs_push(&s, 10), "push 10");
    expect(bs_push(&s, -20), "push -20");
    expect(bs_peek(&s, &out) && out == -20 && s.depth == 2u,
           "peek sees top, depth unchanged");
    expect(bs_push(&s, 30), "push 30 fills stack");

    /* Full end: push refuses, state untouched. */
    expect(!bs_push(&s, 40), "push full refused");
    expect(s.depth == 3u, "full refusal keeps depth");
    expect(bs_peek(&s, &out) && out == 30, "full refusal keeps top");

    expect(bs_pop(&s, &out) && out == 30, "pop 30");
    expect(bs_pop(&s, &out) && out == -20, "pop -20");
    expect(bs_push(&s, 99), "push after pop reuses slot");
    expect(bs_pop(&s, &out) && out == 99, "pop 99");
    expect(bs_pop(&s, &out) && out == 10, "pop 10");
    expect(!bs_pop(&s, &out) && out == 10, "pop drained refused");

    /* Clear keeps cap, returns to canonical empty. */
    expect(bs_push(&s, 1) && bs_push(&s, 2), "refill for clear");
    expect(bs_clear(&s) && s.cap == 3u && s.depth == 0u, "clear");
    expect(!bs_peek(&s, &out), "peek after clear refused");
    expect(bs_clear(&s), "clear empty is fine");
    expect(!bs_clear(NULL), "clear NULL refused");

    /* Capacity-one edge: full and empty are one step apart. */
    expect(bs_init(&s, 1u), "init cap 1");
    expect(bs_push(&s, -5), "cap1 push");
    expect(!bs_push(&s, 6), "cap1 second push refused");
    expect(bs_pop(&s, &out) && out == -5, "cap1 pop");
    expect(!bs_pop(&s, &out), "cap1 pop empty refused");

    /* Max capacity fills exactly, then refuses. */
    expect(bs_init(&s, BS_CAP_MAX), "init cap max");
    bool filled = true;
    for (size_t i = 0u; i < BS_CAP_MAX; i++) {
        filled = filled && bs_push(&s, (int64_t)i);
    }
    expect(filled && s.depth == BS_CAP_MAX, "max fill");
    expect(!bs_push(&s, 12345), "max full refused");
    bool drained = true;
    for (size_t i = BS_CAP_MAX; i > 0u; i--) {
        drained = drained && bs_pop(&s, &out)
            && out == (int64_t)(i - 1u);
    }
    expect(drained && s.depth == 0u, "max drain in LIFO order");

    if (failures != 0) {
        printf("bounded-stack-ceng07: %d failure(s)\n", failures);
        return 1;
    }
    printf("bounded-stack-ceng07-ok\n");
    return 0;
}
