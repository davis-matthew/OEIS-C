/*
 * A091353  Row sums of the matrix square of triangle A091351, in which the
 *          k-th column lists the row sums of A091351^k (the k-th power of
 *          A091351 when considered as a lower triangular matrix).
 * https://oeis.org/A091353
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n+2,2), where T is triangle A091351: T(n,0)=1, T(n,k) =
 *            Sum_{j=0..n-k} T(n-k,j)*T(j+k-1,k-1) for k>=1, n>=k
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 12, u64 n <= 21, u128 n <= 35,
 *            big any n
 * Validated: full, pass, 301 terms through n = 300 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t **A091353_T = NULL;
static idx_t A091353_rows = 0;
static idx_t A091353_cap = 0;

static void A091353_ensure(idx_t r)
{
    idx_t i, kk, j;
    if (r < A091353_rows)
        return;
    if (r + 1 > A091353_cap) {
        A091353_T = (seq_t **)realloc(A091353_T, sizeof(seq_t *) * (size_t)(r + 1));
        A091353_cap = r + 1;
    }
    for (i = A091353_rows; i <= r; ++i) {
        A091353_T[i] = mem_new(seq_t, (i + 1));
        A091353_T[i][0] = (seq_t)1;
        for (kk = 1; kk <= i; ++kk) {
            seq_t sum = (seq_t)0;
            for (j = 0; j <= i - kk; ++j)
                sum += A091353_T[i - kk][j] * A091353_T[j + kk - 1][kk - 1];
            A091353_T[i][kk] = sum;
        }
    }
    A091353_rows = r + 1;
}

seq_t a(idx_t n)
{
    A091353_ensure(n + 2);
    return A091353_T[n + 2][2];
}
