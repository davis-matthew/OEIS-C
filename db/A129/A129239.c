/*
 * A129239  Triangle read by rows: A054521 * A129234 as infinite lower
 *          triangular matrices.
 * https://oeis.org/A129239
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=k..n, k|j, gcd(n,j)=1} (j/k + k - 1), i.e.
 *            A054521 * A129234 as lower triangular matrices, read by rows
 * Range:     u8 n <= 91, u16 n <= 91, u32 n <= 91, u64 n <= 91, u128 n <= 91,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 91 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A129239_gcd_idx(idx_t x, idx_t y)
{
    while (y != 0) {
        idx_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    /* locate row r with (r-1)r/2 < n <= r(r+1)/2 */
    idx_t r = 1;
    while (r * (r + 1) / 2 < n) r++;
    idx_t k = n - (r - 1) * r / 2;

    seq_t sum = 0;
    for (idx_t j = k; j <= r; j += k) {
        if (A129239_gcd_idx(r, j) == 1) {
            sum += (seq_t)(j / k) + (seq_t)k - 1;
        }
    }
    return sum;
}
