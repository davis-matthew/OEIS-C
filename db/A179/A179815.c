/*
 * A179815  Numbers such that n=2*k in triangle A175105.
 * https://oeis.org/A179815
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n) where T is triangle A175105: T(m,1)=1; T(m,k) =
 *            Sum_{i=1..k-1} (T(m-i,k-1) + T(m-i,k)), k>1 (T(m,k)=0 for k>m)
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 12, u64 n <= 13, u128 n <= 13,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 13 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    size_t N = (size_t)n;
    size_t R = 2 * N;
    size_t W = N + 2;
    seq_t *T = mem_new(seq_t, (R + 1) * W);
    for (size_t r = 1; r <= R; ++r) {
        T[r * W + 1] = (seq_t)1;
        size_t kmax = r < N ? r : N;
        for (size_t k = 2; k <= kmax; ++k) {
            seq_t sum = 0;
            for (size_t i = 1; i < k; ++i) {
                size_t m = r - i;
                sum += T[m * W + (k - 1)];
                sum += T[m * W + k];
            }
            T[r * W + k] = sum;
        }
    }
    seq_t res = T[R * W + N];
    mem_free(T);
    return res;
}
