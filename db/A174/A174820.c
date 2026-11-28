/*
 * A174820  Triangle T(n,k) read by rows. T(n,k) =
 *          A174557(n,k)-A174557(n-1,k).
 * https://oeis.org/A174820
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(r,k) = B(r,k) - B(r-1,k), where B(r,k) = -floor(r/k) for k<r,
 *            B(r,r) = 1, B(r,k) = 0 for k>r (A174557); a(n) = T(r,k) with r
 *            the smallest integer such that r(r+1)/2 >= n and k = n -
 *            r(r-1)/2
 * Range:     i8 n <= 88, i16 n <= 88, i32 n <= 88, i64 n <= 88, i128 n <= 88,
 *            big any n
 * Validated: partial, pass, 88 terms through n = 88 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A174820_b(idx_t r, idx_t k) {
    if (k > r || r == 0) return 0;
    if (k == r) return 1;
    return -(seq_t)(r / k);
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    idx_t low = 1, high = n;
    while (low < high) {
        idx_t mid = low + ((high - low) >> 1);
        __uint128_t t = (__uint128_t)mid * (mid + 1) / 2;
        if (t >= (__uint128_t)n) high = mid;
        else low = mid + 1;
    }
    idx_t r = low;
    __uint128_t prev = (__uint128_t)(r - 1) * r / 2;
    idx_t k = n - (idx_t)prev;
    return A174820_b(r, k) - A174820_b(r - 1, k);
}
