/* c-eng-08: exact serialized file-size measurement for a certificate.
 *
 * Small file is the target, so bytes are measured, never estimated.
 * Layout written by hand into a byte buffer (no struct padding, no
 * compression, no quantization -- those are prior mechanisms and are
 * not used; this tool only measures):
 *   header: 4 byte magic + 2 byte version + 2 byte slot count = 8
 *   per active slot: 1 byte offset + 8 byte q numerator
 *                    + 8 byte q denominator + 2 byte map id = 19
 * kappa = 2|P| is an accounting convention (theorem-04), reported in
 * its own column, never merged with the byte count.
 */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define HEADER_BYTES 8
#define SLOT_BYTES 19
#define MAX_SLOTS 64

static size_t write_certificate(uint8_t *buf, size_t cap, int slots) {
    if (slots < 0 || slots > MAX_SLOTS) return 0;
    size_t need = HEADER_BYTES + (size_t)slots * SLOT_BYTES;
    if (need > cap) return 0;
    memcpy(buf, "MTC1", 4);
    buf[4] = 0; buf[5] = 1;                 /* version 1 */
    buf[6] = (uint8_t)(slots >> 8);
    buf[7] = (uint8_t)slots;
    for (int i = 0; i < slots; i++) {
        uint8_t *s = buf + HEADER_BYTES + (size_t)i * SLOT_BYTES;
        s[0] = (uint8_t)i;                  /* offset */
        memset(s + 1, 0, 8); s[8] = 1;      /* q numerator = 1 */
        memset(s + 9, 0, 8); s[16] = 1;     /* q denominator = 1 */
        s[17] = 0; s[18] = (uint8_t)i;      /* map id */
    }
    return need;
}

int main(void) {
    static uint8_t buf[HEADER_BYTES + MAX_SLOTS * SLOT_BYTES];
    const int cases[] = {0, 1, 3, 10};
    for (size_t i = 0; i < sizeof cases / sizeof cases[0]; i++) {
        int p = cases[i];
        size_t bytes = write_certificate(buf, sizeof buf, p);
        size_t expect = HEADER_BYTES + (size_t)p * SLOT_BYTES;
        if (bytes != expect) {
            printf("FAIL P=%d bytes=%zu expect=%zu\n", p, bytes, expect);
            return 1;
        }
        printf("P=%d kappa=%d file_bytes=%zu\n", p, 2 * p, bytes);
    }
    if (write_certificate(buf, sizeof buf, MAX_SLOTS + 1) != 0) {
        printf("FAIL overflow accepted\n");
        return 1;
    }
    printf("size-measure-ok\n");
    return 0;
}
