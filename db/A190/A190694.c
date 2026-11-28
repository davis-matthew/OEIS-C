/*
 * A190694  Positions of 0 in A190693.
 * https://oeis.org/A190694
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with floor(4*k*sqrt(3)) - 4*floor(k*sqrt(3))
 *            = 0 (A190693(k)=0); found by search with a cache
 * Range:     u8 none, u16 n <= 9, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static seq_t A190694_isqrt(seq_t x, seq_t hi0)
{
    /* floor sqrt of x, known to be <= hi0 */
    seq_t lo = 0, hi = hi0 + 1;
    while (hi - lo > 1)
    {
        seq_t mid = lo + (hi - lo) / 2;
        if (mid * mid <= x)
            lo = mid;
        else
            hi = mid;
    }
    return lo;
}

static idx_t *A190694_tab = 0;
static size_t A190694_cnt = 0, A190694_cap = 0;
static idx_t A190694_next = 1;

seq_t a(idx_t n)
{
    while (A190694_cnt < (size_t)n)
    {
        idx_t k = A190694_next++;
        seq_t sk = (seq_t)k;
        seq_t sq = sk * sk;
        seq_t u1 = A190694_isqrt(sq * (seq_t)3, sk * (seq_t)2);
        seq_t u2 = A190694_isqrt(sq * (seq_t)48, sk * (seq_t)7);
        if (u2 == u1 * (seq_t)4)
        {
            if (A190694_cnt == A190694_cap)
            {
                A190694_cap = A190694_cap ? A190694_cap * 2 : 1024;
                A190694_tab = (idx_t *)realloc(A190694_tab, A190694_cap * sizeof(idx_t));
            }
            A190694_tab[A190694_cnt++] = k;
        }
    }
    return (seq_t)A190694_tab[n - 1];
}
