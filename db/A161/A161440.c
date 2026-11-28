/*
 * A161440  Numbers m such that A160700(m) = 0.
 * https://oeis.org/A161440
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 16*(n-1) + A160700(n-1), since each block of 16
 *            consecutive integers 16k..16k+15 contains exactly one m with
 *            A160700(m)=0 (hex digit xor of k, in the last digit)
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
    return (seq_t)k * 16 + A160700_a(k);
}
