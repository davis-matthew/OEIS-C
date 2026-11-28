/*
 * A020904  Positions of 2 in A020903; complement of A191777.
 * https://oeis.org/A020904
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 2 in A020903, where A020903(k) is
 *            the limit of iterating f(m)=A002260(m+1) from k; found by
 *            scanning k upward and counting 2's
 * Range:     u8 n <= 60, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static inline idx_t A020903_f_idx(idx_t n)
{
    if (n <= 2)
        return n;
    idx_t m = n + 1;
    idx_t lo = 1, hi = m;
    while (lo < hi)
    {
        idx_t mid = lo + ((hi - lo) >> 1);
        unsigned __int128 tri = (unsigned __int128)mid * (mid + 1) / 2;
        if (tri >= m)
            hi = mid;
        else
            lo = mid + 1;
    }
    idx_t k = lo;
    unsigned __int128 pre128 = (unsigned __int128)k * (k - 1) / 2;
    idx_t pre = (idx_t)pre128;
    return m - pre;
}

static int A020903_is2(idx_t n)
{
    idx_t cur = n;
    while (cur > 2)
        cur = A020903_f_idx(cur);
    return cur == 2;
}

seq_t a(idx_t n)
{
    static idx_t cache_n = 0, cache_k = 0;
    idx_t cnt = 0, k = 0;
    if (cache_n != 0 && cache_n <= n)
    {
        cnt = cache_n;
        k = cache_k;
    }
    while (cnt < n)
    {
        k++;
        if (A020903_is2(k))
            cnt++;
    }
    cache_n = cnt;
    cache_k = k;
    return (seq_t)k;
}
