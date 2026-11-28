/*
 * A134378  A084938 * [1,2,3,...], where A084938 is taken as lower triangular
 *          matrix.
 * https://oeis.org/A134378
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} (k+1)*T(n,k), where T = A084938 is lower
 *            triangular: T(n,k) = Sum_{j=0..n-k} j!*T(n-j-1,k-1), T(0,0)=1,
 *            T(n,n)=1, T(n,0)=0 for n>0
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 13, u64 n <= 21, u128 n <= 34,
 *            big any n
 * Validated: full, pass, 171 terms through n = 170 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t N = n + 1;
    seq_t *T = mem_new(seq_t, N * N);
    seq_t *f = mem_new(seq_t, N);
    seq_t res = 0;
    f[0] = 1;
    for (idx_t j = 1; j < N; ++j) f[j] = f[j - 1] * (seq_t)j;
    for (idx_t m = 0; m < N; ++m) {
        T[m * N + m] = 1;
        for (idx_t k = 1; k < m; ++k) {
            seq_t sum = 0;
            for (idx_t j = 0; j <= m - k; ++j)
                sum += f[j] * T[(m - j - 1) * N + (k - 1)];
            T[m * N + k] = sum;
        }
    }
    for (idx_t k = 0; k < N; ++k)
        res += (seq_t)(k + 1) * T[n * N + k];
    mem_free(T);
    mem_free(f);
    return res;
}
