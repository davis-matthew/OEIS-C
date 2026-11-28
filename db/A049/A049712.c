/*
 * A049712  a(n) = Sum_{i=0..n} T(i,n-i), array T as in A048149.
 * https://oeis.org/A049712
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} T(i,n-i), T(i,j) = #{(h,k): h,k>=0, h^2+k^2
 *            <= i^2+j^2} (direct lattice point count)
 * Range:     u8 n <= 6, u16 n <= 37, u32 n <= 37, u64 n <= 37, u128 n <= 37,
 *            big any n
 * Validated: partial, pass, 38 terms through n = 37 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static idx_t A049712_isqrt(idx_t n)
{
    if (n <= 1)
        return n;
    idx_t x = n;
    idx_t y = (x + 1) >> 1;
    while (y < x) {
        x = y;
        y = (x + n / x) >> 1;
    }
    return x;
}

static idx_t A049712_count(idx_t R2)
{
    idx_t hmax = A049712_isqrt(R2);
    idx_t k = hmax;
    idx_t count = 0;
    for (idx_t h = 0; h <= hmax; ++h) {
        idx_t rem = R2 - h * h;
        while (k * k > rem)
            --k;
        count += k + 1;
    }
    return count;
}

seq_t a(idx_t n)
{
    seq_t total = 0;
    for (idx_t i = 0; i <= n; ++i) {
        idx_t j = n - i;
        idx_t R2 = i * i + j * j;
        total += (seq_t)A049712_count(R2);
    }
    return total;
}
