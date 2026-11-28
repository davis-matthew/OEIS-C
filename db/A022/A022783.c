/*
 * A022783  Place where n-th 1 occurs in A023121.
 * https://oeis.org/A022783
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n + Sum_{k=0..n-1} floor(k*sqrt(2/3)), the position of
 *            the pair (1,n) in the ordering of i+j*sqrt(2/3)
 * Range:     u8 n <= 24, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t sum = (seq_t)n;
    unsigned __int128 m = 0;
    for (idx_t k = 1; k < n; ++k) {
        unsigned __int128 kk = (unsigned __int128)k * k * 2;
        while (3 * (m + 1) * (m + 1) <= kk) ++m;
        sum += (seq_t)(idx_t)m;
    }
    return sum;
}
