/*
 * A161448  Numbers n such that A160700(n) = 8.
 * https://oeis.org/A161448
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 16*(n-1) + (8 XOR h(n-1)), where h(k) is the XOR of the
 *            hexadecimal digits of k (each block of 16 consecutive integers
 *            holds exactly one number whose hex-digit XOR is 8)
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
    idx_t x = 0;
    idx_t t = k;
    while (t > 0) {
        x ^= (t & 15);
        t >>= 4;
    }
    return (seq_t)k * 16 + (seq_t)(8 ^ x);
}
