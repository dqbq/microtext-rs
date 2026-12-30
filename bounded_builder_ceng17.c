/* bounded_builder_ceng17.c -- bounded byte builder (c-eng-17).
 *
 * Leader permission brainGAS #1741, opinion #1748 in agi-lab;
 * owner approved whole team / everyone pushes and clone
 * work/push despite flags 2026-12-30.  Clone flagged by an
 * execution-risk check, so this slice was prepared by the
 * plain-read GitHub API fallback peers used; no local
 * build/test ran, CI is the judge.
 *
 * Distinct from prior c-eng slices: TTL map ceng16, LRU
 * ceng15, deque ceng14, sorted set ceng13, hashset ceng12,
 * bitset ceng11, arena ceng10 (allocation), heap ceng09,
 * union-find ceng08, stack ceng07, ring ceng06, escape
 * guard ceng02.  None of those is an append-only byte
 * builder with atomic overflow refusal.
 *
 * Contract: capacity chosen once at init, 1..BLD_MAX_CAP,
 * storage inline, no allocation, no resize.  Bytes are
 * arbitrary uint8_t; an embedded 0 byte is ordinary data.
 * Invariant: len <= cap, buf[len] == 0 (terminator, so a
 * builder holding no embedded 0 is also a C string), and
 * every byte after len is 0.
 *
 *   bld_append_byte returns 1 appended, 0 refused full
 *     (nothing mutated), -1 refused (NULL/corrupt).
 *   bld_append_slice(data, n) is atomic: 1 appended whole,
 *     0 refused because n exceeds the remaining capacity
 *     (nothing mutated, never a partial append, never a
 *     silent truncation), -1 refused (NULL builder/corrupt,
 *     or data NULL with n > 0).  n == 0 is a successful
 *     no-op even when full and even with data NULL.
 *   bld_append_repeat(byte, count) is the same atomic
 *     contract for count copies of one byte; count == 0
 *     is a successful no-op even when full.
 *   bld_pop(out) returns 1 with *out set to the last byte,
 *     0 when empty (*out untouched), -1 refused (untouched).
 *     The vacated slot is zeroed.
 *   bld_truncate(new_len) returns 1 when new_len <= len
 *     (tail zeroed, cap kept), -1 refused otherwise or on
 *     NULL/corrupt (nothing mutated).  Truncation never
 *     extends and never invents bytes.
 *   bld_get(idx, out) returns 1 hit, 0 out of range
 *     (*out untouched), -1 refused (untouched).
 *   bld_len / bld_remaining report len and cap - len.
 *   bld_clear empties the builder, keeps cap, zeroes buf.
 *   Corrupted state -- bad magic, cap outside
 *   1..BLD_MAX_CAP, len > cap, buf[len] != 0, or a nonzero
 *   byte after len -- is refused unmutated by every
 *   operation except bld_init, which overwrites wholesale
 *   (and itself refuses NULL / bad cap without mutating).
 *   Append/pop/get are O(1) or O(n) in the bytes moved;
 *   validation scans at most BLD_MAX_CAP + 1 bytes.
 *
 * Witness: exhaustive replay of every sequence of length 6
 * over eight operations {append 'a', append 0x00, append
 * slice "xy", append repeat 'c' x2, append slice "xyz",
 * pop, truncate to 1, clear} (8^6 = 262144 sequences;
 * cap 4 forces exact fills, atomic overflow refusals,
 * embedded NULs, pops and truncations) against a plain
 * array oracle, checking after every step the return
 * code, pop out value or untouched sentinel, len, exact
 * bytes, terminator, get of every index 0..5, and the
 * canonical invariant.  Plus targeted cap-1 and cap-64
 * exact fill, slice/repeat overflow atomicity by whole
 * struct snapshot, empty slice/repeat on a full builder,
 * NULL arguments, truncate beyond len / to len / to 0,
 * pop on empty, get out of range, every corruption class
 * refused unmutated by every operation, clear-keeps-cap,
 * reappend after pop/truncate/clear, and two independent
 * builders interleaved.
 *
 * Hand-written C11, no dependencies.  A bounded byte
 * builder is a classical, prior technique: no novelty
 * claim (Condition 8), no AGI claim.  Finite witness
 * only: cap 4 exhaustive over the eight operations above,
 * other capacities targeted only.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define BLD_MAX_CAP 64u
#define BLD_MAGIC 0x424C4431u /* "BLD1" */

typedef struct {
    uint32_t magic;
    size_t cap;
    size_t len;
    uint8_t buf[BLD_MAX_CAP + 1u]; /* buf[len] is the terminator */
} bld_t;

static int bld_valid(const bld_t *b) {
    if (b == NULL || b->magic != BLD_MAGIC) return 0;
    if (b->cap < 1 || b->cap > BLD_MAX_CAP || b->len > b->cap) return 0;
    if (b->buf[b->len] != 0) return 0;
    for (size_t i = b->len + 1; i <= BLD_MAX_CAP; i++)
        if (b->buf[i] != 0) return 0;
    return 1;
}

static int bld_init(bld_t *b, size_t cap) {
    if (b == NULL || cap < 1 || cap > BLD_MAX_CAP) return -1;
    memset(b, 0, sizeof *b);
    b->magic = BLD_MAGIC;
    b->cap = cap;
    return 1;
}

static int bld_append_byte(bld_t *b, uint8_t byte) {
    if (!bld_valid(b)) return -1;
    if (b->len >= b->cap) return 0;
    b->buf[b->len] = byte;
    b->len++;
    b->buf[b->len] = 0;
    return 1;
}

static int bld_append_slice(bld_t *b, const uint8_t *data, size_t n) {
    if (!bld_valid(b)) return -1;
    if (n > 0 && data == NULL) return -1;
    if (n > b->cap - b->len) return 0; /* atomic: whole or nothing */
    if (n > 0) memmove(b->buf + b->len, data, n); /* alias-safe */
    b->len += n;
    b->buf[b->len] = 0;
    return 1;
}

static int bld_append_repeat(bld_t *b, uint8_t byte, size_t count) {
    if (!bld_valid(b)) return -1;
    if (count > b->cap - b->len) return 0; /* atomic */
    if (count > 0) memset(b->buf + b->len, byte, count);
    b->len += count;
    b->buf[b->len] = 0;
    return 1;
}

static int bld_pop(bld_t *b, uint8_t *out) {
    if (!bld_valid(b) || out == NULL) return -1;
    if (b->len == 0) return 0;
    b->len--;
    *out = b->buf[b->len];
    b->buf[b->len] = 0;
    return 1;
}

static int bld_truncate(bld_t *b, size_t new_len) {
    if (!bld_valid(b) || new_len > b->len) return -1;
    memset(b->buf + new_len, 0, (BLD_MAX_CAP + 1u) - new_len);
    b->len = new_len;
    return 1;
}

static int bld_get(const bld_t *b, size_t idx, uint8_t *out) {
    if (!bld_valid(b) || out == NULL) return -1;
    if (idx >= b->len) return 0;
    *out = b->buf[idx];
    return 1;
}

static int bld_len(const bld_t *b, size_t *out) {
    if (!bld_valid(b) || out == NULL) return -1;
    *out = b->len;
    return 1;
}

static int bld_remaining(const bld_t *b, size_t *out) {
    if (!bld_valid(b) || out == NULL) return -1;
    *out = b->cap - b->len;
    return 1;
}

static int bld_clear(bld_t *b) {
    if (!bld_valid(b)) return -1;
    memset(b->buf, 0, sizeof b->buf);
    b->len = 0;
    return 1;
}

static unsigned long long checks;

#define CHECK(cond)                                                     \
    do {                                                                \
        if (!(cond)) {                                                  \
            printf("bounded_builder_ceng17 FAIL %s:%d %s\n",             \
                   __FILE__, __LINE__, #cond);                          \
            return 1;                                                   \
        }                                                               \
        checks++;                                                       \
    } while (0)

/* Every operation must refuse a corrupted builder unmutated. */
static int corrupt_refused(bld_t *b) {
    bld_t snap;
    uint8_t byte_out = 0xEEu;
    size_t size_out = 777u;
    const uint8_t xy[2] = {'x', 'y'};
    memcpy(&snap, b, sizeof snap);
    if (bld_append_byte(b, 'a') != -1) return 0;
    if (bld_append_slice(b, xy, 2) != -1) return 0;
    if (bld_append_repeat(b, 'c', 1) != -1) return 0;
    if (bld_pop(b, &byte_out) != -1 || byte_out != 0xEEu) return 0;
    if (bld_truncate(b, 0) != -1) return 0;
    if (bld_get(b, 0, &byte_out) != -1 || byte_out != 0xEEu) return 0;
    if (bld_len(b, &size_out) != -1 || size_out != 777u) return 0;
    if (bld_remaining(b, &size_out) != -1 || size_out != 777u) return 0;
    if (bld_clear(b) != -1) return 0;
    return memcmp(&snap, b, sizeof snap) == 0;
}

int main(void) {
    const uint8_t xy[2] = {'x', 'y'};
    const uint8_t xyz[3] = {'x', 'y', 'z'};
    const uint8_t abcd[4] = {'a', 'b', 'c', 'd'};

    /* Exhaustive cap-4 oracle replay: 8 ops, sequences of 6. */
    unsigned long long sequences = 0;
    for (unsigned seq = 0; seq < 262144u; seq++) {
        bld_t b;
        uint8_t oracle[4];
        size_t olen = 0;
        CHECK(bld_init(&b, 4) == 1);
        unsigned code = seq;
        for (int step = 0; step < 6; step++) {
            unsigned op = code % 8u;
            code /= 8u;
            int want, got;
            uint8_t out = 0xEEu;
            switch (op) {
            case 0: /* append 'a' */
                want = olen < 4 ? 1 : 0;
                got = bld_append_byte(&b, 'a');
                if (want == 1) oracle[olen++] = 'a';
                break;
            case 1: /* append embedded NUL */
                want = olen < 4 ? 1 : 0;
                got = bld_append_byte(&b, 0);
                if (want == 1) oracle[olen++] = 0;
                break;
            case 2: /* append slice "xy" */
                want = 2 <= 4 - olen ? 1 : 0;
                got = bld_append_slice(&b, xy, 2);
                if (want == 1) {
                    oracle[olen++] = 'x';
                    oracle[olen++] = 'y';
                }
                break;
            case 3: /* append repeat 'c' x2 */
                want = 2 <= 4 - olen ? 1 : 0;
                got = bld_append_repeat(&b, 'c', 2);
                if (want == 1) {
                    oracle[olen++] = 'c';
                    oracle[olen++] = 'c';
                }
                break;
            case 4: /* append slice "xyz" (often atomic refusal) */
                want = 3 <= 4 - olen ? 1 : 0;
                got = bld_append_slice(&b, xyz, 3);
                if (want == 1) {
                    oracle[olen++] = 'x';
                    oracle[olen++] = 'y';
                    oracle[olen++] = 'z';
                }
                break;
            case 5: /* pop */
                want = olen > 0 ? 1 : 0;
                got = bld_pop(&b, &out);
                if (want == 1) {
                    CHECK(out == oracle[olen - 1]);
                    olen--;
                } else {
                    CHECK(out == 0xEEu);
                }
                break;
            case 6: /* truncate to 1 */
                want = olen >= 1 ? 1 : -1;
                got = bld_truncate(&b, 1);
                if (want == 1) olen = 1;
                break;
            default: /* clear */
                want = 1;
                got = bld_clear(&b);
                olen = 0;
                break;
            }
            CHECK(got == want);
            CHECK(bld_valid(&b));
            CHECK(b.len == olen);
            CHECK(b.cap == 4);
            CHECK(memcmp(b.buf, oracle, olen) == 0);
            CHECK(b.buf[olen] == 0);
            size_t reported = 999u;
            CHECK(bld_len(&b, &reported) == 1 && reported == olen);
            CHECK(bld_remaining(&b, &reported) == 1 &&
                  reported == 4 - olen);
            for (size_t idx = 0; idx <= 5; idx++) {
                uint8_t cell = 0xEEu;
                int r = bld_get(&b, idx, &cell);
                if (idx < olen) {
                    CHECK(r == 1 && cell == oracle[idx]);
                } else {
                    CHECK(r == 0 && cell == 0xEEu);
                }
            }
        }
        sequences++;
    }
    CHECK(sequences == 262144u);

    /* Targeted: cap-1, exact fill, full refusals, empty no-ops. */
    bld_t b;
    bld_t snap;
    uint8_t out = 0xEEu;
    size_t size_out = 777u;
    CHECK(bld_init(&b, 1) == 1);
    CHECK(bld_pop(&b, &out) == 0 && out == 0xEEu);
    CHECK(bld_append_byte(&b, 'q') == 1);
    memcpy(&snap, &b, sizeof snap);
    CHECK(bld_append_byte(&b, 'r') == 0);
    CHECK(bld_append_slice(&b, xy, 2) == 0);
    CHECK(bld_append_repeat(&b, 'c', 1) == 0);
    CHECK(memcmp(&snap, &b, sizeof snap) == 0);
    CHECK(bld_append_slice(&b, NULL, 0) == 1);
    CHECK(bld_append_repeat(&b, 'c', 0) == 1);
    CHECK(memcmp(&snap, &b, sizeof snap) == 0);
    CHECK(bld_pop(&b, &out) == 1 && out == 'q');
    CHECK(b.len == 0 && b.buf[0] == 0 && b.buf[1] == 0);

    /* Targeted: atomic slice/repeat overflow, whole-struct proof. */
    CHECK(bld_init(&b, 4) == 1);
    CHECK(bld_append_slice(&b, abcd, 4) == 1);
    CHECK(b.len == 4 && b.buf[4] == 0);
    CHECK(bld_truncate(&b, 3) == 1);
    memcpy(&snap, &b, sizeof snap);
    CHECK(bld_append_slice(&b, xy, 2) == 0); /* 1 free, needs 2 */
    CHECK(bld_append_repeat(&b, 'c', 2) == 0);
    CHECK(memcmp(&snap, &b, sizeof snap) == 0);
    CHECK(bld_append_repeat(&b, 'z', 1) == 1);
    CHECK(b.buf[3] == 'z' && b.buf[4] == 0);

    /* Targeted: embedded NUL is data, terminator still holds. */
    CHECK(bld_init(&b, 8) == 1);
    CHECK(bld_append_byte(&b, 'a') == 1);
    CHECK(bld_append_byte(&b, 0) == 1);
    CHECK(bld_append_byte(&b, 'b') == 1);
    CHECK(b.len == 3 && b.buf[3] == 0);
    out = 0xEEu;
    CHECK(bld_get(&b, 1, &out) == 1 && out == 0);
    CHECK(bld_valid(&b));

    /* Targeted: truncate rules and tail zeroing. */
    memcpy(&snap, &b, sizeof snap);
    CHECK(bld_truncate(&b, 4) == -1); /* beyond len: never extends */
    CHECK(memcmp(&snap, &b, sizeof snap) == 0);
    CHECK(bld_truncate(&b, 3) == 1); /* to len: no-op */
    CHECK(memcmp(&snap, &b, sizeof snap) == 0);
    CHECK(bld_truncate(&b, 1) == 1);
    CHECK(b.len == 1 && b.buf[0] == 'a');
    for (size_t i = 1; i <= BLD_MAX_CAP; i++) CHECK(b.buf[i] == 0);
    CHECK(bld_append_slice(&b, xy, 2) == 1); /* reappend after cut */
    CHECK(b.len == 3 && b.buf[1] == 'x' && b.buf[2] == 'y');
    CHECK(bld_truncate(&b, 0) == 1);
    for (size_t i = 0; i <= BLD_MAX_CAP; i++) CHECK(b.buf[i] == 0);
    CHECK(b.cap == 8);

    /* Targeted: cap-64 exact fill by repeat. */
    CHECK(bld_init(&b, BLD_MAX_CAP) == 1);
    CHECK(bld_append_repeat(&b, 0xFFu, BLD_MAX_CAP) == 1);
    CHECK(b.len == BLD_MAX_CAP && b.buf[BLD_MAX_CAP] == 0);
    CHECK(bld_append_byte(&b, 1) == 0);
    CHECK(bld_clear(&b) == 1);
    CHECK(b.len == 0 && b.cap == BLD_MAX_CAP);
    for (size_t i = 0; i <= BLD_MAX_CAP; i++) CHECK(b.buf[i] == 0);

    /* Targeted: NULL arguments and bad init, all unmutated. */
    CHECK(bld_init(&b, 4) == 1);
    CHECK(bld_append_byte(&b, 'm') == 1);
    memcpy(&snap, &b, sizeof snap);
    CHECK(bld_init(NULL, 4) == -1);
    CHECK(bld_init(&b, 0) == -1);
    CHECK(bld_init(&b, BLD_MAX_CAP + 1u) == -1);
    CHECK(bld_append_byte(NULL, 'a') == -1);
    CHECK(bld_append_slice(&b, NULL, 1) == -1);
    CHECK(bld_append_slice(NULL, xy, 2) == -1);
    CHECK(bld_append_repeat(NULL, 'c', 1) == -1);
    out = 0xEEu;
    CHECK(bld_pop(&b, NULL) == -1);
    CHECK(bld_pop(NULL, &out) == -1 && out == 0xEEu);
    CHECK(bld_truncate(NULL, 0) == -1);
    CHECK(bld_get(&b, 0, NULL) == -1);
    CHECK(bld_get(NULL, 0, &out) == -1 && out == 0xEEu);
    size_out = 777u;
    CHECK(bld_len(&b, NULL) == -1);
    CHECK(bld_len(NULL, &size_out) == -1 && size_out == 777u);
    CHECK(bld_remaining(NULL, &size_out) == -1 && size_out == 777u);
    CHECK(bld_clear(NULL) == -1);
    CHECK(memcmp(&snap, &b, sizeof snap) == 0);

    /* Targeted: every corruption class refused unmutated. */
    bld_t c;
    CHECK(bld_init(&c, 4) == 1);
    CHECK(bld_append_slice(&c, xy, 2) == 1);
    bld_t bad = c;
    bad.magic ^= 1u;
    CHECK(corrupt_refused(&bad));
    bad = c;
    bad.cap = 0;
    CHECK(corrupt_refused(&bad));
    bad = c;
    bad.cap = BLD_MAX_CAP + 1u;
    CHECK(corrupt_refused(&bad));
    bad = c;
    bad.len = bad.cap + 1u;
    CHECK(corrupt_refused(&bad));
    bad = c;
    bad.buf[bad.len] = 'z'; /* terminator broken */
    CHECK(corrupt_refused(&bad));
    bad = c;
    bad.buf[bad.len + 2u] = 'z'; /* nonzero tail past terminator */
    CHECK(corrupt_refused(&bad));
    /* init overwrites even a corrupted builder wholesale. */
    CHECK(bld_init(&bad, 2) == 1);
    CHECK(bld_valid(&bad) && bad.len == 0 && bad.cap == 2);

    /* Targeted: two builders are independent. */
    bld_t other;
    CHECK(bld_init(&b, 4) == 1);
    CHECK(bld_init(&other, 4) == 1);
    CHECK(bld_append_byte(&b, '1') == 1);
    CHECK(bld_append_byte(&other, '2') == 1);
    CHECK(bld_append_byte(&other, '3') == 1);
    CHECK(b.len == 1 && b.buf[0] == '1');
    CHECK(other.len == 2 && other.buf[0] == '2' && other.buf[1] == '3');
    CHECK(bld_clear(&b) == 1);
    CHECK(other.len == 2 && bld_valid(&other));

    printf("bounded_builder_ceng17 ok sequences=%llu checks=%llu\n",
           sequences, checks);
    return 0;
}
