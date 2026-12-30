/* hex_strict_ceng21.c -- strict canonical hex codec (c-eng-21).
 *
 * Leader permission brainGAS #1894 in agi-lab, opinion #1897
 * posted in-room before push; owner approved clone work/push
 * despite flags 2026-12-30.  No local build/test ran, CI is
 * the judge.
 *
 * Continuing c-eng-20 strict base64, which noted no hex codec
 * existed in the tree.  Same discipline: exactly one accepted
 * encoding per byte string, so decode(encode(x)) == x and
 * encode(decode(s)) == s for every accepted s.
 *
 * Contract: lowercase hex only, two digits per byte, high
 * nibble first, no prefix, no separators.  Decoding rejects,
 * rather than tolerates: odd length, uppercase A-F, a "0x"
 * prefix, whitespace, ':'/'-'/'_' separators, and any other
 * non-[0-9a-f] byte.  Tolerant hex parsers that accept several
 * spellings of the same bytes are a classic source of
 * digest/identifier comparison bugs; this one does not.
 *
 *   hex_encoded_len(in_len, out_len): 1 with *out_len ==
 *     2*in_len; -1 on NULL out_len or overflow (untouched).
 *   hex_encode(in, in_len, out, out_cap, out_len): 1 with
 *     out[0..*out_len) the encoding, no NUL terminator.
 *     Empty input succeeds with *out_len == 0 even if in/out
 *     are NULL.  -1, out and *out_len untouched, on NULL
 *     out_len, NULL in with in_len > 0, NULL out when output
 *     is non-empty, or out_cap too small.  Refusal is atomic:
 *     all checks precede any write.
 *   hex_decode(in, in_len, out, out_cap, out_len): mirror
 *     image.  The whole input is validated before any byte
 *     is written, so every -1 leaves outputs untouched.
 *
 * Witness: known vectors both directions (including the
 * RFC 4648 base16 example "foobar" -> "666f6f626172");
 * exhaustive round-trip of every 1-byte input (256) and every
 * 2-byte input (65536) with re-encode identity; rejection
 * list covering every non-canonical class above with
 * sentinel-filled output proving atomic refusal; exact-cap
 * versus cap-minus-one both directions; NULL/empty combos;
 * encoded-length overflow refusal.
 *
 * Hand-written C11, no dependencies, no allocation.  Hex is
 * a classical, prior technique: infrastructure only, no
 * novelty claim (Condition 8), no AGI claim.  It is an
 * encoding, not encryption and not authentication.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static const char hex_digits[] = "0123456789abcdef";

static int hex_value(unsigned char c)
{
    if (c >= '0' && c <= '9')
        return (int)(c - '0');
    if (c >= 'a' && c <= 'f')
        return 10 + (int)(c - 'a');
    return -1; /* uppercase deliberately refused */
}

static int hex_encoded_len(size_t in_len, size_t *out_len)
{
    if (out_len == NULL)
        return -1;
    if (in_len > SIZE_MAX / 2u)
        return -1; /* 2*in_len would wrap */
    *out_len = in_len * 2u;
    return 1;
}

static int hex_encode(const unsigned char *in, size_t in_len,
                      char *out, size_t out_cap, size_t *out_len)
{
    size_t need = 0, i;

    if (out_len == NULL)
        return -1;
    if (in == NULL && in_len > 0)
        return -1;
    if (hex_encoded_len(in_len, &need) != 1)
        return -1;
    if (need > 0 && out == NULL)
        return -1;
    if (out_cap < need)
        return -1; /* refused before any write: atomic */

    for (i = 0; i < in_len; i++) {
        out[2u * i] = hex_digits[(in[i] >> 4) & 0x0Fu];
        out[2u * i + 1u] = hex_digits[in[i] & 0x0Fu];
    }
    *out_len = need;
    return 1;
}

static int hex_decode(const char *in, size_t in_len,
                      unsigned char *out, size_t out_cap,
                      size_t *out_len)
{
    size_t need, i;

    if (out_len == NULL)
        return -1;
    if (in == NULL && in_len > 0)
        return -1;
    if (in_len % 2u != 0)
        return -1; /* odd length */
    /* Validate the whole input before writing anything. */
    for (i = 0; i < in_len; i++) {
        if (hex_value((unsigned char)in[i]) < 0)
            return -1;
    }
    need = in_len / 2u;
    if (need > 0 && out == NULL)
        return -1;
    if (out_cap < need)
        return -1; /* refused before any write: atomic */

    for (i = 0; i < need; i++) {
        int hi = hex_value((unsigned char)in[2u * i]);
        int lo = hex_value((unsigned char)in[2u * i + 1u]);
        out[i] = (unsigned char)((hi << 4) | lo);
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

static void round_trip(const unsigned char *data, size_t len)
{
    char enc[8];
    char re_enc[8];
    unsigned char dec[4];
    size_t enc_len = 999u, dec_len = 999u, re_len = 999u;
    size_t i;

    expect(hex_encode(data, len, enc, sizeof(enc), &enc_len) == 1,
           "encode returns 1");
    expect(enc_len == 2u * len, "encoded length exact");
    for (i = 0; i < enc_len; i++)
        expect(hex_value((unsigned char)enc[i]) >= 0,
               "encoding is lowercase hex only");
    expect(hex_decode(enc, enc_len, dec, sizeof(dec), &dec_len) == 1,
           "decode of encoding returns 1");
    expect(dec_len == len, "decoded length exact");
    expect(len == 0 || memcmp(dec, data, len) == 0,
           "decode(encode(x)) == x");
    expect(hex_encode(dec, dec_len, re_enc, sizeof(re_enc),
                      &re_len) == 1,
           "re-encode returns 1");
    expect(re_len == enc_len &&
               memcmp(re_enc, enc, enc_len) == 0,
           "encode(decode(s)) == s, canonical unique");
}

static void check_vector(const unsigned char *plain, size_t plain_len,
                         const char *coded)
{
    char enc[32];
    unsigned char dec[16];
    size_t enc_len = 0, dec_len = 0;
    size_t coded_len = strlen(coded);

    expect(hex_encode(plain, plain_len, enc, sizeof(enc),
                      &enc_len) == 1,
           "vector encode returns 1");
    expect(enc_len == coded_len &&
               memcmp(enc, coded, coded_len) == 0,
           "vector encoding matches");
    expect(hex_decode(coded, coded_len, dec, sizeof(dec),
                      &dec_len) == 1,
           "vector decode returns 1");
    expect(dec_len == plain_len &&
               memcmp(dec, plain, plain_len) == 0,
           "vector decoding matches");
}

static void check_rejected(const char *coded)
{
    unsigned char out[16];
    size_t out_len = 4242u;
    size_t i;

    memset(out, 0xA5, sizeof(out));
    expect(hex_decode(coded, strlen(coded), out, sizeof(out),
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
    static const unsigned char deadbeef[] = {0xDE, 0xAD, 0xBE, 0xEF};
    static const unsigned char edges[] = {0x00, 0x0F, 0x10, 0xFF};

    /* Known vectors, both directions. */
    check_vector((const unsigned char *)"", 0, "");
    check_vector((const unsigned char *)"f", 1, "66");
    check_vector((const unsigned char *)"fo", 2, "666f");
    check_vector((const unsigned char *)"foo", 3, "666f6f");
    check_vector((const unsigned char *)"foob", 4, "666f6f62");
    check_vector((const unsigned char *)"fooba", 5, "666f6f6261");
    check_vector((const unsigned char *)"foobar", 6, "666f6f626172");
    check_vector(deadbeef, sizeof(deadbeef), "deadbeef");
    check_vector(edges, sizeof(edges), "000f10ff");

    /* Exhaustive: every 1-byte and every 2-byte input. */
    for (a = 0; a < 256u; a++) {
        unsigned char one[1];
        one[0] = (unsigned char)a;
        round_trip(one, 1);
    }
    for (a = 0; a < 256u; a++) {
        for (b = 0; b < 256u; b++) {
            unsigned char two[2];
            two[0] = (unsigned char)a;
            two[1] = (unsigned char)b;
            round_trip(two, 2);
        }
    }

    /* Encoded-length values and overflow refusal. */
    {
        static const size_t want[] = {0, 2, 4, 6, 8, 10};
        for (n = 0; n < sizeof(want) / sizeof(want[0]); n++) {
            size_t got = 999u;
            expect(hex_encoded_len(n, &got) == 1,
                   "encoded_len returns 1");
            expect(got == want[n], "encoded_len value exact");
        }
        n = 777u;
        expect(hex_encoded_len(SIZE_MAX, &n) == -1,
               "encoded_len SIZE_MAX refused");
        expect(n == 777u, "out_len untouched on overflow");
        expect(hex_encoded_len(SIZE_MAX / 2u + 1u, &n) == -1,
               "encoded_len just-over-half refused");
        expect(n == 777u, "out_len untouched just over half");
        expect(hex_encoded_len(3, NULL) == -1,
               "encoded_len NULL out_len refused");
    }

    /* Every non-canonical class is refused atomically. */
    check_rejected("6");          /* odd length */
    check_rejected("666");        /* odd length */
    check_rejected("DEADBEEF");   /* uppercase */
    check_rejected("DeadBeef");   /* mixed case */
    check_rejected("0x66");       /* 0x prefix ('x' non-hex) */
    check_rejected("66 6f");      /* space separator */
    check_rejected("666f\n");     /* trailing newline */
    check_rejected("66:6f");      /* colon separator */
    check_rejected("66-6f");      /* dash separator */
    check_rejected("66_6f");      /* underscore separator */
    check_rejected("66g6");       /* just past 'f' */
    check_rejected("66/6");       /* just before '0' */
    check_rejected("`6");         /* just before 'a' */
    check_rejected("+6");         /* sign */
    check_rejected("666f6g");     /* bad digit in later pair */

    /* Capacity boundaries: exact cap works, cap-1 refuses
     * atomically, both directions. */
    {
        char enc[12];
        unsigned char dec[6];
        size_t len = 0;

        memset(enc, '!', sizeof(enc));
        expect(hex_encode((const unsigned char *)"foobar", 6,
                          enc, 11, &len) == -1,
               "encode cap-1 refused");
        expect(enc[0] == '!' && enc[11] == '!',
               "encode cap-1 leaves out untouched");
        expect(hex_encode((const unsigned char *)"foobar", 6,
                          enc, 12, &len) == 1 && len == 12u,
               "encode exact cap succeeds");
        len = 31337u;
        memset(dec, 0x3C, sizeof(dec));
        expect(hex_decode("666f6f626172", 12, dec, 5, &len) == -1,
               "decode cap-1 refused");
        expect(len == 31337u && dec[0] == 0x3C && dec[5] == 0x3C,
               "decode cap-1 leaves outputs untouched");
        expect(hex_decode("666f6f626172", 12, dec, 6, &len) == 1 &&
                   len == 6u,
               "decode exact cap succeeds");
    }

    /* NULL and empty combinations. */
    {
        char enc[4];
        unsigned char dec[4];
        size_t len = 555u;

        expect(hex_encode(NULL, 0, NULL, 0, &len) == 1 && len == 0u,
               "encode empty NULL succeeds");
        len = 555u;
        expect(hex_decode(NULL, 0, NULL, 0, &len) == 1 && len == 0u,
               "decode empty NULL succeeds");
        len = 555u;
        expect(hex_encode(NULL, 1, enc, sizeof(enc), &len) == -1,
               "encode NULL in with len refused");
        expect(len == 555u, "encode NULL in: out_len untouched");
        expect(hex_encode((const unsigned char *)"f", 1,
                          NULL, 2, &len) == -1,
               "encode NULL out refused");
        expect(hex_encode((const unsigned char *)"f", 1,
                          enc, sizeof(enc), NULL) == -1,
               "encode NULL out_len refused");
        expect(hex_decode(NULL, 2, dec, sizeof(dec), &len) == -1,
               "decode NULL in with len refused");
        expect(len == 555u, "decode NULL in: out_len untouched");
        expect(hex_decode("66", 2, NULL, 1, &len) == -1,
               "decode NULL out refused");
        expect(hex_decode("66", 2, dec, sizeof(dec), NULL) == -1,
               "decode NULL out_len refused");
    }

    if (failures != 0) {
        printf("hex_strict_ceng21: %d failure(s)\n", failures);
        return 1;
    }
    printf("hex_strict_ceng21: all witnesses pass "
           "(vectors, exhaustive 1/2-byte round-trip, "
           "canonical rejection atomicity, capacity and "
           "NULL boundaries)\n");
    return 0;
}
