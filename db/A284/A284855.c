/*
 * A284855  Array read by antidiagonals: T(n,k) = number of necklaces with n
 *          beads and k colors that are the same when turned over.
 * https://oeis.org/A284855
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = k^((n+1)/2) for odd n, k^(n/2) (k+1)/2 for even n; antidiagonal d >= 2 lists
 *            n = 1..d-1 with k = d - n (the halving falls on an even factor: products only)
 * Range:     u8 n <= 50, u16 n <= 129, u32 n <= 368, u64 n <= 1064,
 *            u128 n <= 1275, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, d = 2;
    while ((d - 1) * d / 2 < N) d++;
    uint64_t off = N - (d - 2) * (d - 1) / 2 - 1, i = off + 1, k = d - 1 - off;
    seq_t v = 1;
    if (i & 1) { for (uint64_t e = 0; e < (i + 1) / 2; e++) v *= (seq_t)k; return v; }
    uint64_t m = i / 2;
    if (k & 1) { for (uint64_t e = 0; e < m; e++) v *= (seq_t)k; return v * (seq_t)((k + 1) / 2); }
    v = (seq_t)(k / 2);                                   /* k even: k^m (k+1)/2 = (k/2) k^(m-1) (k+1) */
    for (uint64_t e = 1; e < m; e++) v *= (seq_t)k;
    return v * (seq_t)(k + 1);
}
