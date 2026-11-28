/*
 * A363779  Square array T(n,k), n >= 0, k >= 0, read by antidiagonals, where
 *          column k is the expansion of 1/(Sum_{j>=0} x^(j^3))^k.
 * https://oeis.org/A363779
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(0,k) = 1; T(n,k) = -(k/n)*Sum_{j=1..n} A363783(j)*T(n-j,k),
 *            read by antidiagonals (row n increasing, column k decreasing);
 *            A363783 = n*[x^n] log(Sum_{j>=0} x^(j^3))
 * Range:     i8 n <= 69, i16 n <= 77, i32 n <= 77, i64 n <= 77, i128 n <= 77,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 77 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t m)
{
    /* locate antidiagonal d and position i */
    idx_t d = 0;
    while ((d + 1) * (d + 2) / 2 <= m) ++d;
    idx_t nn = m - d * (d + 1) / 2;   /* row n */
    idx_t kk = d - nn;                /* column k */

    if (nn == 0) return 1;
    if (kk == 0) return 0;

    size_t N = (size_t)nn;

    /* B[j] = A363783(j), j = 1..N, via Q[j-1] */
    seq_t *Q = mem_new(seq_t, N + 1);
    for (size_t k = 0; k < N; ++k) {
        seq_t ac = 0;
        size_t t = (size_t)k + 1;
        for (size_t p = 1; p * p * p <= t; ++p) {
            if (p * p * p == t) { ac = (seq_t)t; break; }
        }
        seq_t sum = 0;
        for (size_t p = 1; p * p * p <= k; ++p) {
            sum += Q[k - p * p * p];
        }
        Q[k] = ac - sum;
    }

    seq_t *T = mem_new(seq_t, N + 1);
    T[0] = 1;
    for (size_t i = 1; i <= N; ++i) {
        seq_t s = 0;
        for (size_t j = 1; j <= i; ++j) {
            s += Q[j - 1] * T[i - j];
        }
        T[i] = -((seq_t)kk * s) / (seq_t)i;
    }
    seq_t res = T[N];
    mem_free(T);
    mem_free(Q);
    return res;
}
