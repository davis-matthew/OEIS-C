/*
 * A161444  Numbers n such that A160700(n) = 4.
 * https://oeis.org/A161444
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 16*(n-1) + (4 XOR h(n-1)), where h(k) is the XOR of the
 *            hexadecimal digits of k (A160700)
 * Range:     u8 n <= 16, u16 n <= 4096, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A161444_xor_hex(idx_t n)
{
    seq_t res = 0;
    while (n >= 16) {
        res ^= (seq_t)(n & 15);
        n >>= 4;
    }
    res ^= (seq_t)n;
    return res;
}

seq_t a(idx_t n)
{
    idx_t k = n - 1;
    seq_t d = (seq_t)4 ^ A161444_xor_hex(k);
    return (seq_t)k * (seq_t)16 + d;
}
