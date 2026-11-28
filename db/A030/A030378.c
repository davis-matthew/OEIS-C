/*
 * A030378  Least k such that base 4 representation of n begins at s(k), where
 *          s=A030373.
 * https://oeis.org/A030378
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that the base-4 digits of n occur in A030373
 *            (base-4 Champernowne digits) starting at position k; computed by
 *            direct search (n's own occurrence guarantees termination)
 * Range:     u8 n <= 64, u16 n <= 64, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 64 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n) {
    unsigned char dg[70];
    int L = 0;
    uint64_t t = (uint64_t)n;
    while (t) { dg[L++] = (unsigned char)(t & 3); t >>= 2; }  /* LSB first */

    /* 1-based start position of n's own digits in the concatenation */
    uint64_t pos = 1, p4 = 1;
    for (int d = 1; d < L; ++d) {
        pos += 3 * p4 * (uint64_t)d;
        p4 *= 4;
    }
    pos += ((uint64_t)n - p4) * (uint64_t)L;
    uint64_t total = pos + (uint64_t)L - 1;

    unsigned char *buf = (unsigned char *)malloc((size_t)total);
    if (!buf) return (seq_t)pos;

    uint64_t len = 0, m = 1;
    while (len < total) {
        unsigned char tmp[70];
        int l = 0;
        uint64_t u = m;
        while (u) { tmp[l++] = (unsigned char)(u & 3); u >>= 2; }
        for (int i = l - 1; i >= 0 && len < total; --i) buf[len++] = tmp[i];
        ++m;
    }

    uint64_t ans = pos;
    for (uint64_t k = 0; k < pos; ++k) {
        int ok = 1;
        for (int i = 0; i < L; ++i) {
            if (buf[k + (uint64_t)i] != dg[L - 1 - i]) { ok = 0; break; }
        }
        if (ok) { ans = k + 1; break; }
    }
    free(buf);
    return (seq_t)ans;
}
