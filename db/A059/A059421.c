/*
 * A059421  A diagonal of A059419.
 * https://oeis.org/A059421
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = T(n+4,n), where T(r,k) = r!/k! [x^r] tan(x)^k (A059419
 *            with zeros kept). T(r+1,k) = T(r,k-1) + k(k+1)T(r,k+1), T(r,r) =
 *            1. With d2(r) = T(r,r-2) and d4(r) = T(r,r-4): d2(r) = d2(r-1) +
 *            (r-2)(r-1), d2(2) = 0; d4(r) = d4(r-1) + (r-4)(r-3)*d2(r-1),
 *            d4(4) = 0. a(n) = d4(n+4)
 * Range:     u8 n <= 2, u16 n <= 8, u32 n <= 28, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 28 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t d2 = 0, d4 = 0;
    idx_t last = n + 4;
    for (idx_t r = 3; r <= last; ++r) {
        if (r >= 5) {
            d4 += ((seq_t)r - 4) * ((seq_t)r - 3) * d2;
        }
        d2 += ((seq_t)r - 2) * ((seq_t)r - 1);
    }
    return d4;
}
