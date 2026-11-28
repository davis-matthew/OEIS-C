/*
 * A118034  Column 1 of triangle A118032, where column 1 of the matrix square
 *          of A118032 forms a bisection of this sequence.
 * https://oeis.org/A118034
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n+1,1), where T is triangle A118032: T(m,m)=1,
 *            T(m+1,m)=m+1, and for m>k+1: if m-k even, p=(m+k)/2,
 *            T(m,k)=Sum_{j=k..p} T(p,j)*T(j,k); if m-k odd, p=(m+k-1)/2,
 *            T(m,k)=Sum_{j=k..p} T(p,j)*T(j+1,k)
 * Range:     u8 n <= 9, u16 n <= 20, u32 n <= 35, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 35 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A118034_tri = NULL;
static idx_t A118034_rows = 0;

static idx_t A118034_rs(idx_t r)
{
    return r * (r + 1) / 2;
}

static void A118034_ensure(idx_t r)
{
    if (r < A118034_rows)
        return;
    idx_t new_len = (r + 1) * (r + 2) / 2;
    seq_t *nt = mem_resize(seq_t, A118034_tri, new_len);
    if (!nt)
        _Exit(1);
    A118034_tri = nt;
    for (idx_t i = A118034_rows; i <= r; ++i) {
        idx_t is = A118034_rs(i);
        for (idx_t k = 0; k <= i; ++k) {
            idx_t pos = is + k;
            if (k == i) {
                A118034_tri[pos] = (seq_t)1;
            } else if (k + 1 == i) {
                A118034_tri[pos] = (seq_t)i;
            } else {
                seq_t sum = (seq_t)0;
                if (((i - k) & 1) == 0) {
                    idx_t p = (i + k) >> 1;
                    idx_t ps = A118034_rs(p);
                    for (idx_t j = k; j <= p; ++j)
                        sum += A118034_tri[ps + j] * A118034_tri[A118034_rs(j) + k];
                } else {
                    idx_t p = (i + k - 1) >> 1;
                    idx_t ps = A118034_rs(p);
                    for (idx_t j = k; j <= p; ++j)
                        sum += A118034_tri[ps + j] * A118034_tri[A118034_rs(j + 1) + k];
                }
                A118034_tri[pos] = sum;
            }
        }
    }
    A118034_rows = r + 1;
}

seq_t a(idx_t n)
{
    A118034_ensure(n + 1);
    return A118034_tri[A118034_rs(n + 1) + 1];
}
