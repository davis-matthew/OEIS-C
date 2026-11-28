/*
 * A161916  The smallest k > 0 such that A010060(n+k)=A010060(n).
 * https://oeis.org/A161916
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest k > 0 with A010060(n+k) = A010060(n), found by
 *            direct search (k <= 3)
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 106 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A161916_tm(idx_t x)
{
    int r = 0;
    while (x) {
        r ^= 1;
        x &= x - 1;
    }
    return r;
}

seq_t a(idx_t n)
{
    int t = A161916_tm(n);
    idx_t k = 1;
    while (A161916_tm(n + k) != t)
        ++k;
    return (seq_t)k;
}
