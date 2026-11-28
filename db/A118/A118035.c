/*
 * A118035  Column 2 of triangle A118032, where column 2 of the matrix square
 *          of A118032 forms a bisection of this sequence.
 * https://oeis.org/A118035
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n+2,2) where T is triangle A118032: T(n,n)=1,
 *            T(n+1,n)=n+1, for m-k even, p=(m+k)/2: T(m,k)=Sum_{j=k..p}
 *            T(p,j)*T(j,k); for m-k odd, p=(m+k-1)/2: T(m,k)=Sum_{j=k..p}
 *            T(p,j)*T(j+1,k)
 * Range:     u8 n <= 7, u16 n <= 18, u32 n <= 34, u64 n <= 34, u128 n <= 34,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 34 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A118035_tri = NULL;
static idx_t A118035_rows = 0;

static idx_t A118035_rs(idx_t r)
{
    return r * (r + 1) / 2;
}

static void A118035_ensure(idx_t r)
{
    if (r < A118035_rows)
        return;
    idx_t new_len = (r + 1) * (r + 2) / 2;
    seq_t *nt = mem_resize(seq_t, A118035_tri, new_len);
    if (!nt)
        _Exit(1);
    A118035_tri = nt;
    for (idx_t i = A118035_rows; i <= r; ++i) {
        idx_t is = A118035_rs(i);
        for (idx_t k = 0; k <= i; ++k) {
            idx_t pos = is + k;
            if (k == i) {
                A118035_tri[pos] = (seq_t)1;
            } else if (k + 1 == i) {
                A118035_tri[pos] = (seq_t)i;
            } else {
                seq_t sum = (seq_t)0;
                if (((i - k) & 1) == 0) {
                    idx_t p = (i + k) >> 1;
                    idx_t ps = A118035_rs(p);
                    for (idx_t j = k; j <= p; ++j)
                        sum += A118035_tri[ps + j] * A118035_tri[A118035_rs(j) + k];
                } else {
                    idx_t p = (i + k - 1) >> 1;
                    idx_t ps = A118035_rs(p);
                    for (idx_t j = k; j <= p; ++j)
                        sum += A118035_tri[ps + j] * A118035_tri[A118035_rs(j + 1) + k];
                }
                A118035_tri[pos] = sum;
            }
        }
    }
    A118035_rows = r + 1;
}

seq_t a(idx_t n)
{
    idx_t M = n + 2;
    idx_t R = (n + 5) / 2 + 1;
    if (R > M)
        R = M;
    A118035_ensure(R);
    if (M <= R)
        return A118035_tri[A118035_rs(M) + 2];

    seq_t *col = mem_new(seq_t, M + 1);
    if (!col)
        _Exit(1);
    for (idx_t m = 2; m <= M; ++m) {
        if (m <= R) {
            col[m] = A118035_tri[A118035_rs(m) + 2];
        } else {
            seq_t sum = (seq_t)0;
            if (((m - 2) & 1) == 0) {
                idx_t p = (m + 2) >> 1;
                idx_t ps = A118035_rs(p);
                for (idx_t j = 2; j <= p; ++j)
                    sum += A118035_tri[ps + j] * col[j];
            } else {
                idx_t p = (m + 1) >> 1;
                idx_t ps = A118035_rs(p);
                for (idx_t j = 2; j <= p; ++j)
                    sum += A118035_tri[ps + j] * col[j + 1];
            }
            col[m] = sum;
        }
    }
    seq_t res = col[M];
    mem_free(col);
    return res;
}
