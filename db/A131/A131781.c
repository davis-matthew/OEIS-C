/*
 * A131781  2*A046854 - A000012 (signed by columns + - + -, ...).
 * https://oeis.org/A131781
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = T(r,k) = 2*binomial(floor((r+k-2)/2), k-1) - (-1)^(r+k),
 *            for row r >= 1, column 1 <= k <= r, read by rows (i.e. 2*A046854
 *            - 1 with column signs + - + -)
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static seq_t A131781_binom(idx_t m, idx_t j)
{
    if (j > m) return (seq_t)0;
    if (j > m - j) j = m - j;
    seq_t res = 1;
    for (idx_t i = 1; i <= j; ++i) {
        res = res * (seq_t)(m - j + i);
        res = res / (seq_t)i;
    }
    return res;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    /* row r: smallest r with r(r+1)/2 >= n */
    idx_t r = 1;
    idx_t tri = 1;
    while (tri < n) {
        ++r;
        tri += r;
    }
    idx_t k = n - (tri - r);          /* column, 1-based */

    idx_t m = (r - 1 + k - 1) / 2;    /* floor((r'+c)/2) with r'=r-1, c=k-1 */
    seq_t val = A131781_binom(m, k - 1) * 2;

    if ((r + k) & 1)
        val += 1;
    else
        val -= 1;
    return val;
}
