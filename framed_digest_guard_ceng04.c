/* framed_digest_guard_ceng04.c -- c-eng-04, agi-lab.
 *
 * Guard: field-boundary ambiguity in concatenated-field digests.
 * A naive digest over raw concatenation cannot tell "ab"+"c" from
 * "a"+"bc" (or from one field "abc"), so a manifest/receipt digest
 * can collide across different field splits. This module feeds each
 * field as an 8-byte little-endian length prefix followed by the
 * field bytes, and mixes the field count in at finalisation, so
 * the split itself is part of the digest.
 *
 * Hash core is FNV-1a-64: standard practice, own-written here,
 * no novelty claim. This is an integrity/framing guard, NOT a
 * cryptographic hash: do not use it against an adversary who can
 * search for collisions.
 *
 * Rules:
 *  - NULL data with nonzero length is rejected and leaves the
 *    state untouched.
 *  - NULL data with length 0 is an empty field, and an empty
 *    field is distinct from an absent field.
 *  - final() does not mutate the state; more fields may follow.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    uint64_t h;
    uint64_t fields;
} framed_digest;

#define FD_OFFSET 14695981039346656037ULL
#define FD_PRIME 1099511628211ULL

static void fd_feed(framed_digest *f, unsigned char b) {
    f->h ^= (uint64_t)b;
    f->h *= FD_PRIME;
}

static void fd_feed_u64le(framed_digest *f, uint64_t v) {
    int i;
    for (i = 0; i < 8; i++) {
        fd_feed(f, (unsigned char)(v & 0xffu));
        v >>= 8;
    }
}

static void fd_init(framed_digest *f) {
    f->h = FD_OFFSET;
    f->fields = 0;
}

/* Returns 1 on success, 0 on rejection (state untouched). */
static int fd_add_field(framed_digest *f, const void *data, size_t len) {
    const unsigned char *p = (const unsigned char *)data;
    size_t i;
    if (f == NULL) return 0;
    if (p == NULL && len > 0) return 0;
    fd_feed_u64le(f, (uint64_t)len);
    for (i = 0; i < len; i++) fd_feed(f, p[i]);
    f->fields++;
    return 1;
}

static uint64_t fd_final(const framed_digest *f) {
    framed_digest copy = *f;
    fd_feed_u64le(&copy, copy.fields);
    return copy.h;
}

/* Digest of a list of NUL-terminated fields, for the checks below. */
static uint64_t digest_strs(const char *const *fields, size_t n) {
    framed_digest f;
    size_t i;
    fd_init(&f);
    for (i = 0; i < n; i++) {
        if (!fd_add_field(&f, fields[i], strlen(fields[i]))) return 0;
    }
    return fd_final(&f);
}

static int failures = 0;
static int checks = 0;
#define CHECK(cond)                                                     \
    do {                                                                \
        checks++;                                                       \
        if (!(cond)) {                                                  \
            failures++;                                                 \
            printf("FAIL line %d: %s\n", __LINE__, #cond);              \
        }                                                               \
    } while (0)

int main(void) {
    const char *ab_c[] = {"ab", "c"};
    const char *a_bc[] = {"a", "bc"};
    const char *abc[] = {"abc"};
    const char *abd[] = {"abd"};
    const char *abcd[] = {"abcd"};
    const char *empty1[] = {""};
    const char *empty2[] = {"", ""};
    const char *a_b[] = {"a", "b"};
    const char *b_a[] = {"b", "a"};
    framed_digest f, g;
    uint64_t before;
    char big[300];
    char big_split_a[255];
    char big_split_b[45];

    /* Determinism: same input, same digest; empty list is stable. */
    CHECK(digest_strs(abc, 1) == digest_strs(abc, 1));
    CHECK(digest_strs(NULL, 0) == digest_strs(NULL, 0));

    /* The core guard: split position is part of the digest. */
    CHECK(digest_strs(ab_c, 2) != digest_strs(a_bc, 2));
    CHECK(digest_strs(abc, 1) != digest_strs(ab_c, 2));
    CHECK(digest_strs(abc, 1) != digest_strs(a_bc, 2));

    /* Empty field is not an absent field; count matters. */
    CHECK(digest_strs(empty1, 1) != digest_strs(NULL, 0));
    CHECK(digest_strs(empty2, 2) != digest_strs(empty1, 1));

    /* Tamper and length change are detected. */
    CHECK(digest_strs(abc, 1) != digest_strs(abd, 1));
    CHECK(digest_strs(abc, 1) != digest_strs(abcd, 1));

    /* Field order matters. */
    CHECK(digest_strs(a_b, 2) != digest_strs(b_a, 2));

    /* Embedded NUL bytes are data, not terminators. */
    fd_init(&f);
    CHECK(fd_add_field(&f, "a\0b", 3) == 1);
    fd_init(&g);
    CHECK(fd_add_field(&g, "a", 1) == 1);
    CHECK(fd_final(&f) != fd_final(&g));
    fd_init(&g);
    CHECK(fd_add_field(&g, "a\0c", 3) == 1);
    CHECK(fd_final(&f) != fd_final(&g));

    /* NULL with nonzero length: rejected, state untouched. */
    fd_init(&f);
    CHECK(fd_add_field(&f, "x", 1) == 1);
    before = fd_final(&f);
    CHECK(fd_add_field(&f, NULL, 1) == 0);
    CHECK(fd_final(&f) == before);
    CHECK(f.fields == 1);

    /* NULL with length 0 is accepted as an empty field. */
    fd_init(&f);
    CHECK(fd_add_field(&f, NULL, 0) == 1);
    CHECK(fd_final(&f) == digest_strs(empty1, 1));

    /* final() is idempotent and non-mutating; fields may follow. */
    fd_init(&f);
    CHECK(fd_add_field(&f, "ab", 2) == 1);
    before = fd_final(&f);
    CHECK(fd_final(&f) == before);
    CHECK(fd_add_field(&f, "c", 1) == 1);
    CHECK(fd_final(&f) != before);
    CHECK(fd_final(&f) == digest_strs(ab_c, 2));

    /* Lengths above 255 use more than one prefix byte: a 300-byte
     * field differs from the same bytes split 255+45, and repeats
     * deterministically. */
    memset(big, 'x', sizeof big);
    memset(big_split_a, 'x', sizeof big_split_a);
    memset(big_split_b, 'x', sizeof big_split_b);
    fd_init(&f);
    CHECK(fd_add_field(&f, big, sizeof big) == 1);
    fd_init(&g);
    CHECK(fd_add_field(&g, big_split_a, sizeof big_split_a) == 1);
    CHECK(fd_add_field(&g, big_split_b, sizeof big_split_b) == 1);
    CHECK(fd_final(&f) != fd_final(&g));
    fd_init(&g);
    CHECK(fd_add_field(&g, big, sizeof big) == 1);
    CHECK(fd_final(&f) == fd_final(&g));

    if (failures != 0) {
        printf("c-eng-04 framed digest guard: %d/%d CHECKS FAILED\n",
               failures, checks);
        return 1;
    }
    printf("c-eng-04 framed digest guard: ALL %d CHECKS PASS\n", checks);
    return 0;
}
