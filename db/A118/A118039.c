/*
 * A118039  n-th central term of triangle A118032 divided by n+1 for n>=0,
 *          where the matrix square of A118032 forms a diagonal bisection of
 *          A118032.
 * https://oeis.org/A118039
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A118038(n)/(n+1) = T(2n,n)/(n+1), where T is triangle
 *            A118032: T(m,m)=1, T(m+1,m)=m+1, and for m>k+1: if (m-k) even,
 *            p=(m+k)/2, T(m,k)=Sum_{j=k..p} T(p,j)*T(j,k); if (m-k) odd,
 *            p=(m+k-1)/2, T(m,k)=Sum_{j=k..p} T(p,j)*T(j+1,k)
 * Range:     u8 n <= 5, u16 n <= 10, u32 n <= 26, u64 n <= 31, u128 n <= 31,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 31 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static inline idx_t A118039_rs(idx_t r)
{
    return r * (r + 1) / 2;
}

static seq_t *A118039_tri = NULL;
static idx_t A118039_rows = 0;

static void A118039_ensure(idx_t r)
{
    if (r < A118039_rows)
        return;
    idx_t new_len = (r + 1) * (r + 2) / 2;
    seq_t *nt = mem_resize(seq_t, A118039_tri, new_len);
    if (!nt)
        _Exit(1);
    A118039_tri = nt;
    seq_t *tri = A118039_tri;
    for (idx_t i = A118039_rows; i <= r; ++i) {
        idx_t is = A118039_rs(i);
        for (idx_t k = 0; k <= i; ++k) {
            idx_t pos = is + k;
            if (k == i) {
                tri[pos] = (seq_t)1;
            } else if (k + 1 == i) {
                tri[pos] = (seq_t)i;
            } else {
                seq_t sum = (seq_t)0;
                if (((i - k) & 1) == 0) {
                    idx_t p = (i + k) >> 1;
                    idx_t ps = A118039_rs(p);
                    for (idx_t j = k; j <= p; ++j)
                        sum += tri[ps + j] * tri[A118039_rs(j) + k];
                } else {
                    idx_t p = (i + k - 1) >> 1;
                    idx_t ps = A118039_rs(p);
                    for (idx_t j = k; j <= p; ++j)
                        sum += tri[ps + j] * tri[A118039_rs(j + 1) + k];
                }
                tri[pos] = sum;
            }
        }
    }
    A118039_rows = r + 1;
}

seq_t a(idx_t n)
{
    A118039_ensure(2 * n);
    seq_t c = A118039_tri[A118039_rs(2 * n) + n];
    return c / ((seq_t)n + 1);
}
