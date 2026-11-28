/*
 * A124039  Triangle read by rows: T(n, k) = (-1)^floor((n+k+2)/2)*(2 -
 *          (-1)^(n+k))*A046854(n-1, k-1) with T(1, 1) = 3.
 * https://oeis.org/A124039
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) =
 *            (-1)^floor((n+k+2)/2)*(2-(-1)^(n+k))*binomial(floor((n+k-2)/2),k-1)
 *            + 2*[n=1], read by rows, n>=k>=1
 * Range:     i8 n <= 83, i16 n <= 309, i32 n <= 1008, i64 n <= 1275,
 *            i128 n <= 1275, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A124039_binom(idx_t m, idx_t k)
{
    if (k > m) return (seq_t)0;
    if (k > m - k) k = m - k;
    seq_t r = 1;
    for (idx_t i = 0; i < k; ++i) {
        r = r * (seq_t)(m - i) / (seq_t)(i + 1);
    }
    return r;
}

seq_t a(idx_t n)
{
    idx_t row = 0;
    while (row * (row + 1) / 2 < n) ++row;
    idx_t col = n - (row - 1) * row / 2;   /* 1..row */
    idx_t s = row + col;
    seq_t v = A124039_binom((s - 2) / 2, col - 1);
    if (s & 1) v = v * 3;
    if (((s + 2) / 2) & 1) v = -v;
    if (row == 1) v = v + 2;
    return v;
}
