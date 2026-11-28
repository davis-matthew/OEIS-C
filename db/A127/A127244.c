/*
 * A127244  A Thue-Morse signed falling factorial triangle.
 * https://oeis.org/A127244
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, tabl, sign
 * Formula:   T(n,k) = (-1)^(n-k) * Product_{j=0..n-k-1} A010060(n-j), read by
 *            rows; a(n) = T(r,k) with r(r+1)/2 <= n < (r+1)(r+2)/2, k = n -
 *            r(r+1)/2
 * Range:     i8 n <= 90, i16 n <= 90, i32 n <= 90, i64 n <= 90, i128 n <= 90,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A010060_t(idx_t x)
{
    int res = 0;
    while (x) {
        res ^= 1;
        x &= x - 1;
    }
    return res;
}

seq_t a(idx_t n)
{
    idx_t r = (idx_t)((__builtin_sqrt((double)(8.0 * (double)n + 1.0)) - 1.0) / 2.0);
    while (r * (r + 1) / 2 > n) r--;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;
    idx_t m;
    for (m = k + 1; m <= r; m++) {
        if (A010060_t(m) == 0) return 0;
    }
    return ((r - k) & 1) ? (seq_t)(-1) : (seq_t)1;
}
