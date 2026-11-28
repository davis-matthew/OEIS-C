/*
 * A049713  a(n) = Sum_{i=0..2n} (-1)^i * T(i,2n-i), array T as in A048149.
 * https://oeis.org/A049713
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..2n} (-1)^i * T(i,2n-i), T(i,j) = #{(h,k):
 *            h,k>=0, h^2+k^2 <= i^2+j^2} (A048149)
 * Range:     u8 n <= 8, u16 n <= 41, u32 n <= 41, u64 n <= 41, u128 n <= 41,
 *            big any n
 * Validated: partial, pass, 42 terms through n = 41 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static idx_t A049713_isqrt(idx_t n)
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

static seq_t A049713_T(idx_t i, idx_t j)
{
    idx_t R2 = i * i + j * j;
    idx_t hmax = A049713_isqrt(R2);
    idx_t kmax = hmax;
    seq_t count = 0;
    for (idx_t h = 0; h <= hmax; ++h) {
        idx_t rem = R2 - h * h;
        while (kmax * kmax > rem)
            --kmax;
        count += (seq_t)(kmax + 1);
    }
    return count;
}

seq_t a(idx_t n)
{
    seq_t pos = 0, neg = 0;
    idx_t m = 2 * n;
    for (idx_t i = 0; i <= m; ++i) {
        seq_t t = A049713_T(i, m - i);
        if (i & 1)
            neg += t;
        else
            pos += t;
    }
    return pos - neg;
}
