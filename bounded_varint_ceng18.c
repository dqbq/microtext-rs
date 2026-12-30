/* bounded_varint_ceng18.c -- canonical bounded varint (c-eng-18).
 *
 * Leader permission brainGAS #1800 in agi-lab, opinion #1815
 * posted in-room before push; owner approved whole team / everyone
 * pushes and clone work/push despite flags 2026-12-30.
 * Clone flagged by an execution-risk check, so this slice was
 * prepared by plain-read inspection and pushed by the GitHub
 * API fallback peers used; no local build/test ran, CI is
 * the judge.
 *
 * Distinct from prior c-eng slices: builder ceng17, TTL map
 * ceng16, LRU ceng15, deque ceng14, sorted set ceng13,
 * hashset ceng12, bitset ceng11, arena ceng10, heap ceng09,
 * union-find ceng08, stack ceng07, ring ceng06, escape guard
 * ceng02, utf8 strict ceng05.  None of those is a canonical
 * variable-length integer codec.
 *
 * Contract: unsigned 32-bit values in canonical (minimal)
 * little-endian base-128 form, 1..5 bytes, high bit set on
 * every byte except the last.  No allocation.
 *
 *   vi_encoded_len(v, out) returns 1 with *out in 1..5,
 *     -1 on NULL out (untouched).
 *   vi_encode(v, out, cap, out_len) returns 1 and writes
 *     exactly the canonical bytes, *out_len set; 0 when cap
 *     is too small (out and *out_len untouched -- refusal is
 *     atomic, never a partial write); -1 on NULL out/out_len
 *     (untouched).
 *   vi_decode(in, len, out, consumed) returns 1 with *out
 *     the value and *consumed in 1..5, so concatenated
 *     values parse one after another and trailing bytes are
 *     the caller's; 0 when the input is truncated (len == 0,
 *     or every byte present has the continuation bit and
 *     fewer than 5 bytes are present); -1 when invalid:
 *     NULL argument, non-canonical padding (a multi-byte
 *     form whose final payload group is 0, e.g. 80 00), or
 *     overflow (a fifth byte with the continuation bit set,
 *     or a fifth payload group above 0x0F, which would
 *     exceed 32 bits).  On 0 and -1 both outputs are
 *     untouched.  A fifth byte is judged on its own: the
 *     decoder never reads a sixth byte.
 *
 * Witness: exhaustive round-trip of every value
 * 0..2097151 (2^21 values, all 1-, 2- and 3-byte canonical
 * forms) against an independent divide-by-128 oracle,
 * checking exact bytes, encoded length, decode value,
 * consumed length, and that an appended trailing byte is
 * left unconsumed; exhaustive classification of every
 * 1-byte and 2-byte input (256 + 65536) against an oracle
 * classifier (value / truncated / non-canonical); targeted
 * 4- and 5-byte boundaries (2^21, 2^28-1, 2^28, 2^32-1),
 * overflow fifth bytes, six-byte forms, non-canonical
 * padding at every length, truncation at every length,
 * encode capacity exact / one-short atomicity by sentinel
 * snapshot, NULL arguments, and concatenated parsing.
 *
 * Hand-written C11, no dependencies.  Variable-length
 * integer coding is a classical, prior technique: no
 * novelty claim (Condition 8), no AGI claim.  Finite
 * witness only: values below 2^21 exhaustive, larger
 * values targeted at the length boundaries.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define VI_MAX_BYTES 5u

static int vi_encoded_len(uint32_t v, size_t *out) {
    if (out == NULL) return -1;
    size_t n = 1;
    while (v >= 128u) {
        v >>= 7;
        n++;
    }
    *out = n;
    return 1;
}

static int vi_encode(uint32_t v, uint8_t *out, size_t cap,
                     size_t *out_len) {
    if (out == NULL || out_len == NULL) return -1;
    size_t need = 0;
    vi_encoded_len(v, &need);
    if (cap < need) return 0; /* atomic refusal: nothing written */
    for (size_t i = 0; i < need; i++) {
        uint8_t group = (uint8_t)(v & 0x7Fu);
        v >>= 7;
        out[i] = (i + 1 < need) ? (uint8_t)(group | 0x80u) : group;
    }
    *out_len = need;
    return 1;
}

static int vi_decode(const uint8_t *in, size_t len, uint32_t *out,
                     size_t *consumed) {
    if (in == NULL || out == NULL || consumed == NULL) return -1;
    if (len == 0) return 0; /* truncated: no byte at all */
    uint64_t value = 0;
    size_t limit = len < VI_MAX_BYTES ? len : VI_MAX_BYTES;
    for (size_t i = 0; i < limit; i++) {
        uint8_t byte = in[i];
        uint8_t group = (uint8_t)(byte & 0x7Fu);
        if (i == VI_MAX_BYTES - 1u) {
            /* Fifth byte: continuation or payload above 0x0F
             * would exceed 32 bits. */
            if ((byte & 0x80u) != 0 || group > 0x0Fu) return -1;
        }
        value |= (uint64_t)group << (7u * i);
        if ((byte & 0x80u) == 0) {
            if (i > 0 && group == 0) return -1; /* padding */
            *out = (uint32_t)value;
            *consumed = i + 1;
            return 1;
        }
    }
    /* Every byte present continued.  limit < 5 means the
     * input ran out (truncated); limit == 5 was already
     * refused above at the fifth byte. */
    return 0;
}

static unsigned long long checks;

#define CHECK(cond)                                                     \
    do {                                                                \
        if (!(cond)) {                                                  \
            printf("bounded_varint_ceng18 FAIL %s:%d %s\n",              \
                   __FILE__, __LINE__, #cond);                          \
            return 1;                                                   \
        }                                                               \
        checks++;                                                       \
    } while (0)

/* Independent oracle: repeated division by 128. */
static size_t oracle_encode(uint32_t v, uint8_t *out) {
    size_t n = 0;
    do {
        uint8_t group = (uint8_t)(v % 128u);
        v /= 128u;
        out[n++] = v > 0 ? (uint8_t)(group | 0x80u) : group;
    } while (v > 0);
    return n;
}

int main(void) {
    /* Exhaustive: every value below 2^21 round-trips. */
    unsigned long long values = 0;
    for (uint32_t v = 0; v < 2097152u; v++) {
        uint8_t want[VI_MAX_BYTES];
        size_t want_len = oracle_encode(v, want);
        uint8_t buf[VI_MAX_BYTES + 1u];
        memset(buf, 0xEE, sizeof buf);
        size_t got_len = 777u;
        CHECK(vi_encode(v, buf, VI_MAX_BYTES, &got_len) == 1);
        CHECK(got_len == want_len);
        CHECK(memcmp(buf, want, want_len) == 0);
        CHECK(buf[want_len] == 0xEEu); /* nothing past the form */
        size_t reported = 777u;
        CHECK(vi_encoded_len(v, &reported) == 1);
        CHECK(reported == want_len);
        uint32_t back = 0xDEADBEEFu;
        size_t consumed = 777u;
        CHECK(vi_decode(buf, want_len, &back, &consumed) == 1);
        CHECK(back == v);
        CHECK(consumed == want_len);
        /* A trailing byte is the caller's, never consumed. */
        buf[want_len] = 0xFFu;
        back = 0xDEADBEEFu;
        consumed = 777u;
        CHECK(vi_decode(buf, want_len + 1u, &back, &consumed) == 1);
        CHECK(back == v && consumed == want_len);
        values++;
    }
    CHECK(values == 2097152u);

    /* Exhaustive: every 1-byte input. */
    for (unsigned b0 = 0; b0 < 256u; b0++) {
        uint8_t in[1] = {(uint8_t)b0};
        uint32_t out = 0xDEADBEEFu;
        size_t consumed = 777u;
        int r = vi_decode(in, 1, &out, &consumed);
        if (b0 < 128u) {
            CHECK(r == 1 && out == b0 && consumed == 1);
        } else {
            CHECK(r == 0); /* continuation, then nothing */
            CHECK(out == 0xDEADBEEFu && consumed == 777u);
        }
    }

    /* Exhaustive: every 2-byte input. */
    unsigned long long pairs = 0;
    for (unsigned b0 = 0; b0 < 256u; b0++) {
        for (unsigned b1 = 0; b1 < 256u; b1++) {
            uint8_t in[2] = {(uint8_t)b0, (uint8_t)b1};
            uint32_t out = 0xDEADBEEFu;
            size_t consumed = 777u;
            int r = vi_decode(in, 2, &out, &consumed);
            if (b0 < 128u) {
                /* Complete in one byte; second is trailing. */
                CHECK(r == 1 && out == b0 && consumed == 1);
            } else if (b1 >= 128u) {
                CHECK(r == 0); /* still continuing, truncated */
                CHECK(out == 0xDEADBEEFu && consumed == 777u);
            } else if (b1 == 0) {
                CHECK(r == -1); /* non-canonical padding */
                CHECK(out == 0xDEADBEEFu && consumed == 777u);
            } else {
                uint32_t want = (b0 & 0x7Fu) | ((uint32_t)b1 << 7);
                CHECK(r == 1 && out == want && consumed == 2);
            }
            pairs++;
        }
    }
    CHECK(pairs == 65536u);

    /* Targeted: length boundaries, exact canonical bytes. */
    static const struct {
        uint32_t v;
        uint8_t bytes[VI_MAX_BYTES];
        size_t len;
    } bounds[] = {
        {0u, {0x00u, 0, 0, 0, 0}, 1},
        {127u, {0x7Fu, 0, 0, 0, 0}, 1},
        {128u, {0x80u, 0x01u, 0, 0, 0}, 2},
        {16383u, {0xFFu, 0x7Fu, 0, 0, 0}, 2},
        {16384u, {0x80u, 0x80u, 0x01u, 0, 0}, 3},
        {2097151u, {0xFFu, 0xFFu, 0x7Fu, 0, 0}, 3},
        {2097152u, {0x80u, 0x80u, 0x80u, 0x01u, 0}, 4},
        {268435455u, {0xFFu, 0xFFu, 0xFFu, 0x7Fu, 0}, 4},
        {268435456u, {0x80u, 0x80u, 0x80u, 0x80u, 0x01u}, 5},
        {4294967295u, {0xFFu, 0xFFu, 0xFFu, 0xFFu, 0x0Fu}, 5},
    };
    for (size_t i = 0; i < sizeof bounds / sizeof bounds[0]; i++) {
        uint8_t buf[VI_MAX_BYTES];
        size_t got_len = 777u;
        CHECK(vi_encode(bounds[i].v, buf, VI_MAX_BYTES, &got_len) == 1);
        CHECK(got_len == bounds[i].len);
        CHECK(memcmp(buf, bounds[i].bytes, bounds[i].len) == 0);
        uint32_t back = 0xDEADBEEFu;
        size_t consumed = 777u;
        CHECK(vi_decode(bounds[i].bytes, bounds[i].len, &back,
                        &consumed) == 1);
        CHECK(back == bounds[i].v && consumed == bounds[i].len);
    }

    /* Targeted: encode capacity, atomic refusal by snapshot. */
    uint8_t buf[VI_MAX_BYTES];
    uint8_t snap[VI_MAX_BYTES];
    memset(buf, 0xEE, sizeof buf);
    memcpy(snap, buf, sizeof snap);
    size_t got_len = 777u;
    CHECK(vi_encode(268435456u, buf, 4, &got_len) == 0);
    CHECK(got_len == 777u);
    CHECK(memcmp(snap, buf, sizeof snap) == 0);
    CHECK(vi_encode(0u, buf, 0, &got_len) == 0);
    CHECK(got_len == 777u);
    CHECK(memcmp(snap, buf, sizeof snap) == 0);
    CHECK(vi_encode(268435456u, buf, 5, &got_len) == 1);
    CHECK(got_len == 5);
    /* Extra capacity is left alone past the form. */
    memset(buf, 0xEE, sizeof buf);
    CHECK(vi_encode(300u, buf, VI_MAX_BYTES, &got_len) == 1);
    CHECK(got_len == 2 && buf[0] == 0xACu && buf[1] == 0x02u);
    CHECK(buf[2] == 0xEEu && buf[3] == 0xEEu && buf[4] == 0xEEu);

    /* Targeted: overflow and six-byte forms refused. */
    static const uint8_t overflow[][6] = {
        {0xFFu, 0xFFu, 0xFFu, 0xFFu, 0x1Fu, 0}, /* payload 31 */
        {0xFFu, 0xFFu, 0xFFu, 0xFFu, 0x7Fu, 0}, /* payload 127 */
        {0x80u, 0x80u, 0x80u, 0x80u, 0x10u, 0}, /* payload 16 */
        {0x80u, 0x80u, 0x80u, 0x80u, 0x81u, 0x01u}, /* 6 bytes */
        {0xFFu, 0xFFu, 0xFFu, 0xFFu, 0x8Fu, 0x01u}, /* cont 5th */
    };
    for (size_t i = 0; i < sizeof overflow / sizeof overflow[0]; i++) {
        uint32_t out = 0xDEADBEEFu;
        size_t consumed = 777u;
        CHECK(vi_decode(overflow[i], 6, &out, &consumed) == -1);
        CHECK(out == 0xDEADBEEFu && consumed == 777u);
    }

    /* Targeted: non-canonical padding at every length. */
    static const uint8_t padded[][5] = {
        {0x80u, 0x00u, 0, 0, 0},
        {0x81u, 0x00u, 0, 0, 0},
        {0x80u, 0x80u, 0x00u, 0, 0},
        {0x80u, 0x80u, 0x80u, 0x00u, 0},
        {0x80u, 0x80u, 0x80u, 0x80u, 0x00u},
    };
    for (size_t i = 0; i < sizeof padded / sizeof padded[0]; i++) {
        uint32_t out = 0xDEADBEEFu;
        size_t consumed = 777u;
        CHECK(vi_decode(padded[i], i + 2u, &out, &consumed) == -1);
        CHECK(out == 0xDEADBEEFu && consumed == 777u);
    }

    /* Targeted: truncation at every length, plus empty. */
    static const uint8_t trunc_in[4] = {0x80u, 0x80u, 0x80u, 0x80u};
    for (size_t len = 0; len <= 4u; len++) {
        uint32_t out = 0xDEADBEEFu;
        size_t consumed = 777u;
        CHECK(vi_decode(trunc_in, len, &out, &consumed) == 0);
        CHECK(out == 0xDEADBEEFu && consumed == 777u);
    }

    /* Targeted: NULL arguments, outputs untouched. */
    uint32_t out = 0xDEADBEEFu;
    size_t consumed = 777u;
    size_t size_out = 777u;
    const uint8_t one[1] = {0x01u};
    CHECK(vi_encoded_len(1u, NULL) == -1);
    CHECK(vi_encode(1u, NULL, 5, &size_out) == -1);
    CHECK(size_out == 777u);
    CHECK(vi_encode(1u, buf, 5, NULL) == -1);
    CHECK(vi_decode(NULL, 1, &out, &consumed) == -1);
    CHECK(vi_decode(NULL, 0, &out, &consumed) == -1);
    CHECK(vi_decode(one, 1, NULL, &consumed) == -1);
    CHECK(vi_decode(one, 1, &out, NULL) == -1);
    CHECK(out == 0xDEADBEEFu && consumed == 777u);

    /* Targeted: concatenated values parse in sequence. */
    uint8_t stream[16];
    size_t off = 0;
    size_t n = 0;
    CHECK(vi_encode(0u, stream + off, sizeof stream - off, &n) == 1);
    off += n;
    CHECK(vi_encode(300u, stream + off, sizeof stream - off, &n) == 1);
    off += n;
    CHECK(vi_encode(4294967295u, stream + off, sizeof stream - off,
                    &n) == 1);
    off += n;
    CHECK(off == 1u + 2u + 5u);
    static const uint32_t want_vals[3] = {0u, 300u, 4294967295u};
    size_t pos = 0;
    for (size_t i = 0; i < 3; i++) {
        uint32_t got = 0xDEADBEEFu;
        size_t used = 777u;
        CHECK(vi_decode(stream + pos, off - pos, &got, &used) == 1);
        CHECK(got == want_vals[i]);
        pos += used;
    }
    CHECK(pos == off);

    printf("bounded_varint_ceng18 ok values=%llu pairs=%llu "
           "checks=%llu\n",
           values, pairs, checks);
    return 0;
}
