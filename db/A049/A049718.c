/*
 * A049718  a(n)=T(n,n+2), array T as in A048149.
 * https://oeis.org/A049718
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n+2) = #{(h,k): h,k>=0, h^2+k^2 <= n^2+(n+2)^2} (T as
 *            in A048149)
 * Range:     u8 n <= 11, u16 n <= 42, u32 n <= 42, u64 n <= 42, u128 n <= 42,
 *            big any n
 * Validated: partial, pass, 43 terms through n = 42 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static idx_t A049718_isqrt(idx_t n)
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

seq_t a(idx_t n)
{
    idx_t R2 = n * n + (n + 2) * (n + 2);
    idx_t hmax = A049718_isqrt(R2);
    idx_t k = hmax;
    seq_t count = 0;
    for (idx_t h = 0; h <= hmax; ++h) {
        idx_t rem = R2 - h * h;
        while (k * k > rem)
            --k;
        count += (seq_t)k + 1;
    }
    return count;
}
