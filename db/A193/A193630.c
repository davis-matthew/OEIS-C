/*
 * A193630  Augmentation of the triangle A074909. See Comments.
 * https://oeis.org/A193630
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   augmentation of A074909. With p(r,x) = Sum_{j=0..r}
 *            binomial(r+1,j) x^j, q(0,x) = 1 and q(n,x) = p(n,x) +
 *            Sum_{k=1..n-1} [x^k]q(n-1,x) * x^k * p(n-k,x). a(n) is the
 *            flattened triangle of coefficients of q(r,x), read by rows
 * Range:     u8 n <= 17, u16 n <= 33, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 49 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A193630_q = NULL;
static size_t A193630_cap = 0;
static idx_t  A193630_rows = 0;

static size_t A193630_tri(size_t r)
{
    return r * (r + 1) / 2;
}

static void A193630_ensure(idx_t r)
{
    if (A193630_rows > r)
        return;

    size_t R = (size_t)r;
    size_t M = R + 2;                       /* Pascal rows 0..R+1 */
    size_t pn = A193630_tri(M);
    seq_t *pas = mem_new(seq_t, pn);
    for (size_t m = 0; m < M; ++m) {
        size_t s = A193630_tri(m);
        pas[s] = 1;
        pas[s + m] = 1;
        for (size_t j = 1; j < m; ++j)
            pas[s + j] = pas[A193630_tri(m - 1) + j - 1] + pas[A193630_tri(m - 1) + j];
    }

    size_t need = A193630_tri(R + 1);
    if (A193630_q) mem_free(A193630_q);
    A193630_q = mem_new(seq_t, need);
    A193630_cap = need;

    for (size_t n = 0; n <= R; ++n) {
        size_t s = A193630_tri(n);
        size_t prev = (n > 0) ? A193630_tri(n - 1) : 0;
        for (size_t j = 0; j <= n; ++j) {
            seq_t v = pas[A193630_tri(n + 1) + j];
            if (n >= 1) {
                size_t kmax = (j < n - 1) ? j : (n - 1);
                for (size_t k = 1; k <= kmax; ++k)
                    v += A193630_q[prev + k] * pas[A193630_tri(n - k + 1) + (j - k)];
            }
            A193630_q[s + j] = v;
        }
    }
    mem_free(pas);
    A193630_rows = r + 1;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((idx_t)A193630_tri((size_t)r + 1) <= n)
        ++r;
    size_t k = (size_t)(n - (idx_t)A193630_tri((size_t)r));
    A193630_ensure(r);
    return A193630_q[A193630_tri((size_t)r) + k];
}
