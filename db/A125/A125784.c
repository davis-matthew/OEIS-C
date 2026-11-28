/*
 * A125784  Column 4 of table A125781.
 * https://oeis.org/A125784
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} [A091351^2](n+1,k+1), where A091351 is the
 *            lower triangular matrix T with T(n,0)=1 and T(n,k) =
 *            Sum_{j=0..n-k} T(n-k,j)*T(j+k-1,k-1)
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 11, u64 n <= 19, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 19 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

#define TIDX(i, k) ((i) * ((i) + 1) / 2 + (k))

seq_t a(idx_t n)
{
    idx_t m = n + 2;                       /* rows 0..n+1 */
    seq_t *T = mem_new(seq_t, (m * (m + 1) / 2));
    idx_t i, kk, j;

    for (i = 0; i < m; ++i) {
        T[TIDX(i, 0)] = (seq_t)1;
        for (kk = 1; kk <= i; ++kk) {
            seq_t sum = (seq_t)0;
            for (j = 0; j <= i - kk; ++j)
                sum += T[TIDX(i - kk, j)] * T[TIDX(j + kk - 1, kk - 1)];
            T[TIDX(i, kk)] = sum;
        }
    }

    /* sum over columns k>=1 of row n+1 of T^2 */
    seq_t total = (seq_t)0;
    idx_t r = n + 1;
    for (j = 1; j <= r; ++j) {
        seq_t rs = (seq_t)0;               /* sum_{k=1..j} T(j,k) */
        for (kk = 1; kk <= j; ++kk)
            rs += T[TIDX(j, kk)];
        total += T[TIDX(r, j)] * rs;
    }

    mem_free(T);
    return total;
}
