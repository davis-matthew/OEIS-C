/*
 * A191777  Positions of 1 in A020903; complement of A020904.
 * https://oeis.org/A191777
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A020903(k) = 1, where A020903(k) is the
 *            limit of iterating f(m) = A002260(m+1) from k (search/scan,
 *            cached)
 * Range:     u8 n <= 64, u16 n <= 64, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 64 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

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

static idx_t A020903_a(idx_t n)
{
    if (n <= 2)
        return n;
    idx_t cur = n;
    while (cur > 2)
        cur = A020903_f_idx(cur);
    return cur;
}

static idx_t *A191777_pos = NULL;
static idx_t A191777_cnt = 0;
static idx_t A191777_cap = 0;
static idx_t A191777_next = 1;

seq_t a(idx_t n)
{
    while (A191777_cnt < n)
    {
        idx_t k = A191777_next++;
        if (A020903_a(k) == 1)
        {
            if (A191777_cnt == A191777_cap)
            {
                idx_t nc = A191777_cap ? A191777_cap * 2 : 1024;
                idx_t *p = (idx_t *)realloc(A191777_pos, (size_t)nc * sizeof(idx_t));
                if (!p)
                    return (seq_t)0;
                A191777_pos = p;
                A191777_cap = nc;
            }
            A191777_pos[A191777_cnt++] = k;
        }
    }
    return (seq_t)A191777_pos[n - 1];
}
