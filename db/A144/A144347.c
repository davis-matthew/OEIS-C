/*
 * A144347  Second column (m=2) of triangle S2p(-4) = A011801.
 * https://oeis.org/A144347
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = T(n+2,2), where T(1,1) = 1, T(r+1,m) = (5*r - m)*T(r,m) +
 *            T(r,m-1), T(r,0) = 0, T(r,m) = 0 for r < m (A011801)
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 6, u64 n <= 12, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t c1 = 1; /* T(r,1) */
    seq_t c2 = 0; /* T(r,2) */
    for (idx_t r = 1; r <= n + 1; ++r) {
        seq_t rr = (seq_t)r;
        seq_t nc2 = (5 * rr - 2) * c2 + c1;
        seq_t nc1 = (5 * rr - 1) * c1;
        c1 = nc1;
        c2 = nc2;
    }
    return c2;
}
