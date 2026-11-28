/*
 * A161454  Numbers n such that A160700(n) = 14.
 * https://oeis.org/A161454
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(1) = 14; for n >= 2, with k = n-1, a(n) = 16*k + (14 XOR
 *            A160700(k)), where A160700(k) is the XOR of the hex digits of k
 * Range:     u8 n <= 16, u16 n <= 4096, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned A160700_a(idx_t n)
{
    unsigned res = 0;
    while (n >= 16) {
        res ^= (unsigned)(n & 15);
        n >>= 4;
    }
    res ^= (unsigned)n;
    return res;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)14;
    idx_t k = n - 1;
    unsigned low = 14u ^ A160700_a(k);
    return (seq_t)k * 16 + (seq_t)low;
}
