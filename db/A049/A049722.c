/*
 * A049722  a(n)=T(n,3), array T as in A048149.
 * https://oeis.org/A049722
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,3) = number of (h,k), h,k >= 0, with h^2+k^2 <= n^2+9
 *            (lattice points in a quarter disc)
 * Range:     u8 n <= 17, u16 n <= 45, u32 n <= 45, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 45 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A049722_isqrt(idx_t m)
{
    if (m <= 1) return m;
    idx_t x = m;
    idx_t y = x / 2 + 1;
    while (y < x) {
        x = y;
        y = (x + m / x) / 2;
    }
    return x;
}

seq_t a(idx_t n)
{
    idx_t R2 = n * n + 9;
    idx_t hmax = A049722_isqrt(R2);
    idx_t k = hmax;
    seq_t count = 0;
    for (idx_t h = 0; h <= hmax; ++h) {
        idx_t rem = R2 - h * h;
        while (k * k > rem) --k;
        count += (seq_t)(k + 1);
    }
    return count;
}
