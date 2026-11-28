/*
 * A127626  Triangle T(n,k) = A018804(k) if k|n, else T(n,k)=0.
 * https://oeis.org/A127626
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   T(n,k) = A018804(k) if k|n else 0, read by rows; A018804(k) =
 *            Sum_{j=1..k} gcd(j,k); a(m) = T(n,k) with k = m - n(n-1)/2
 * Range:     u8 n <= 1595, u16 n <= 7875, u32 n <= 7875, u64 n <= 7875,
 *            u128 n <= 7875, big any n
 * Validated: full, pass, 7875 terms through n = 7875 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static idx_t A127626_gcd(idx_t x, idx_t y)
{
    while (y) { idx_t t = x % y; x = y; y = t; }
    return x;
}

seq_t a(idx_t m)
{
    /* find row n: smallest n with n(n+1)/2 >= m */
    idx_t lo = 1, hi = 1;
    while (hi * (hi + 1) / 2 < m) hi *= 2;
    while (lo < hi)
    {
        idx_t mid = lo + (hi - lo) / 2;
        if (mid * (mid + 1) / 2 >= m) hi = mid; else lo = mid + 1;
    }
    idx_t n = lo;
    idx_t k = m - n * (n - 1) / 2;
    if (n % k != 0) return (seq_t)0;
    seq_t sum = 0;
    for (idx_t j = 1; j <= k; ++j)
        sum += (seq_t)A127626_gcd(j, k);
    return sum;
}
