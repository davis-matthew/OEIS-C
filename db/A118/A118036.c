/*
 * A118036  Row sums of triangle A118032, where the matrix square of A118032
 *          forms a diagonal bisection of A118032.
 * https://oeis.org/A118036
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k), where T = A118032 with T(n,n)=1,
 *            T(n+1,n)=n+1, T(m,k) = Sum_{j=k..p} T(p,j)*T(j,k) for p=(m+k)/2
 *            when m-k is even, T(m,k) = Sum_{j=k..p} T(p,j)*T(j+1,k) for
 *            p=(m+k-1)/2 when m-k is odd
 * Range:     u8 n <= 7, u16 n <= 16, u32 n <= 32, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 32 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static inline idx_t A118036_row_start(idx_t r)
{
    return r * (r + 1) / 2;
}

static seq_t *A118036_tri = NULL;
static idx_t A118036_rows = 0;

static void A118036_ensure(idx_t r)
{
    if (r < A118036_rows)
        return;
    idx_t new_len = (r + 1) * (r + 2) / 2;
    seq_t *nt = mem_resize(seq_t, A118036_tri, new_len);
    if (!nt)
        _Exit(1);
    A118036_tri = nt;
    for (idx_t i = A118036_rows; i <= r; ++i)
    {
        idx_t is = A118036_row_start(i);
        for (idx_t k = 0; k <= i; ++k)
        {
            idx_t pos = is + k;
            if (k == i)
                A118036_tri[pos] = (seq_t)1;
            else if (k + 1 == i)
                A118036_tri[pos] = (seq_t)i;
            else
            {
                seq_t sum = (seq_t)0;
                if (((i - k) & 1) == 0)
                {
                    idx_t p = (i + k) >> 1;
                    idx_t ps = A118036_row_start(p);
                    for (idx_t j = k; j <= p; ++j)
                        sum += A118036_tri[ps + j] * A118036_tri[A118036_row_start(j) + k];
                }
                else
                {
                    idx_t p = (i + k - 1) >> 1;
                    idx_t ps = A118036_row_start(p);
                    for (idx_t j = k; j <= p; ++j)
                        sum += A118036_tri[ps + j] * A118036_tri[A118036_row_start(j + 1) + k];
                }
                A118036_tri[pos] = sum;
            }
        }
    }
    A118036_rows = r + 1;
}

seq_t a(idx_t n)
{
    A118036_ensure(n);
    idx_t s = A118036_row_start(n);
    seq_t total = (seq_t)0;
    for (idx_t k = 0; k <= n; ++k)
        total += A118036_tri[s + k];
    return total;
}
