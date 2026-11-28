/*
 * A141540  Duplicate of A132046.
 * https://oeis.org/A141540
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A132046(n-1); T(r,0)=T(r,r)=1, T(r,k)=2*binomial(r,k) for
 *            0<k<r, read by rows, n-1 = r(r+1)/2 + k
 * Range:     i8 n <= 40, i16 n <= 66, i32 n <= 66, i64 n <= 66, i128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A141540_binom(idx_t r, idx_t k)
{
    if (k > r - k) k = r - k;
    seq_t res = (seq_t)1;
    for (idx_t i = 1; i <= k; ++i) {
        res = res * (seq_t)(r - k + i) / (seq_t)i;
    }
    return res;
}

seq_t a(idx_t n)
{
    idx_t m = n - 1;
    idx_t r = 0;
    while (m > r) {
        m -= r + 1;
        r++;
    }
    if (m == 0 || m == r) return (seq_t)1;
    return (seq_t)2 * A141540_binom(r, m);
}
