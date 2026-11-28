/*
 * A118038  Central terms of triangle A118032, where the matrix square of
 *          A118032 forms a diagonal bisection of A118032.
 * https://oeis.org/A118038
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n), T = A118032 (T(n,n)=1, T(n+1,n)=n+1; for m-k
 *            even, p=(m+k)/2: T(m,k)=Sum_{j=k..p} T(p,j)*T(j,k); for m-k odd,
 *            p=(m+k-1)/2: T(m,k)=Sum_{j=k..p} T(p,j)*T(j+1,k))
 * Range:     u8 n <= 5, u16 n <= 10, u32 n <= 26, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 29 terms through n = 28 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static idx_t A118038_rs(idx_t r)
{
    return r * (r + 1) / 2;
}

static seq_t *A118038_tri = NULL;
static idx_t A118038_rows = 0;

static void A118038_ensure(idx_t r)
{
    if (r < A118038_rows)
        return;
    idx_t new_len = (r + 1) * (r + 2) / 2;
    seq_t *nt = mem_resize(seq_t, A118038_tri, new_len);
    if (!nt)
        _Exit(1);
    A118038_tri = nt;
    for (idx_t i = A118038_rows; i <= r; ++i)
    {
        idx_t is = A118038_rs(i);
        for (idx_t k = 0; k <= i; ++k)
        {
            seq_t v;
            if (k == i)
                v = (seq_t)1;
            else if (k + 1 == i)
                v = (seq_t)i;
            else
            {
                v = (seq_t)0;
                if (((i - k) & 1) == 0)
                {
                    idx_t p = (i + k) >> 1;
                    idx_t ps = A118038_rs(p);
                    for (idx_t j = k; j <= p; ++j)
                        v += A118038_tri[ps + j] * A118038_tri[A118038_rs(j) + k];
                }
                else
                {
                    idx_t p = (i + k - 1) >> 1;
                    idx_t ps = A118038_rs(p);
                    for (idx_t j = k; j <= p; ++j)
                        v += A118038_tri[ps + j] * A118038_tri[A118038_rs(j + 1) + k];
                }
            }
            A118038_tri[is + k] = v;
        }
    }
    A118038_rows = r + 1;
}

seq_t a(idx_t n)
{
    A118038_ensure(2 * n);
    return A118038_tri[A118038_rs(2 * n) + n];
}
