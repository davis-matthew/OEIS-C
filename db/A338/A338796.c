/*
 * A338796  Triangle T read by rows: T(n, k) is the k-th row sum of the
 *          symmetric Toeplitz matrix M(n) whose first row consists of a
 *          single zero followed by successive positive integers repeated
 *          (A004526).
 * https://oeis.org/A338796
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = floor(k^2/4) + floor((n-k+1)^2/4), read by rows,
 *            1<=k<=n; a(m) is the m-th entry of the flattened triangle
 * Range:     u8 n <= 78, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static seq_t A338796_q(idx_t x) {
    seq_t s = (seq_t)x;
    return (s * s) / 4;
}

seq_t a(idx_t m) {
    /* find row r: largest r with r(r-1)/2 < m */
    idx_t r = (idx_t)sqrt(2.0 * (double)m);
    if (r < 1) r = 1;
    while (r > 1 && r * (r - 1) / 2 >= m) r--;
    while ((r + 1) * r / 2 < m) r++;
    idx_t k = m - r * (r - 1) / 2;
    return A338796_q(k) + A338796_q(r - k + 1);
}
