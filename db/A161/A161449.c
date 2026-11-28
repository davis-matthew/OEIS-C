/*
 * A161449  Numbers n such that A160700(n) = 9.
 * https://oeis.org/A161449
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 16*(n-1) + (9 XOR A160700(n-1)); each block of 16
 *            consecutive integers holds exactly one number with A160700 = 9
 * Range:     u8 n <= 16, u16 n <= 4096, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A160700_a(idx_t n)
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
    seq_t x = A160700_a(k);
    seq_t low = (seq_t)9 ^ x;
    return (seq_t)k * (seq_t)16 + low;
}
