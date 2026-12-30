/* crc32_ceng19.c -- own-written bitwise CRC-32 (c-eng-19).
 *
 * Leader permission brainGAS #1831 in agi-lab, opinion #1834
 * posted in-room before push; owner approved whole team /
 * everyone pushes and clone work/push despite flags
 * 2026-12-30.  Clone flagged by an execution-risk check, so
 * this slice was prepared by plain-read inspection and pushed
 * by the GitHub API fallback peers used; no local build/test
 * ran, CI is the judge.
 *
 * Distinct from prior c-eng slices: varint codec ceng18,
 * builder ceng17, TTL map ceng16, LRU ceng15, deque ceng14,
 * sorted set ceng13, hashset ceng12, bitset ceng11, arena
 * ceng10, heap ceng09, union-find ceng08, stack ceng07,
 * ring ceng06, utf8 strict ceng05, escape guard ceng02.
 * None of those is a checksum; no CRC slice existed.
 *
 * Contract: CRC-32 as in IEEE 802.3 / ISO-HDLC parameters --
 * reflected polynomial 0xEDB88320, initial value 0xFFFFFFFF,
 * final xor 0xFFFFFFFF, input and output reflected.  The
 * implementation is bitwise (no table, no allocation), so
 * the polynomial is the only constant.  This is a checksum
 * for accidental corruption, NOT a cryptographic hash and
 * NOT authentication.
 *
 *   crc32_init(ctx) returns 1, ctx ready; -1 on NULL ctx.
 *   crc32_update(ctx, data, len) returns 1 and folds len
 *     bytes into ctx; len == 0 is a no-op success even with
 *     NULL data; -1 on NULL ctx, or NULL data with len > 0,
 *     and then ctx is untouched (refusal is atomic: the
 *     check happens before any byte is folded).
 *   crc32_value(ctx, out) returns 1 with *out the checksum
 *     of everything folded so far; it does not disturb ctx,
 *     so update may continue afterwards; -1 on NULL ctx or
 *     NULL out (out untouched).
 *   crc32_compute(data, len, out) is the one-shot form:
 *     1 with *out set (empty input checksums to 0); -1 on
 *     NULL out, or NULL data with len > 0 (out untouched).
 *
 * Witness: published check vectors ("123456789" ->
 * 0xCBF43926 and friends); exhaustive comparison of every
 * 1-byte and every 2-byte input (256 + 65536) against an
 * independent oracle that first generates a 256-entry table
 * from the polynomial and then runs table-driven -- a
 * different code path from the bitwise implementation;
 * incremental equivalence: every split point of several
 * buffers, and every 2-byte input split 1+1, equals the
 * one-shot value; value-then-continue equals uninterrupted;
 * appended-check property: message plus its checksum in
 * little-endian byte order checksums to the constant
 * residue 0x2144DF1C; refusal atomicity by snapshot for
 * every NULL combination; empty input; and a single-bit
 * flip in a short message always changes the checksum
 * (exhaustive over all bit positions of a 4-byte message).
 *
 * Hand-written C11, no dependencies.  CRC is a classical,
 * prior technique: no novelty claim (Condition 8), no AGI
 * claim.  Finite witness only: inputs up to 2 bytes
 * exhaustive, longer inputs sampled by vectors and splits.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define CRC32_POLY 0xEDB88320u
#define CRC32_INIT 0xFFFFFFFFu
#define CRC32_XOROUT 0xFFFFFFFFu
#define CRC32_RESIDUE 0x2144DF1Cu

typedef struct {
    uint32_t state; /* running register, pre-final-xor */
} crc32_ctx;

static int crc32_init(crc32_ctx *ctx)
{
    if (ctx == NULL)
        return -1;
    ctx->state = CRC32_INIT;
    return 1;
}

static int crc32_update(crc32_ctx *ctx, const unsigned char *data,
                        size_t len)
{
    uint32_t crc;
    size_t i;
    int bit;

    if (ctx == NULL)
        return -1;
    if (data == NULL && len > 0)
        return -1; /* refused before any mutation: atomic */
    crc = ctx->state;
    for (i = 0; i < len; i++) {
        crc ^= (uint32_t)data[i];
        for (bit = 0; bit < 8; bit++) {
            uint32_t mask = (uint32_t)(-(int32_t)(crc & 1u));
            crc = (crc >> 1) ^ (CRC32_POLY & mask);
        }
    }
    ctx->state = crc;
    return 1;
}

static int crc32_value(const crc32_ctx *ctx, uint32_t *out)
{
    if (ctx == NULL || out == NULL)
        return -1;
    *out = ctx->state ^ CRC32_XOROUT;
    return 1;
}

static int crc32_compute(const unsigned char *data, size_t len,
                         uint32_t *out)
{
    crc32_ctx ctx;

    if (out == NULL)
        return -1;
    if (data == NULL && len > 0)
        return -1; /* out untouched */
    crc32_init(&ctx);
    crc32_update(&ctx, data, len);
    return crc32_value(&ctx, out);
}

/* ---- witness ---- */

static int failures = 0;

static void expect(int cond, const char *what)
{
    if (!cond) {
        if (failures < 20)
            printf("FAIL: %s\n", what);
        failures++;
    }
}

/* Independent oracle: generate the table from the polynomial,
 * then run table-driven.  Deliberately a different code path
 * from the bitwise implementation under test. */
static uint32_t oracle_table[256];
static int oracle_ready = 0;

static void oracle_build(void)
{
    uint32_t n;
    int k;

    if (oracle_ready)
        return;
    for (n = 0; n < 256; n++) {
        uint32_t c = n;
        for (k = 0; k < 8; k++)
            c = (c & 1u) ? (CRC32_POLY ^ (c >> 1)) : (c >> 1);
        oracle_table[n] = c;
    }
    oracle_ready = 1;
}

static uint32_t oracle_crc(const unsigned char *data, size_t len)
{
    uint32_t crc = CRC32_INIT;
    size_t i;

    oracle_build();
    for (i = 0; i < len; i++)
        crc = oracle_table[(crc ^ data[i]) & 0xFFu] ^ (crc >> 8);
    return crc ^ CRC32_XOROUT;
}

static void check_vector(const char *msg, uint32_t want)
{
    uint32_t got = 0xDEADBEEFu;

    expect(crc32_compute((const unsigned char *)msg, strlen(msg),
                         &got) == 1,
           "vector compute returns 1");
    expect(got == want, "vector value matches published check");
    expect(oracle_crc((const unsigned char *)msg, strlen(msg)) == want,
           "oracle agrees with published check");
}

int main(void)
{
    uint32_t v;
    unsigned int a, b;
    size_t i, split;

    /* Published check vectors. */
    check_vector("", 0x00000000u);
    check_vector("a", 0xE8B7BE43u);
    check_vector("abc", 0x352441C2u);
    check_vector("123456789", 0xCBF43926u);
    check_vector("The quick brown fox jumps over the lazy dog",
                 0x414FA339u);

    /* Exhaustive: every 1-byte and 2-byte input vs oracle,
     * plus incremental 1+1 split for every 2-byte input. */
    for (a = 0; a < 256; a++) {
        unsigned char one[1];
        one[0] = (unsigned char)a;
        expect(crc32_compute(one, 1, &v) == 1, "1-byte returns 1");
        expect(v == oracle_crc(one, 1), "1-byte matches oracle");
    }
    for (a = 0; a < 256; a++) {
        for (b = 0; b < 256; b++) {
            unsigned char two[2];
            crc32_ctx ctx;
            uint32_t inc = 0;

            two[0] = (unsigned char)a;
            two[1] = (unsigned char)b;
            expect(crc32_compute(two, 2, &v) == 1,
                   "2-byte returns 1");
            expect(v == oracle_crc(two, 2), "2-byte matches oracle");
            expect(crc32_init(&ctx) == 1, "init returns 1");
            expect(crc32_update(&ctx, two, 1) == 1,
                   "split update 1 returns 1");
            expect(crc32_update(&ctx, two + 1, 1) == 1,
                   "split update 2 returns 1");
            expect(crc32_value(&ctx, &inc) == 1, "value returns 1");
            expect(inc == v, "incremental 1+1 equals one-shot");
        }
    }

    /* Every split point of longer buffers equals one-shot,
     * and value-then-continue equals uninterrupted. */
    {
        static const char *samples[] = {
            "123456789",
            "The quick brown fox jumps over the lazy dog",
            "bounded primitives, witnessed",
            "x",
        };
        size_t s;

        for (s = 0; s < sizeof(samples) / sizeof(samples[0]); s++) {
            const unsigned char *msg =
                (const unsigned char *)samples[s];
            size_t len = strlen(samples[s]);
            uint32_t whole = 0;

            expect(crc32_compute(msg, len, &whole) == 1,
                   "sample compute returns 1");
            for (split = 0; split <= len; split++) {
                crc32_ctx ctx;
                uint32_t mid = 0, done = 0;

                crc32_init(&ctx);
                expect(crc32_update(&ctx, msg, split) == 1,
                       "split head returns 1");
                expect(crc32_value(&ctx, &mid) == 1,
                       "mid value returns 1");
                expect(mid == oracle_crc(msg, split),
                       "mid value matches oracle prefix");
                expect(crc32_update(&ctx, msg + split,
                                    len - split) == 1,
                       "split tail returns 1");
                expect(crc32_value(&ctx, &done) == 1,
                       "done value returns 1");
                expect(done == whole,
                       "value-then-continue equals one-shot");
            }
        }
    }

    /* Appended-check residue: msg || LE(crc(msg)) -> residue. */
    {
        static const char *samples[] = {
            "", "a", "123456789", "residue check, please",
        };
        size_t s;

        for (s = 0; s < sizeof(samples) / sizeof(samples[0]); s++) {
            unsigned char buf[64];
            size_t len = strlen(samples[s]);
            uint32_t c = 0, residue = 0;

            memcpy(buf, samples[s], len);
            expect(crc32_compute(buf, len, &c) == 1,
                   "residue base compute returns 1");
            buf[len + 0] = (unsigned char)(c & 0xFFu);
            buf[len + 1] = (unsigned char)((c >> 8) & 0xFFu);
            buf[len + 2] = (unsigned char)((c >> 16) & 0xFFu);
            buf[len + 3] = (unsigned char)((c >> 24) & 0xFFu);
            expect(crc32_compute(buf, len + 4, &residue) == 1,
                   "residue compute returns 1");
            expect(residue == CRC32_RESIDUE,
                   "appended check yields constant residue");
        }
    }

    /* Single-bit flips: exhaustive over a 4-byte message,
     * every flip must change the checksum. */
    {
        unsigned char msg[4] = {0x00, 0x5A, 0xA5, 0xFF};
        uint32_t base = 0;

        expect(crc32_compute(msg, 4, &base) == 1,
               "flip base returns 1");
        for (i = 0; i < 32; i++) {
            unsigned char flipped[4];
            uint32_t fv = 0;

            memcpy(flipped, msg, 4);
            flipped[i / 8] ^= (unsigned char)(1u << (i % 8));
            expect(crc32_compute(flipped, 4, &fv) == 1,
                   "flip compute returns 1");
            expect(fv != base, "single-bit flip changes checksum");
        }
    }

    /* Refusal atomicity: snapshots must survive every NULL. */
    {
        crc32_ctx ctx, snapshot;
        uint32_t out = 0x12345678u;

        expect(crc32_init(NULL) == -1, "init NULL refused");
        crc32_init(&ctx);
        crc32_update(&ctx, (const unsigned char *)"seed", 4);
        snapshot = ctx;

        expect(crc32_update(NULL, (const unsigned char *)"x", 1) == -1,
               "update NULL ctx refused");
        expect(crc32_update(&ctx, NULL, 3) == -1,
               "update NULL data with len refused");
        expect(ctx.state == snapshot.state,
               "ctx untouched after refused update");
        expect(crc32_update(&ctx, NULL, 0) == 1,
               "update NULL data len 0 is no-op success");
        expect(ctx.state == snapshot.state,
               "ctx untouched after empty update");

        expect(crc32_value(NULL, &out) == -1,
               "value NULL ctx refused");
        expect(out == 0x12345678u, "out untouched, NULL ctx");
        expect(crc32_value(&ctx, NULL) == -1,
               "value NULL out refused");
        expect(ctx.state == snapshot.state,
               "ctx untouched after refused value");

        expect(crc32_compute(NULL, 5, &out) == -1,
               "compute NULL data with len refused");
        expect(out == 0x12345678u, "out untouched, NULL data");
        expect(crc32_compute((const unsigned char *)"x", 1, NULL) == -1,
               "compute NULL out refused");
        expect(crc32_compute(NULL, 0, &out) == 1,
               "compute empty NULL data succeeds");
        expect(out == 0u, "empty input checksums to 0");
    }

    if (failures != 0) {
        printf("crc32_ceng19: %d failure(s)\n", failures);
        return 1;
    }
    printf("crc32_ceng19: all witnesses pass "
           "(vectors, exhaustive 1/2-byte vs table oracle, "
           "splits, residue, bit flips, refusal atomicity)\n");
    return 0;
}
