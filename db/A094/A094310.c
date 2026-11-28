/*
 * A094310  Triangle read by rows: T(n,k), the k-th term of the n-th row, is
 *          the product of all numbers from 1 to n except k: T(n,k) = n!/k.
 * https://oeis.org/A094310
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = n!/k = product of 1..n without k (products only)
 * Range:     u8 n <= 15, u16 n <= 36, u32 n <= 78, u64 n <= 210,
 *            u128 n <= 595, big any n
 * Validated: full, pass, 10011 terms through n = 10011 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, r = 1;
    while (r * (r + 1) / 2 < N) r++;
    uint64_t c = N - r * (r - 1) / 2;
    seq_t v = 1;
    for (uint64_t i = 2; i <= r; i++) if (i != c) v *= (seq_t)i;
    return v;
}
