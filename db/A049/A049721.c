/*
 * A049721  a(n)=T(n,2), array T as in A048149.
 * https://oeis.org/A049721
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,2) = number of (h,k), h,k >= 0, with h^2+k^2 <= n^2+4
 *            (lattice-point count, O(n) two-pointer)
 * Range:     u8 n <= 17, u16 n <= 46, u32 n <= 46, u64 n <= 46, u128 n <= 46,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 46 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static idx_t A049721_isqrt(idx_t n)
{
    if (n <= 1)
        return n;
    idx_t x = n;
    idx_t y = (x >> 1) + 1;
    while (y < x) {
        x = y;
        y = (x + n / x) >> 1;
    }
    return x;
}

seq_t a(idx_t n)
{
    idx_t R2 = n * n + 4;
    idx_t hmax = A049721_isqrt(R2);
    idx_t k = hmax;
    seq_t count = 0;
    for (idx_t h = 0; h <= hmax; ++h) {
        idx_t rem = R2 - h * h;
        while (k * k > rem)
            --k;
        count += (seq_t)(k + 1);
    }
    return count;
}
