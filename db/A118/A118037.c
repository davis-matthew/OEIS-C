/*
 * A118037  Antidiagonal sums of triangle A118032, where the row sums of the
 *          matrix square of A118032 forms a bisection of this sequence.
 * https://oeis.org/A118037
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..floor(n/2)} T(n-k,k), where T is triangle
 *            A118032: T(n,n)=1, T(n+1,n)=n+1, T(m,k)=Sum_{j=k..p}
 *            T(p,j)*T(j,k) with p=(m+k)/2 if m-k even, T(m,k)=Sum_{j=k..p}
 *            T(p,j)*T(j+1,k) with p=(m+k-1)/2 if m-k odd
 * Range:     u8 n <= 9, u16 n <= 19, u32 n <= 35, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 35 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static inline idx_t A118037_rs(idx_t r)
{
    return r * (r + 1) / 2;
}

static seq_t *A118037_tri = NULL;
static idx_t A118037_rows = 0;

static void A118037_ensure(idx_t r)
{
    if (r < A118037_rows)
        return;
    idx_t new_len = (r + 1) * (r + 2) / 2;
    seq_t *nt = mem_resize(seq_t, A118037_tri, new_len);
    if (!nt)
        _Exit(1);
    A118037_tri = nt;
    for (idx_t i = A118037_rows; i <= r; ++i)
    {
        idx_t is = A118037_rs(i);
        for (idx_t k = 0; k <= i; ++k)
        {
            idx_t pos = is + k;
            if (k == i)
                A118037_tri[pos] = (seq_t)1;
            else if (k == i - 1)
                A118037_tri[pos] = (seq_t)i;
            else
            {
                seq_t sum = (seq_t)0;
                if (((i - k) & 1) == 0)
                {
                    idx_t p = (i + k) >> 1;
                    idx_t ps = A118037_rs(p);
                    for (idx_t j = k; j <= p; ++j)
                        sum += A118037_tri[ps + j] * A118037_tri[A118037_rs(j) + k];
                }
                else
                {
                    idx_t p = (i + k - 1) >> 1;
                    idx_t ps = A118037_rs(p);
                    for (idx_t j = k; j <= p; ++j)
                        sum += A118037_tri[ps + j] * A118037_tri[A118037_rs(j + 1) + k];
                }
                A118037_tri[pos] = sum;
            }
        }
    }
    A118037_rows = r + 1;
}

seq_t a(idx_t n)
{
    A118037_ensure(n);
    seq_t s = (seq_t)0;
    for (idx_t k = 0; 2 * k <= n; ++k)
        s += A118037_tri[A118037_rs(n - k) + k];
    return s;
}
