/*
 * A193962  Mirror of the triangle A193961.
 * https://oeis.org/A193962
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = w(i, i-j) where n = i*(i+1)/2 + j, 0<=j<=i, and w(i,j) =
 *            Sum_{k=1..min(i,j+1)} (i-k+1)^2*(j+2-k)^2 for i>0, w(0,0)=1
 *            (A193961, rows reversed)
 * Range:     u8 n <= 9, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A193962_row_index(idx_t n) {
    idx_t lo = 0, hi = 1;
    while (((unsigned __int128)hi * (hi + 1)) / 2 <= n) {
        hi <<= 1;
    }
    while (lo < hi) {
        idx_t mid = lo + (hi - lo + 1) / 2;
        if (((unsigned __int128)mid * (mid + 1)) / 2 <= n) {
            lo = mid;
        } else {
            hi = mid - 1;
        }
    }
    return lo;
}

seq_t a(idx_t n) {
    idx_t i = A193962_row_index(n);
    if (i == 0) {
        return (seq_t)1;
    }
    idx_t j = n - (idx_t)(((unsigned __int128)i * (i + 1)) / 2);
    j = i - j; /* mirror */
    idx_t limit = (j + 1 < i) ? (j + 1) : i;
    seq_t sum = 0;
    for (idx_t k = 1; k <= limit; ++k) {
        seq_t x1 = (seq_t)(i - k + 1);
        x1 *= x1;
        seq_t x2 = (seq_t)(j + 2 - k);
        x2 *= x2;
        sum += x1 * x2;
    }
    return sum;
}
