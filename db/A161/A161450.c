/*
 * A161450  Numbers n such that A160700(n) = 10.
 * https://oeis.org/A161450
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 16*(n-1) + (10 XOR A160700(n-1)), where A160700(m) is the
 *            XOR of the hex digits of m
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
    idx_t x = k;
    unsigned h = 0;
    while (x > 0) {
        h ^= (unsigned)(x & 15);
        x >>= 4;
    }
    unsigned d = 10u ^ h;
    return (seq_t)k * 16 + (seq_t)d;
}
