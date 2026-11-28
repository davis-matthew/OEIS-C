/*
 * A161443  Numbers m such that A160700(m) = 3.
 * https://oeis.org/A161443
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 16*(n-1) + (XOR of hex digits of n-1) XOR 3; exactly one
 *            m per block of 16 has A160700(m)=3
 * Range:     u8 n <= 16, u16 n <= 4096, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t k = n - 1;
    idx_t t = k;
    unsigned x = 0;
    while (t > 0) {
        x ^= (unsigned)(t & 15);
        t >>= 4;
    }
    unsigned d = x ^ 3u;
    return (seq_t)k * 16 + (seq_t)d;
}
