/*
 * A161442  Numbers n such that A160700(n) = 2.
 * https://oeis.org/A161442
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 16*(n-1) + (2 XOR h(n-1)), where h(m) is the XOR of the
 *            hexadecimal digits of m (each block of 16 consecutive integers
 *            contains exactly one k with A160700(k) = 2)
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
    idx_t m = n - 1;
    idx_t x = 0;
    idx_t t = m;
    while (t > 0) {
        x ^= (t & 15);
        t >>= 4;
    }
    return (seq_t)m * 16 + (seq_t)(x ^ 2);
}
