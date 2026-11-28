/*
 * A123306  Column 0 of triangle A123305.
 * https://oeis.org/A123306
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,0) where T = A123305: T(n,n)=1, T(n,k) =
 *            (k+1)*Sum_{j=k..n-1} T(n-1,j)*T(j,k) for n>k>=0
 * Range:     u8 n <= 5, u16 n <= 7, u32 n <= 11, u64 n <= 18, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 18 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n + 1;
    seq_t *T = mem_new(seq_t, N * N);
    for (size_t i = 0; i < N; ++i) {
        for (size_t k = 0; k < i; ++k) {
            seq_t sum = (seq_t)0;
            for (size_t j = k; j < i; ++j)
                sum += T[(i - 1) * N + j] * T[j * N + k];
            T[i * N + k] = sum * (seq_t)(k + 1);
        }
        T[i * N + i] = (seq_t)1;
    }
    seq_t res = T[n * N];
    mem_free(T);
    return res;
}
