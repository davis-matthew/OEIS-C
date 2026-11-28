/*
 * A123307  Column 1 of triangle A123305.
 * https://oeis.org/A123307
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n+1,1), where T = A123305: T(n,n)=1, T(n,k) =
 *            (k+1)*Sum_{j=k..n-1} T(n-1,j)*T(j,k) for n>k>=0
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 10, u64 n <= 16, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 17 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t m = (size_t)n + 2;               /* rows 0..n+1 */
    seq_t *T = mem_new(seq_t, m * m);
    T[0] = (seq_t)1;
    for (size_t i = 1; i < m; ++i) {
        for (size_t k = 0; k < i; ++k) {
            seq_t sum = (seq_t)0;
            for (size_t j = k; j < i; ++j)
                sum += T[(i - 1) * m + j] * T[j * m + k];
            T[i * m + k] = sum * (seq_t)(k + 1);
        }
        T[i * m + i] = (seq_t)1;
    }
    seq_t r = T[(n + 1) * m + 1];
    mem_free(T);
    return r;
}
