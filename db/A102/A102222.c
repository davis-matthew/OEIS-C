/*
 * A102222  Logarithm of triangular matrix A102220, which equals [2*I -
 *          A008459]^(-1).
 * https://oeis.org/A102222
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = C(n,k)^2 * L(n-k), where L = A102223 and L(0) = 0. L(m)
 *            = A(m) - (1/m)*Sum_{i=1..m-1} C(m,i)^2 * i * A(i), with A(m) =
 *            Sum_{k=1..m} C(m,k)^2 * A(m-k), A(0) = 1. a(n) = T(r,c) with n =
 *            r(r+1)/2 + c
 * Range:     u8 n <= 9, u16 n <= 14, u32 n <= 35, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 44 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *LG_A = NULL;
static seq_t *LG_L = NULL;
static idx_t LG_cap = 0;
static idx_t LG_size = 0;

static void LG_ensure(idx_t row)
{
    if (row < LG_size) return;
    if (row + 1 > LG_cap) {
        idx_t nc = LG_cap ? LG_cap : 4;
        while (nc <= row) nc <<= 1;
        seq_t *ta = mem_resize(seq_t, LG_A, nc);
        if (!ta) abort();
        LG_A = ta;
        seq_t *tl = mem_resize(seq_t, LG_L, nc);
        if (!tl) abort();
        LG_L = tl;
        LG_cap = nc;
    }
    for (idx_t m = LG_size; m <= row; ++m) {
        if (m == 0) {
            LG_A[0] = 1;
            LG_L[0] = 0;
            continue;
        }
        seq_t sumA = 0, sumL = 0;
        seq_t b = 1;
        for (idx_t k = 1; k <= m; ++k) {
            b = b * (seq_t)(m - k + 1) / (seq_t)k;
            seq_t sq = b * b;
            sumA += sq * LG_A[m - k];
            if (k < m) {
                /* i = k, 1 <= i <= m-1 */
                sumL += sq * (seq_t)k * LG_A[k];
            }
        }
        LG_A[m] = sumA;
        LG_L[m] = LG_A[m] - sumL / (seq_t)m;
    }
    LG_size = row + 1;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) ++r;
    idx_t c = n - r * (r + 1) / 2;

    LG_ensure(r);

    seq_t b = 1;
    for (idx_t i = 1; i <= c; ++i)
        b = b * (seq_t)(r - c + i) / (seq_t)i;

    return b * b * LG_L[r - c];
}
