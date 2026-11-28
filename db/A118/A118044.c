/*
 * A118044  Row sums of triangle A118040, which is the matrix square of
 *          triangle A118032; also equals a bisection of A118037, which is the
 *          antidiagonal sums of A118032.
 * https://oeis.org/A118044
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(2n-k,k), where T = A118032 (T^2 = A118040
 *            has [T^2](n,k) = T(2n-k,k))
 * Range:     u8 n <= 4, u16 n <= 9, u32 n <= 23, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A118044_tri = NULL;
static idx_t A118044_rows = 0;

static idx_t A118044_rs(idx_t r)
{
    return r * (r + 1) / 2;
}

static void A118044_ensure(idx_t r)
{
    if (r < A118044_rows)
        return;
    idx_t new_len = (r + 1) * (r + 2) / 2;
    seq_t *nt = mem_resize(seq_t, A118044_tri, new_len);
    if (!nt)
        _Exit(1);
    A118044_tri = nt;
    for (idx_t i = A118044_rows; i <= r; ++i)
    {
        idx_t is = A118044_rs(i);
        for (idx_t k = 0; k <= i; ++k)
        {
            idx_t pos = is + k;
            if (k == i)
                A118044_tri[pos] = (seq_t)1;
            else if (k == i - 1)
                A118044_tri[pos] = (seq_t)i;
            else
            {
                seq_t sum = (seq_t)0;
                if (((i - k) & 1) == 0)
                {
                    idx_t p = (i + k) >> 1;
                    idx_t ps = A118044_rs(p);
                    for (idx_t j = k; j <= p; ++j)
                        sum += A118044_tri[ps + j] * A118044_tri[A118044_rs(j) + k];
                }
                else
                {
                    idx_t p = (i + k - 1) >> 1;
                    idx_t ps = A118044_rs(p);
                    for (idx_t j = k; j <= p; ++j)
                        sum += A118044_tri[ps + j] * A118044_tri[A118044_rs(j + 1) + k];
                }
                A118044_tri[pos] = sum;
            }
        }
    }
    A118044_rows = r + 1;
}

seq_t a(idx_t n)
{
    A118044_ensure(2 * n);
    seq_t s = (seq_t)0;
    for (idx_t k = 0; k <= n; ++k)
        s += A118044_tri[A118044_rs(2 * n - k) + k];
    return s;
}
