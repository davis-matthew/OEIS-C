/*
 * A134392  A077028 * A000012, that is Rascal's triangle (as matrix)
 *          multiplied by a lower triangular matrix of ones (main diagonal of
 *          ones included).
 * https://oeis.org/A134392
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,j) = Sum_{k=j..n-1} (k*(n-1-k)+1), 0<=j<=n-1 (Rascal row
 *            n-1, partial sums from the right); a(n) = T(r+1, j) with
 *            r(r+1)/2 <= n-1 < (r+1)(r+2)/2, j = n-1-r(r+1)/2
 * Range:     u8 n <= 66, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t m = n - 1;
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= m) r++;
    idx_t j = m - r * (r + 1) / 2;
    seq_t s = 0;
    for (idx_t k = j; k <= r; k++) {
        s += (seq_t)k * (seq_t)(r - k) + 1;
    }
    return s;
}
