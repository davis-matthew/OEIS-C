/*
 * A105625  Row sums of triangle A105623.
 * https://oeis.org/A105625
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} S(n,k), where S = A105623 is the unit
 *            lower-triangular matrix square root of T = A105615 (S^2 = T), so
 *            S(n,n)=1 and 2*S(i,j) = T(i,j) - Sum_{j<k<i} S(i,k)*S(k,j) for
 *            i>j. T is built from T(n,n)=1,
 *            T(n,k)=2*(k+1)*T(n,k+1)+Sum_{j=1..n-k-1} T(j,0)*T(n,j+k+1)
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 9, u64 n <= 16, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 17 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t R = n + 1;                       /* number of rows */
    idx_t size = R * (R + 1) / 2;
    seq_t *T = mem_new(seq_t, size);
    seq_t *S = mem_new(seq_t, size);

    /* build triangle T = A105615 */
    for (idx_t r = 0; r < R; ++r) {
        idx_t st = r * (r + 1) / 2;
        T[st + r] = (seq_t)1;
        for (idx_t kk = r; kk-- > 0; ) {
            idx_t k = kk;
            seq_t sum = 0;
            for (idx_t j = 1; j + k + 1 <= r; ++j) {
                idx_t sj = j * (j + 1) / 2;
                sum += T[sj] * T[st + j + k + 1];
            }
            T[st + k] = T[st + k + 1] * (seq_t)(2 * (k + 1)) + sum;
        }
    }

    /* matrix square root S of T */
    for (idx_t i = 0; i < R; ++i) {
        idx_t si = i * (i + 1) / 2;
        S[si + i] = (seq_t)1;
        for (idx_t jj = i; jj-- > 0; ) {
            idx_t j = jj;
            seq_t sum = 0;
            for (idx_t k = j + 1; k < i; ++k) {
                idx_t sk = k * (k + 1) / 2;
                sum += S[si + k] * S[sk + j];
            }
            S[si + j] = (T[si + j] - sum) / 2;
        }
    }

    seq_t total = 0;
    idx_t sn = n * (n + 1) / 2;
    for (idx_t k = 0; k <= n; ++k)
        total += S[sn + k];

    mem_free(T);
    mem_free(S);
    return total;
}
