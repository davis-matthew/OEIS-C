/*
 * A123309  Column 3 of triangle A123305.
 * https://oeis.org/A123309
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n+3,3), where T = A123305: T(i,i) = 1 and T(i,k) =
 *            (k+1) * Sum_{j=k..i-1} T(i-1,j)*T(j,k) for 0 <= k < i. Row i
 *            needs every column of row i-1, so the full triangle is built
 * Range:     u8 n <= 2, u16 n <= 5, u32 n <= 8, u64 n <= 15, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n + 4; /* rows 0..n+3 */
    seq_t *T = mem_new(seq_t, N * (N + 1) / 2);
    for (size_t i = 0; i < N; ++i) {
        size_t bi = i * (i + 1) / 2;
        T[bi + i] = (seq_t)1;
        if (i == 0) continue;
        size_t bp = (i - 1) * i / 2;
        for (size_t k = 0; k < i; ++k) {
            seq_t sum = (seq_t)0;
            for (size_t j = k; j < i; ++j)
                sum += T[bp + j] * T[j * (j + 1) / 2 + k];
            T[bi + k] = sum * (seq_t)(k + 1);
        }
    }
    seq_t r = T[(N - 1) * N / 2 + 3];
    mem_free(T);
    return r;
}
