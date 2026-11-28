/*
 * A161455  Numbers n such that A160700(n) = 15.
 * https://oeis.org/A161455
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 16*(n-1) + (15 XOR A160700(n-1)), where A160700(m) is the
 *            XOR of the hex digits of m (exactly one number in each block of
 *            16 has XOR 15)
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
    return (seq_t)k * 16 + (seq_t)(15 ^ x);
}
