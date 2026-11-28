/*
 * A161447  Numbers n such that A160700(n) = 7.
 * https://oeis.org/A161447
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 16*(n-1) + (7 XOR h(n-1)), where h(k) is the XOR of the
 *            hexadecimal digits of k (A160700). Each block 16k..16k+15 holds
 *            exactly one term
 * Range:     u8 n <= 16, u16 n <= 4096, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned A160700_hexxor(idx_t k)
{
    unsigned r = 0;
    while (k > 0) {
        r ^= (unsigned)(k & 15);
        k >>= 4;
    }
    return r;
}

seq_t a(idx_t n)
{
    idx_t k = n - 1;
    unsigned low = 7u ^ A160700_hexxor(k);
    return (seq_t)k * 16 + (seq_t)low;
}
