/*
 * A161441  Numbers n such that A160700(n) = 1.
 * https://oeis.org/A161441
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(1) = 1; for n >= 2, a(n) = 16*(n-1) + (A160700(n-1) XOR 1),
 *            since each block of 16 has exactly one term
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
    if (n <= 1) return (seq_t)1;
    idx_t m = n - 1;
    seq_t d = A160700_a(m) ^ (seq_t)1;
    return (seq_t)m * (seq_t)16 + d;
}
