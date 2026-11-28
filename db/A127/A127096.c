/*
 * A127096  Triangle T(n,m) = A000012*A127094 read by rows.
 * https://oeis.org/A127096
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, tabl
 * Formula:   T(r,m) = Sum_{d | (m-1), d <= r-m+1} d for m>1; T(r,1) =
 *            r*(r+1)/2 (row r, column m)
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t r = 1;
    idx_t rem = n;
    while (rem > r) {
        rem -= r;
        ++r;
    }
    idx_t m = rem;
    if (m == 1) {
        return (seq_t)r * ((seq_t)r + 1) / 2;
    }
    idx_t L = r - m + 1;
    idx_t M = m - 1;
    seq_t s = 0;
    idx_t lim = (L < M) ? L : M;
    for (idx_t d = 1; d <= lim; ++d) {
        if (M % d == 0)
            s += (seq_t)d;
    }
    return s;
}
