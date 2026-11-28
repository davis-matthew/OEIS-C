/*
 * A228812  Triangle read by rows: T(n,k), n>=1, k>=1, in which row n lists m
 *          terms, where m = A055086(n). If k divides n and k < n^(1/2) then
 *          T(n,k) = k and T(n,m-k+1) = n/T(n,k). Also, if k^2 = n then T(n,k)
 *          = k. Other terms are zeros.
 * https://oeis.org/A228812
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   flattened triangle; row n has m = A055086(n) =
 *            floor(sqrt(4n+1))-1 terms; T(n,k)=k if k|n and k^2<=n,
 *            T(n,m-k+1)=n/T(n,k) if k|n and k^2<n, else 0
 * Range:     u8 n <= 83, u16 n <= 83, u32 n <= 83, u64 n <= 83, u128 n <= 83,
 *            big any n
 * Validated: partial, pass, 83 terms through n = 83 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A228812_isqrt(idx_t x)
{
    idx_t lo = 0, hi = 4294967296ULL;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo + 1) / 2;
        if (mid * mid <= x)
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo;
}

seq_t a(idx_t n)
{
    idx_t pos = n;
    idx_t r = 1;
    idx_t m;
    for (;;) {
        m = A228812_isqrt(4 * r + 1) - 1;
        if (pos <= m)
            break;
        pos -= m;
        r++;
    }
    idx_t k = pos;
    if (k * k <= r && r % k == 0)
        return (seq_t)k;
    idx_t j = m - k + 1;
    if (j * j < r && r % j == 0)
        return (seq_t)(r / j);
    return (seq_t)0;
}
