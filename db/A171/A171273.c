/*
 * A171273  Matrix inverse of A060187.
 * https://oeis.org/A171273
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = inverse of lower-triangular M = A060187 (unit
 *            diagonal): T(n,n)=1, T(n,k) = -Sum_{j=k..n-1} M(n,j)*T(j,k) for
 *            k<n; M(n,1)=M(n,n)=1,
 *            M(n,k)=(2n-2k+1)*M(n-1,k-1)+(2k-1)*M(n-1,k)
 * Range:     i8 n <= 10, i16 n <= 15, i32 n <= 28, i64 n <= 36, i128 n <= 36,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 36 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A171273_M = NULL;
static seq_t *A171273_T = NULL;
static idx_t A171273_rows = 0;

#define A171273_IX(i, k) ((size_t)((i) * ((i) - 1) / 2 + (k)))

static void A171273_build(idx_t R)
{
    size_t sz = (size_t)(R * (R + 1) / 2 + 2);
    if (A171273_M) mem_free(A171273_M);
    if (A171273_T) mem_free(A171273_T);
    A171273_M = mem_new(seq_t, sz);
    A171273_T = mem_new(seq_t, sz);
    for (idx_t i = 1; i <= R; ++i) {
        A171273_M[A171273_IX(i, 1)] = 1;
        A171273_M[A171273_IX(i, i)] = 1;
        for (idx_t k = 2; k < i; ++k) {
            A171273_M[A171273_IX(i, k)] =
                (seq_t)(2 * i - 2 * k + 1) * A171273_M[A171273_IX(i - 1, k - 1)]
              + (seq_t)(2 * k - 1) * A171273_M[A171273_IX(i - 1, k)];
        }
    }
    for (idx_t i = 1; i <= R; ++i) {
        A171273_T[A171273_IX(i, i)] = 1;
        for (idx_t k = 1; k < i; ++k) {
            seq_t s = 0;
            for (idx_t j = k; j < i; ++j)
                s += A171273_M[A171273_IX(i, j)] * A171273_T[A171273_IX(j, k)];
            A171273_T[A171273_IX(i, k)] = -s;
        }
    }
    A171273_rows = R;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    idx_t r = 1;
    while (r * (r + 1) / 2 < n) ++r;
    idx_t k = n - r * (r - 1) / 2;
    if (r > A171273_rows) {
        idx_t R = A171273_rows * 2;
        if (R < r) R = r;
        if (R < 8) R = 8;
        A171273_build(R);
    }
    return A171273_T[A171273_IX(r, k)];
}
