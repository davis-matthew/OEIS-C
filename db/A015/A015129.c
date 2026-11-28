/*
 * A015129  Triangle of (Gaussian) q-binomial coefficients for q = -13.
 * https://oeis.org/A015129
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl, easy
 * Formula:   [n,k]_q = [n-1,k-1]_q + q^k [n-1,k]_q, [n,0] = [n,n] = 1; row n, k = 0..n
 * Range:     i8 n <= 6, i16 n <= 16, i32 n <= 23, i64 n <= 47, i128 n <= 82,
 *            big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-25)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

/* Row r of the q-Pascal triangle from [i,k] = [i-1,k-1] + q^k [i-1,k]
   (additions and multiplications only: exact mod 2^w in fixed widths, exact
   in the big build). */
seq_t a(idx_t n)
{
    const int64_t Q = -13;
    uint64_t N = (uint64_t)n, r = 0;
    while ((r + 1) * (r + 2) / 2 <= N) r++;
    uint64_t k = N - r * (r + 1) / 2;
    seq_t *T = mem_new(seq_t, r + 1), *qp = mem_new(seq_t, r + 1);
    qp[0] = 1;
    for (uint64_t i = 1; i <= r; i++) qp[i] = qp[i - 1] * (seq_t)Q;
    T[0] = 1;
    for (uint64_t i = 1; i <= r; i++) {
        T[i] = 1;
        for (uint64_t j = i - 1; j >= 1; j--) T[j] = T[j - 1] + qp[j] * T[j];
    }
    seq_t v = T[k];
    mem_free(T); mem_free(qp);
    return v;
}
