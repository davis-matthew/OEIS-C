/*
 * A118033  Column 0 of triangle A118032, where column 0 of the matrix square
 *          of A118032 forms a bisection of this sequence.
 * https://oeis.org/A118033
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,0), where T is the triangle A118032: T(n,n)=1,
 *            T(n+1,n)=n+1, and for n>k+1: T(n,k) = Sum_{j=k..p} T(p,j)*T(j,k)
 *            with p=(n+k)/2 if n-k is even, or T(n,k) = Sum_{j=k..p}
 *            T(p,j)*T(j+1,k) with p=(n+k-1)/2 if n-k is odd
 * Range:     u8 n <= 11, u16 n <= 24, u32 n <= 38, u64 n <= 38, u128 n <= 38,
 *            big any n
 * Validated: partial, pass, 39 terms through n = 38 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static inline idx_t A118033_rs(idx_t r)
{
    return r * (r + 1) / 2;
}

static seq_t *A118033_tri = NULL;
static idx_t  A118033_rows = 0;

static void A118033_ensure(idx_t r)
{
    if (r < A118033_rows)
        return;
    idx_t new_len = (r + 1) * (r + 2) / 2;
    seq_t *nt = mem_resize(seq_t, A118033_tri, new_len);
    if (!nt)
        _Exit(1);
    A118033_tri = nt;

    for (idx_t i = A118033_rows; i <= r; ++i)
    {
        idx_t is = A118033_rs(i);
        for (idx_t k = 0; k <= i; ++k)
        {
            idx_t pos = is + k;
            if (k == i)
                A118033_tri[pos] = (seq_t)1;
            else if (k + 1 == i)
                A118033_tri[pos] = (seq_t)i;
            else
            {
                seq_t sum = (seq_t)0;
                if (((i - k) & 1) == 0)
                {
                    idx_t p = (i + k) >> 1;
                    idx_t ps = A118033_rs(p);
                    for (idx_t j = k; j <= p; ++j)
                        sum += A118033_tri[ps + j] * A118033_tri[A118033_rs(j) + k];
                }
                else
                {
                    idx_t p = (i + k - 1) >> 1;
                    idx_t ps = A118033_rs(p);
                    for (idx_t j = k; j <= p; ++j)
                        sum += A118033_tri[ps + j] * A118033_tri[A118033_rs(j + 1) + k];
                }
                A118033_tri[pos] = sum;
            }
        }
    }
    A118033_rows = r + 1;
}

seq_t a(idx_t n)
{
    if (n < 2)
        return (seq_t)1;
    idx_t p = n >> 1;
    A118033_ensure(p + 1);
    seq_t sum = (seq_t)0;
    idx_t ps = A118033_rs(p);
    if ((n & 1) == 0)
    {
        for (idx_t j = 0; j <= p; ++j)
            sum += A118033_tri[ps + j] * A118033_tri[A118033_rs(j)];
    }
    else
    {
        for (idx_t j = 0; j <= p; ++j)
            sum += A118033_tri[ps + j] * A118033_tri[A118033_rs(j + 1)];
    }
    return sum;
}
