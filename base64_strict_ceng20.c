/* base64_strict_ceng20.c -- strict bounded base64 codec (c-eng-20).
 *
 * Leader permission brainGAS #1862 in agi-lab, opinion #1867
 * posted in-room before push; owner approved clone work/push
 * despite flags 2026-12-30.  No local build/test ran, CI is
 * the judge.
 *
 * Distinct from prior c-eng slices: CRC-32 ceng19, varint
 * ceng18, builder ceng17, TTL ceng16, LRU ceng15, deque
 * ceng14, sorted set ceng13, hashset ceng12, bitset ceng11,
 * arena ceng10, heap ceng09, union-find ceng08, stack ceng07,
 * ring ceng06, UTF-8 strict ceng05, escape guard ceng02.
 * No base64 (or hex) codec existed in the tree.
 *
 * Contract: RFC 4648 base64, standard alphabet, canonical
 * padding only.  Decoding rejects, rather than tolerates:
 * lengths not a multiple of 4, whitespace, the URL-safe
 * '-'/'_' alphabet, '=' anywhere except one or two trailing
 * pad characters, and non-canonical encodings whose unused
 * trailing bits are non-zero.  So each byte string has
 * exactly one accepted encoding: decode(encode(x)) == x and
 * encode(decode(s)) == s for every accepted s.
 *
 *   b64_encoded_len(in_len, out_len): 1 with *out_len the
 *     exact encoded length; -1 on NULL out_len or overflow
 *     (out_len untouched).
 *   b64_encode(in, in_len, out, out_cap, out_len): 1 with
 *     out[0..*out_len) the encoding (no NUL terminator is
 *     written; the length is explicit).  Empty input
 *     succeeds with *out_len == 0 even if in/out are NULL.
 *     -1, with out and *out_len untouched, on NULL out_len,
 *     NULL in with in_len > 0, NULL out when output is
 *     non-empty, or out_cap smaller than needed.  All checks
 *     happen before any byte is written: refusal is atomic.
 *   b64_decode(in, in_len, out, out_cap, out_len): mirror
 *     image.  -1, atomically untouched, on any contract
 *     violation above or any non-canonical input; the whole
 *     input is validated before any byte is written.
 *
 * Witness: the RFC 4648 test vectors both directions;
 * exhaustive round-trip of every 1-byte and every 2-byte
 * input (256 + 65536), including exact encoded length,
 * padding shape, and re-encode identity; sampled 3-byte
 * inputs (65536 structured triples, no padding); a rejection
 * list covering every non-canonical class above, each with
 * sentinel-filled output proving atomic refusal; exact-cap
 * versus cap-minus-one boundaries both directions; NULL and
 * empty combinations; encoded-length overflow refusal.
 *
 * Hand-written C11, no dependencies, no allocation.  Base64
 * is a classical, prior technique: infrastructure only, no
 * novelty claim (Condition 8), no AGI claim.  It is an
 * encoding, not encryption and not authentication.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static const char b64_alphabet[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz"
    "0123456789+/";

static int b64_value(unsigned char c)
{
    if (c >= 'A' && c <= 'Z')
        return (int)(c - 'A');
    if (c >= 'a' && c <= 'z')
        return 26 + (int)(c - 'a');
    if (c >= '0' && c <= '9')
        return 52 + (int)(c - '0');
    if (c == '+')
        return 62;
    if (c == '/')
        return 63;
    return -1;
}

static int b64_encoded_len(size_t in_len, size_t *out_len)
{
    size_t groups;

    if (out_len == NULL)
        return -1;
    if (in_len > SIZE_MAX - 2u)
        return -1; /* (in_len + 2) would wrap */
    groups = (in_len + 2u) / 3u;
    if (groups > SIZE_MAX / 4u)
        return -1; /* groups * 4 would wrap */
    *out_len = groups * 4u;
    return 1;
}

static int b64_encode(const unsigned char *in, size_t in_len,
                      char *out, size_t out_cap, size_t *out_len)
{
    size_t need = 0, i = 0, o = 0;

    if (out_len == NULL)
        return -1;
    if (in == NULL && in_len > 0)
        return -1;
    if (b64_encoded_len(in_len, &need) != 1)
        return -1;
    if (need > 0 && out == NULL)
        return -1;
    if (out_cap < need)
        return -1; /* refused before any write: atomic */

    while (i + 3u <= in_len) {
        uint32_t v = ((uint32_t)in[i] << 16) |
                     ((uint32_t)in[i + 1u] << 8) |
                     (uint32_t)in[i + 2u];
        out[o++] = b64_alphabet[(v >> 18) & 63u];
        out[o++] = b64_alphabet[(v >> 12) & 63u];
        out[o++] = b64_alphabet[(v >> 6) & 63u];
        out[o++] = b64_alphabet[v & 63u];
        i += 3u;
    }
    if (in_len - i == 1u) {
        uint32_t v = (uint32_t)in[i] << 16;
        out[o++] = b64_alphabet[(v >> 18) & 63u];
        out[o++] = b64_alphabet[(v >> 12) & 63u];
        out[o++] = '=';
        out[o++] = '=';
    } else if (in_len - i == 2u) {
        uint32_t v = ((uint32_t)in[i] << 16) |
                     ((uint32_t)in[i + 1u] << 8);
        out[o++] = b64_alphabet[(v >> 18) & 63u];
        out[o++] = b64_alphabet[(v >> 12) & 63u];
        out[o++] = b64_alphabet[(v >> 6) & 63u];
        out[o++] = '=';
    }
    *out_len = o;
    return 1;
}

static int b64_decode(const char *in, size_t in_len,
                      unsigned char *out, size_t out_cap,
                      size_t *out_len)
{
    size_t pad = 0, need, i, o = 0;

    if (out_len == NULL)
        return -1;
    if (in == NULL && in_len > 0)
        return -1;
    if (in_len % 4u != 0)
        return -1;
    if (in_len > 0 && in[in_len - 1u] == '=')
        pad++;
    if (in_len > 1u && in[in_len - 2u] == '=')
        pad++;
    /* Validate the whole input before writing anything. */
    for (i = 0; i + pad < in_len; i++) {
        if (b64_value((unsigned char)in[i]) < 0)
            return -1; /* includes stray '=' and whitespace */
    }
    if (pad == 2u) {
        /* One byte kept: low 4 bits of 2nd sextet unused. */
        if ((b64_value((unsigned char)in[in_len - 3u]) & 15) != 0)
            return -1;
    } else if (pad == 1u) {
        /* Two bytes kept: low 2 bits of 3rd sextet unused. */
        if ((b64_value((unsigned char)in[in_len - 2u]) & 3) != 0)
            return -1;
    }
    need = (in_len / 4u) * 3u - pad;
    if (need > 0 && out == NULL)
        return -1;
    if (out_cap < need)
        return -1; /* refused before any write: atomic */

    for (i = 0; i < in_len; i += 4u) {
        int s0 = b64_value((unsigned char)in[i]);
        int s1 = b64_value((unsigned char)in[i + 1u]);
        int s2 = (in[i + 2u] == '=')
                     ? 0
                     : b64_value((unsigned char)in[i + 2u]);
        int s3 = (in[i + 3u] == '=')
                     ? 0
                     : b64_value((unsigned char)in[i + 3u]);
        uint32_t v = ((uint32_t)s0 << 18) | ((uint32_t)s1 << 12) |
                     ((uint32_t)s2 << 6) | (uint32_t)s3;
        if (o < need)
            out[o++] = (unsigned char)((v >> 16) & 0xFFu);
        if (o < need)
            out[o++] = (unsigned char)((v >> 8) & 0xFFu);
        if (o < need)
            out[o++] = (unsigned char)(v & 0xFFu);
    }
    *out_len = need;
    return 1;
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

static void round_trip(const unsigned char *data, size_t len,
                       size_t want_enc_len)
{
    char enc[16];
    char re_enc[16];
    unsigned char dec[16];
    size_t enc_len = 999u, dec_len = 999u, re_len = 999u;

    expect(b64_encode(data, len, enc, sizeof(enc), &enc_len) == 1,
           "encode returns 1");
    expect(enc_len == want_enc_len, "encoded length exact");
    expect(b64_decode(enc, enc_len, dec, sizeof(dec), &dec_len) == 1,
           "decode of encoding returns 1");
    expect(dec_len == len, "decoded length exact");
    expect(len == 0 || memcmp(dec, data, len) == 0,
           "decode(encode(x)) == x");
    expect(b64_encode(dec, dec_len, re_enc, sizeof(re_enc),
                      &re_len) == 1,
           "re-encode returns 1");
    expect(re_len == enc_len &&
               memcmp(re_enc, enc, enc_len) == 0,
           "encode(decode(s)) == s, canonical unique");
}

static void check_vector(const char *plain, const char *coded)
{
    char enc[16];
    unsigned char dec[16];
    size_t enc_len = 0, dec_len = 0;
    size_t plain_len = strlen(plain);
    size_t coded_len = strlen(coded);

    expect(b64_encode((const unsigned char *)plain, plain_len,
                      enc, sizeof(enc), &enc_len) == 1,
           "vector encode returns 1");
    expect(enc_len == coded_len &&
               memcmp(enc, coded, coded_len) == 0,
           "vector encoding matches RFC 4648");
    expect(b64_decode(coded, coded_len, dec, sizeof(dec),
                      &dec_len) == 1,
           "vector decode returns 1");
    expect(dec_len == plain_len &&
               memcmp(dec, plain, plain_len) == 0,
           "vector decoding matches RFC 4648");
}

static void check_rejected(const char *coded)
{
    unsigned char out[16];
    size_t out_len = 4242u;
    size_t i;

    memset(out, 0xA5, sizeof(out));
    expect(b64_decode(coded, strlen(coded), out, sizeof(out),
                      &out_len) == -1,
           "non-canonical input refused");
    expect(out_len == 4242u, "out_len untouched on refusal");
    for (i = 0; i < sizeof(out); i++)
        expect(out[i] == 0xA5, "out untouched on refusal");
}

int main(void)
{
    unsigned int a, b;
    size_t n;

    /* RFC 4648 section 10 vectors, both directions. */
    check_vector("", "");
    check_vector("f", "Zg==");
    check_vector("fo", "Zm8=");
    check_vector("foo", "Zm9v");
    check_vector("foob", "Zm9vYg==");
    check_vector("fooba", "Zm9vYmE=");
    check_vector("foobar", "Zm9vYmFy");

    /* Exhaustive: every 1-byte and every 2-byte input. */
    for (a = 0; a < 256u; a++) {
        unsigned char one[1];
        one[0] = (unsigned char)a;
        round_trip(one, 1, 4);
    }
    for (a = 0; a < 256u; a++) {
        for (b = 0; b < 256u; b++) {
            unsigned char two[2];
            two[0] = (unsigned char)a;
            two[1] = (unsigned char)b;
            round_trip(two, 2, 4);
        }
    }

    /* Sampled 3-byte inputs: 65536 structured triples,
     * covering every first two bytes once, no padding. */
    for (a = 0; a < 256u; a++) {
        for (b = 0; b < 256u; b++) {
            unsigned char three[3];
            three[0] = (unsigned char)a;
            three[1] = (unsigned char)b;
            three[2] = (unsigned char)(a ^ b ^ 0x5Au);
            round_trip(three, 3, 4);
        }
    }

    /* Encoded-length table and overflow refusal. */
    {
        static const size_t want[] = {0, 4, 4, 4, 8, 8, 8, 12};
        for (n = 0; n < sizeof(want) / sizeof(want[0]); n++) {
            size_t got = 999u;
            expect(b64_encoded_len(n, &got) == 1,
                   "encoded_len returns 1");
            expect(got == want[n], "encoded_len value exact");
        }
        n = 777u;
        expect(b64_encoded_len(SIZE_MAX, &n) == -1,
               "encoded_len SIZE_MAX refused");
        expect(n == 777u, "out_len untouched on overflow");
        expect(b64_encoded_len(SIZE_MAX - 1u, &n) == -1,
               "encoded_len near-max refused");
        expect(n == 777u, "out_len untouched near max");
        expect(b64_encoded_len(3, NULL) == -1,
               "encoded_len NULL out_len refused");
    }

    /* Every non-canonical class is refused atomically. */
    check_rejected("Zg=");      /* length not multiple of 4 */
    check_rejected("Zg===");    /* length 5 */
    check_rejected("Zm9vYg");   /* unpadded tail, length 6 */
    check_rejected("Zm9vYg=");  /* length 7 */
    check_rejected("Z===");     /* three pads */
    check_rejected("====");     /* all pad */
    check_rejected("=m9v");     /* leading pad */
    check_rejected("Zm=v");     /* pad in middle */
    check_rejected("Zg=a");     /* data after pad */
    check_rejected("Zm9 ");     /* whitespace */
    check_rejected("Zm9\n");    /* newline */
    check_rejected("Zm9-");     /* URL-safe alphabet */
    check_rejected("Zm9_");     /* URL-safe alphabet */
    check_rejected("Zm9*");     /* outside alphabet */
    check_rejected("Zh==");     /* non-zero unused bits, pad 2 */
    check_rejected("Zm9=");     /* non-zero unused bits, pad 1 */
    check_rejected("Zm9vZh=="); /* same, in a later group */

    /* Capacity boundaries: exact cap works, cap-1 refuses
     * atomically, both directions. */
    {
        char enc[8];
        unsigned char dec[8];
        size_t len = 0;

        memset(enc, '!', sizeof(enc));
        expect(b64_encode((const unsigned char *)"foobar", 6,
                          enc, 7, &len) == -1,
               "encode cap-1 refused");
        expect(enc[0] == '!' && enc[7] == '!',
               "encode cap-1 leaves out untouched");
        expect(b64_encode((const unsigned char *)"foobar", 6,
                          enc, 8, &len) == 1 && len == 8u,
               "encode exact cap succeeds");
        len = 31337u;
        memset(dec, 0x3C, sizeof(dec));
        expect(b64_decode("Zm9vYmFy", 8, dec, 5, &len) == -1,
               "decode cap-1 refused");
        expect(len == 31337u && dec[0] == 0x3C && dec[7] == 0x3C,
               "decode cap-1 leaves outputs untouched");
        expect(b64_decode("Zm9vYmFy", 8, dec, 6, &len) == 1 &&
                   len == 6u,
               "decode exact cap succeeds");
    }

    /* NULL and empty combinations. */
    {
        char enc[4];
        unsigned char dec[4];
        size_t len = 555u;

        expect(b64_encode(NULL, 0, NULL, 0, &len) == 1 && len == 0u,
               "encode empty NULL succeeds");
        len = 555u;
        expect(b64_decode(NULL, 0, NULL, 0, &len) == 1 && len == 0u,
               "decode empty NULL succeeds");
        len = 555u;
        expect(b64_encode(NULL, 1, enc, sizeof(enc), &len) == -1,
               "encode NULL in with len refused");
        expect(len == 555u, "encode NULL in: out_len untouched");
        expect(b64_encode((const unsigned char *)"f", 1,
                          NULL, 4, &len) == -1,
               "encode NULL out refused");
        expect(b64_encode((const unsigned char *)"f", 1,
                          enc, sizeof(enc), NULL) == -1,
               "encode NULL out_len refused");
        expect(b64_decode(NULL, 4, dec, sizeof(dec), &len) == -1,
               "decode NULL in with len refused");
        expect(len == 555u, "decode NULL in: out_len untouched");
        expect(b64_decode("Zg==", 4, NULL, 1, &len) == -1,
               "decode NULL out refused");
        expect(b64_decode("Zg==", 4, dec, sizeof(dec), NULL) == -1,
               "decode NULL out_len refused");
    }

    if (failures != 0) {
        printf("base64_strict_ceng20: %d failure(s)\n", failures);
        return 1;
    }
    printf("base64_strict_ceng20: all witnesses pass "
           "(RFC vectors, exhaustive 1/2-byte round-trip, "
           "sampled 3-byte, canonical rejection atomicity, "
           "capacity and NULL boundaries)\n");
    return 0;
}
