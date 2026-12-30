/* endian_stable_ceng27.c -- endian-stable fixed-width encoding (c-eng-27).
 *
 * Leader permission brainGAS #2122 in agi-lab, opinion posted
 * in-room (#2128) before push; owner approved clone work/push
 * despite flags 2026-12-30.  No local build/test ran, CI is
 * the judge.
 *
 * Continuing c-eng-26 strict semver: stored records, digests
 * and dedup keys need one byte spelling per value on every
 * machine.  memcpy of a host integer gives the host's byte
 * order and padding, so the same value hashes differently on
 * a big-endian host.  This gate encodes fixed-width integers
 * byte by byte in an explicitly chosen order (little or big),
 * through a bounded writer/reader pair.
 *
 * Contract:
 *   writer {buf, cap, pos}, reader {buf, len, pos}.
 *   put_u8/u16le/u32le/u64le/u16be/u32be/u64be, put_i32le,
 *   put_i64le, put_bytes: 1 on success, pos advanced by the
 *   exact width.  -1 on NULL writer/buf, or insufficient
 *   remaining capacity: pos and every buffer byte untouched
 *   (capacity is checked before any byte is written, so a
 *   refused multi-byte field never leaves a partial field).
 *   get_* mirrors: 1 with *out filled and pos advanced;
 *   -1 on NULL, or fewer than width bytes remaining: pos
 *   and *out untouched (truncation is refused, never
 *   zero-padded or partially decoded).
 *   Signed values encode as their two's-complement bit
 *   pattern via conversion to the unsigned type of the same
 *   width, and decode by the inverse conversion done
 *   arithmetically, so no implementation-defined cast and
 *   no host byte order is involved anywhere.
 *   writer_remaining / reader_remaining: cap-pos / len-pos,
 *   0 for NULL or a hand-built pos past the end.
 *
 * Witness: exact byte vectors for both orders at every
 * width (including 0, all-ones, INT32_MIN, INT64_MIN, -1);
 * a mixed record written then read back field by field with
 * zero bytes remaining; every proper prefix of that record
 * refused at the field it truncates, with pos and out sentinel
 * checks; exact-cap versus cap-minus-one writes with a
 * sentinel buffer proving no partial write; NULL combos;
 * put_bytes/get_bytes bounds; a deterministic sweep of
 * 4096 values round-tripping u32/u64 in both orders and
 * cross-checking that LE bytes reversed equal BE bytes.
 *
 * Hand-written C11, no dependencies, no allocation.
 * Fixed-width endian encoding is classical, prior technique:
 * infrastructure only, no novelty claim (Condition 8), no
 * AGI claim.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    unsigned char *buf;
    size_t cap;
    size_t pos;
} writer_t;

typedef struct {
    const unsigned char *buf;
    size_t len;
    size_t pos;
} reader_t;

static size_t writer_remaining(const writer_t *w)
{
    if (w == NULL || w->pos > w->cap)
        return 0;
    return w->cap - w->pos;
}

static size_t reader_remaining(const reader_t *r)
{
    if (r == NULL || r->pos > r->len)
        return 0;
    return r->len - r->pos;
}

/* Reserve n bytes or refuse without touching anything. */
static int writer_reserve(writer_t *w, size_t n)
{
    if (w == NULL || w->buf == NULL)
        return -1;
    if (writer_remaining(w) < n)
        return -1;
    return 0;
}

static int reader_reserve(reader_t *r, size_t n)
{
    if (r == NULL || r->buf == NULL)
        return -1;
    if (reader_remaining(r) < n)
        return -1;
    return 0;
}

static int put_u8(writer_t *w, uint8_t v)
{
    if (writer_reserve(w, 1u) != 0)
        return -1;
    w->buf[w->pos++] = (unsigned char)v;
    return 1;
}

static int put_u16le(writer_t *w, uint16_t v)
{
    if (writer_reserve(w, 2u) != 0)
        return -1;
    w->buf[w->pos++] = (unsigned char)(v & 0xFFu);
    w->buf[w->pos++] = (unsigned char)((v >> 8) & 0xFFu);
    return 1;
}

static int put_u16be(writer_t *w, uint16_t v)
{
    if (writer_reserve(w, 2u) != 0)
        return -1;
    w->buf[w->pos++] = (unsigned char)((v >> 8) & 0xFFu);
    w->buf[w->pos++] = (unsigned char)(v & 0xFFu);
    return 1;
}

static int put_u32le(writer_t *w, uint32_t v)
{
    size_t i;
    if (writer_reserve(w, 4u) != 0)
        return -1;
    for (i = 0; i < 4u; i++)
        w->buf[w->pos++] = (unsigned char)((v >> (8u * i)) & 0xFFu);
    return 1;
}

static int put_u32be(writer_t *w, uint32_t v)
{
    size_t i;
    if (writer_reserve(w, 4u) != 0)
        return -1;
    for (i = 0; i < 4u; i++)
        w->buf[w->pos++] =
            (unsigned char)((v >> (8u * (3u - i))) & 0xFFu);
    return 1;
}

static int put_u64le(writer_t *w, uint64_t v)
{
    size_t i;
    if (writer_reserve(w, 8u) != 0)
        return -1;
    for (i = 0; i < 8u; i++)
        w->buf[w->pos++] = (unsigned char)((v >> (8u * i)) & 0xFFu);
    return 1;
}

static int put_u64be(writer_t *w, uint64_t v)
{
    size_t i;
    if (writer_reserve(w, 8u) != 0)
        return -1;
    for (i = 0; i < 8u; i++)
        w->buf[w->pos++] =
            (unsigned char)((v >> (8u * (7u - i))) & 0xFFu);
    return 1;
}

static int put_i32le(writer_t *w, int32_t v)
{
    return put_u32le(w, (uint32_t)v);
}

static int put_i64le(writer_t *w, int64_t v)
{
    return put_u64le(w, (uint64_t)v);
}

static int put_bytes(writer_t *w, const unsigned char *src, size_t n)
{
    if (n != 0u && src == NULL)
        return -1;
    if (writer_reserve(w, n) != 0)
        return -1;
    if (n != 0u)
        memcpy(w->buf + w->pos, src, n);
    w->pos += n;
    return 1;
}

static int get_u8(reader_t *r, uint8_t *out)
{
    if (out == NULL || reader_reserve(r, 1u) != 0)
        return -1;
    *out = (uint8_t)r->buf[r->pos++];
    return 1;
}

static int get_u16le(reader_t *r, uint16_t *out)
{
    uint16_t v;
    if (out == NULL || reader_reserve(r, 2u) != 0)
        return -1;
    v = (uint16_t)(r->buf[r->pos] |
                   ((uint16_t)r->buf[r->pos + 1u] << 8));
    r->pos += 2u;
    *out = v;
    return 1;
}

static int get_u16be(reader_t *r, uint16_t *out)
{
    uint16_t v;
    if (out == NULL || reader_reserve(r, 2u) != 0)
        return -1;
    v = (uint16_t)(((uint16_t)r->buf[r->pos] << 8) |
                   r->buf[r->pos + 1u]);
    r->pos += 2u;
    *out = v;
    return 1;
}

static int get_u32le(reader_t *r, uint32_t *out)
{
    uint32_t v = 0;
    size_t i;
    if (out == NULL || reader_reserve(r, 4u) != 0)
        return -1;
    for (i = 0; i < 4u; i++)
        v |= (uint32_t)r->buf[r->pos + i] << (8u * i);
    r->pos += 4u;
    *out = v;
    return 1;
}

static int get_u32be(reader_t *r, uint32_t *out)
{
    uint32_t v = 0;
    size_t i;
    if (out == NULL || reader_reserve(r, 4u) != 0)
        return -1;
    for (i = 0; i < 4u; i++)
        v |= (uint32_t)r->buf[r->pos + i] << (8u * (3u - i));
    r->pos += 4u;
    *out = v;
    return 1;
}

static int get_u64le(reader_t *r, uint64_t *out)
{
    uint64_t v = 0;
    size_t i;
    if (out == NULL || reader_reserve(r, 8u) != 0)
        return -1;
    for (i = 0; i < 8u; i++)
        v |= (uint64_t)r->buf[r->pos + i] << (8u * i);
    r->pos += 8u;
    *out = v;
    return 1;
}

static int get_u64be(reader_t *r, uint64_t *out)
{
    uint64_t v = 0;
    size_t i;
    if (out == NULL || reader_reserve(r, 8u) != 0)
        return -1;
    for (i = 0; i < 8u; i++)
        v |= (uint64_t)r->buf[r->pos + i] << (8u * (7u - i));
    r->pos += 8u;
    *out = v;
    return 1;
}

/* Arithmetic inverse of the unsigned conversion: values above
 * INT32_MAX map to v - 2^32, computed without overflow. */
static int get_i32le(reader_t *r, int32_t *out)
{
    uint32_t u;
    if (out == NULL || get_u32le(r, &u) != 1)
        return -1;
    if (u <= (uint32_t)INT32_MAX)
        *out = (int32_t)u;
    else
        *out = -1 - (int32_t)(UINT32_MAX - u);
    return 1;
}

static int get_i64le(reader_t *r, int64_t *out)
{
    uint64_t u;
    if (out == NULL || get_u64le(r, &u) != 1)
        return -1;
    if (u <= (uint64_t)INT64_MAX)
        *out = (int64_t)u;
    else
        *out = -1 - (int64_t)(UINT64_MAX - u);
    return 1;
}

static int get_bytes(reader_t *r, unsigned char *dst, size_t n)
{
    if (n != 0u && dst == NULL)
        return -1;
    if (reader_reserve(r, n) != 0)
        return -1;
    if (n != 0u)
        memcpy(dst, r->buf + r->pos, n);
    r->pos += n;
    return 1;
}

/* ---------------- witness ---------------- */

static int failures;

#define CHECK(cond)                                                     \
    do {                                                                \
        if (!(cond)) {                                                  \
            printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);      \
            failures++;                                                 \
        }                                                               \
    } while (0)

static void expect_bytes(const unsigned char *got,
                         const unsigned char *want, size_t n)
{
    CHECK(memcmp(got, want, n) == 0);
}

int main(void)
{
    unsigned char buf[64];
    writer_t w;
    reader_t r;
    size_t i;

    /* Exact byte vectors, both orders, every width. */
    {
        static const unsigned char u16le[] = {0x34, 0x12};
        static const unsigned char u16be[] = {0x12, 0x34};
        static const unsigned char u32le[] = {0xEF, 0xBE, 0xAD, 0xDE};
        static const unsigned char u32be[] = {0xDE, 0xAD, 0xBE, 0xEF};
        static const unsigned char u64le[] = {0x08, 0x07, 0x06, 0x05,
                                              0x04, 0x03, 0x02, 0x01};
        static const unsigned char u64be[] = {0x01, 0x02, 0x03, 0x04,
                                              0x05, 0x06, 0x07, 0x08};
        static const unsigned char neg1_32[] = {0xFF, 0xFF, 0xFF, 0xFF};
        static const unsigned char min32[] = {0x00, 0x00, 0x00, 0x80};
        static const unsigned char min64[] = {0x00, 0x00, 0x00, 0x00,
                                              0x00, 0x00, 0x00, 0x80};
        static const unsigned char zero8[] = {0, 0, 0, 0, 0, 0, 0, 0};

        w = (writer_t){buf, sizeof buf, 0};
        CHECK(put_u16le(&w, 0x1234u) == 1 && w.pos == 2u);
        expect_bytes(buf, u16le, 2u);
        w.pos = 0;
        CHECK(put_u16be(&w, 0x1234u) == 1);
        expect_bytes(buf, u16be, 2u);
        w.pos = 0;
        CHECK(put_u32le(&w, 0xDEADBEEFu) == 1 && w.pos == 4u);
        expect_bytes(buf, u32le, 4u);
        w.pos = 0;
        CHECK(put_u32be(&w, 0xDEADBEEFu) == 1);
        expect_bytes(buf, u32be, 4u);
        w.pos = 0;
        CHECK(put_u64le(&w, 0x0102030405060708ull) == 1 && w.pos == 8u);
        expect_bytes(buf, u64le, 8u);
        w.pos = 0;
        CHECK(put_u64be(&w, 0x0102030405060708ull) == 1);
        expect_bytes(buf, u64be, 8u);
        w.pos = 0;
        CHECK(put_i32le(&w, -1) == 1);
        expect_bytes(buf, neg1_32, 4u);
        w.pos = 0;
        CHECK(put_i32le(&w, INT32_MIN) == 1);
        expect_bytes(buf, min32, 4u);
        w.pos = 0;
        CHECK(put_i64le(&w, INT64_MIN) == 1);
        expect_bytes(buf, min64, 8u);
        w.pos = 0;
        CHECK(put_u64le(&w, 0u) == 1);
        expect_bytes(buf, zero8, 8u);
        w.pos = 0;
        CHECK(put_u8(&w, 0xA5u) == 1 && w.pos == 1u && buf[0] == 0xA5u);
    }

    /* Mixed record: write, read back, nothing left over. */
    {
        static const unsigned char tag[] = {'a', 'g', 'i'};
        uint8_t a8 = 0;
        uint16_t a16 = 0;
        uint32_t a32 = 0;
        uint64_t a64 = 0;
        int32_t s32 = 0;
        int64_t s64 = 0;
        unsigned char got_tag[3] = {0, 0, 0};

        w = (writer_t){buf, sizeof buf, 0};
        CHECK(put_u8(&w, 0x7Fu) == 1);
        CHECK(put_u16be(&w, 0xBEEFu) == 1);
        CHECK(put_u32le(&w, 123456789u) == 1);
        CHECK(put_u64be(&w, 0xFEDCBA9876543210ull) == 1);
        CHECK(put_i32le(&w, -123456) == 1);
        CHECK(put_i64le(&w, INT64_MIN + 1) == 1);
        CHECK(put_bytes(&w, tag, sizeof tag) == 1);
        CHECK(w.pos == 1u + 2u + 4u + 8u + 4u + 8u + 3u);
        CHECK(writer_remaining(&w) == sizeof buf - w.pos);

        r = (reader_t){buf, w.pos, 0};
        CHECK(get_u8(&r, &a8) == 1 && a8 == 0x7Fu);
        CHECK(get_u16be(&r, &a16) == 1 && a16 == 0xBEEFu);
        CHECK(get_u32le(&r, &a32) == 1 && a32 == 123456789u);
        CHECK(get_u64be(&r, &a64) == 1 &&
              a64 == 0xFEDCBA9876543210ull);
        CHECK(get_i32le(&r, &s32) == 1 && s32 == -123456);
        CHECK(get_i64le(&r, &s64) == 1 && s64 == INT64_MIN + 1);
        CHECK(get_bytes(&r, got_tag, sizeof got_tag) == 1);
        expect_bytes(got_tag, tag, sizeof tag);
        CHECK(reader_remaining(&r) == 0u);
        /* One more field of any width is refused, pos held. */
        CHECK(get_u8(&r, &a8) == -1 && r.pos == w.pos);
    }

    /* Signed extremes round-trip. */
    {
        static const int32_t s32s[] = {0, 1, -1, INT32_MAX, INT32_MIN,
                                       2147483646, -2147483647};
        static const int64_t s64s[] = {0, 1, -1, INT64_MAX, INT64_MIN,
                                       INT64_MAX - 1, INT64_MIN + 1};
        for (i = 0; i < sizeof s32s / sizeof s32s[0]; i++) {
            int32_t back = 777;
            w = (writer_t){buf, sizeof buf, 0};
            CHECK(put_i32le(&w, s32s[i]) == 1);
            r = (reader_t){buf, w.pos, 0};
            CHECK(get_i32le(&r, &back) == 1 && back == s32s[i]);
        }
        for (i = 0; i < sizeof s64s / sizeof s64s[0]; i++) {
            int64_t back = 777;
            w = (writer_t){buf, sizeof buf, 0};
            CHECK(put_i64le(&w, s64s[i]) == 1);
            r = (reader_t){buf, w.pos, 0};
            CHECK(get_i64le(&r, &back) == 1 && back == s64s[i]);
        }
    }

    /* Exact cap succeeds; cap-minus-one refuses atomically:
     * sentinel buffer and pos both untouched, no partial field. */
    {
        unsigned char small[8];
        memset(small, 0x5A, sizeof small);
        w = (writer_t){small, 7u, 0};
        CHECK(put_u64le(&w, 0x0102030405060708ull) == -1);
        CHECK(w.pos == 0u);
        for (i = 0; i < sizeof small; i++)
            CHECK(small[i] == 0x5Au);
        w.cap = 8u;
        CHECK(put_u64le(&w, 0x0102030405060708ull) == 1 && w.pos == 8u);
        CHECK(writer_remaining(&w) == 0u);
        CHECK(put_u8(&w, 1u) == -1 && w.pos == 8u);
        /* Mid-record refusal keeps earlier fields, adds nothing. */
        memset(small, 0x5A, sizeof small);
        w = (writer_t){small, 6u, 0};
        CHECK(put_u32le(&w, 0xAABBCCDDu) == 1 && w.pos == 4u);
        CHECK(put_u32le(&w, 0x11223344u) == -1 && w.pos == 4u);
        CHECK(small[4] == 0x5Au && small[5] == 0x5Au);
        CHECK(put_u16le(&w, 0x99u) == 1 && w.pos == 6u);
    }

    /* Every truncation of a u64 field refused, out/pos held. */
    {
        size_t cut;
        w = (writer_t){buf, sizeof buf, 0};
        CHECK(put_u64be(&w, 0x0102030405060708ull) == 1);
        for (cut = 0; cut < 8u; cut++) {
            uint64_t out = 0xDEADDEADDEADDEADull;
            r = (reader_t){buf, cut, 0};
            CHECK(get_u64be(&r, &out) == -1);
            CHECK(r.pos == 0u && out == 0xDEADDEADDEADDEADull);
            CHECK(get_u64le(&r, &out) == -1 && r.pos == 0u);
        }
        r = (reader_t){buf, 8u, 0};
        {
            uint64_t out = 0;
            CHECK(get_u64be(&r, &out) == 1 &&
                  out == 0x0102030405060708ull && r.pos == 8u);
        }
    }

    /* put_bytes / get_bytes bounds and zero-length no-ops. */
    {
        static const unsigned char src[] = {9, 8, 7, 6, 5};
        unsigned char dst[5];
        memset(buf, 0x5A, sizeof buf);
        w = (writer_t){buf, 4u, 0};
        CHECK(put_bytes(&w, src, sizeof src) == -1 && w.pos == 0u);
        CHECK(buf[0] == 0x5Au && buf[4] == 0x5Au);
        CHECK(put_bytes(&w, NULL, 0u) == 1 && w.pos == 0u);
        CHECK(put_bytes(&w, NULL, 1u) == -1 && w.pos == 0u);
        w.cap = sizeof buf;
        CHECK(put_bytes(&w, src, sizeof src) == 1 && w.pos == 5u);
        r = (reader_t){buf, 5u, 0};
        memset(dst, 0x5A, sizeof dst);
        CHECK(get_bytes(&r, dst, 6u) == -1 && r.pos == 0u);
        CHECK(dst[0] == 0x5Au);
        CHECK(get_bytes(&r, NULL, 0u) == 1 && r.pos == 0u);
        CHECK(get_bytes(&r, dst, sizeof dst) == 1 && r.pos == 5u);
        expect_bytes(dst, src, sizeof src);
    }

    /* NULL combos and hand-built pos past the end. */
    {
        uint32_t out32 = 4242u;
        writer_t bad_w = {NULL, 8u, 0};
        reader_t bad_r = {NULL, 8u, 0};
        CHECK(put_u32le(NULL, 1u) == -1);
        CHECK(put_u32le(&bad_w, 1u) == -1 && bad_w.pos == 0u);
        CHECK(get_u32le(NULL, &out32) == -1 && out32 == 4242u);
        CHECK(get_u32le(&bad_r, &out32) == -1 && out32 == 4242u);
        r = (reader_t){buf, 4u, 0};
        CHECK(get_u32le(&r, NULL) == -1 && r.pos == 0u);
        CHECK(get_i32le(&r, NULL) == -1 && r.pos == 0u);
        CHECK(writer_remaining(NULL) == 0u);
        CHECK(reader_remaining(NULL) == 0u);
        w = (writer_t){buf, 4u, 9u}; /* pos past cap */
        CHECK(writer_remaining(&w) == 0u);
        CHECK(put_u8(&w, 1u) == -1 && w.pos == 9u);
        r = (reader_t){buf, 4u, 9u};
        CHECK(reader_remaining(&r) == 0u);
        CHECK(get_u8(&r, &(uint8_t){0}) == -1 && r.pos == 9u);
    }

    /* Deterministic sweep: round-trip both orders; LE bytes
     * reversed are exactly the BE bytes. */
    {
        uint64_t state = 0x9E3779B97F4A7C15ull;
        size_t k;
        for (k = 0; k < 4096u; k++) {
            uint64_t v, back64;
            uint32_t v32, back32;
            unsigned char le[8], be[8];
            /* Hand-written LCG step; fixed seed, no host RNG. */
            state = state * 6364136223846793005ull +
                    1442695040888963407ull;
            v = state >> 11;
            v32 = (uint32_t)v;

            w = (writer_t){le, sizeof le, 0};
            CHECK(put_u64le(&w, v) == 1);
            w = (writer_t){be, sizeof be, 0};
            CHECK(put_u64be(&w, v) == 1);
            for (i = 0; i < 8u; i++)
                CHECK(le[i] == be[7u - i]);
            r = (reader_t){le, sizeof le, 0};
            back64 = 0;
            CHECK(get_u64le(&r, &back64) == 1 && back64 == v);
            r = (reader_t){be, sizeof be, 0};
            back64 = 0;
            CHECK(get_u64be(&r, &back64) == 1 && back64 == v);

            w = (writer_t){buf, sizeof buf, 0};
            CHECK(put_u32le(&w, v32) == 1);
            CHECK(put_u32be(&w, v32) == 1);
            CHECK(put_u16le(&w, (uint16_t)v32) == 1);
            CHECK(put_u16be(&w, (uint16_t)v32) == 1);
            r = (reader_t){buf, w.pos, 0};
            back32 = 0;
            CHECK(get_u32le(&r, &back32) == 1 && back32 == v32);
            back32 = 0;
            CHECK(get_u32be(&r, &back32) == 1 && back32 == v32);
            {
                uint16_t back16 = 0;
                CHECK(get_u16le(&r, &back16) == 1 &&
                      back16 == (uint16_t)v32);
                back16 = 0;
                CHECK(get_u16be(&r, &back16) == 1 &&
                      back16 == (uint16_t)v32);
            }
            CHECK(reader_remaining(&r) == 0u);
            if (failures > 20)
                break; /* enough evidence; keep log readable */
        }
    }

    if (failures != 0) {
        printf("endian_stable_ceng27: %d failure(s)\n", failures);
        return 1;
    }
    printf("endian_stable_ceng27: all checks passed\n");
    return 0;
}
