/*
 * A098544  Row sums of triangle A098542, which shifts left and up under the
 *          matrix square.
 * https://oeis.org/A098544
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A018819(2^n+3)/2 for n > 0, a(0) = 1. Computed via H_j(q)
 *            = sum_{i=0..q} H_{j-1}(2i), H_2(q) = C(q+2,2), a(n) = H_n(1),
 *            using Newton forward differences (ring operations only)
 * Range:     u8 n <= 5, u16 n <= 7, u32 n <= 10, u64 n <= 14, u128 n <= 19,
 *            big any n
 * Validated: full, pass, 88 terms through n = 87 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    if (n == 1) return (seq_t)2;
    int N = (int)n;
    int rows = 2 * N + 1, cols = N + 1;
    seq_t *B = mem_new(seq_t, (size_t)rows * cols);
    for (int x = 0; x < rows; ++x) {
        B[(size_t)x * cols + 0] = (seq_t)1;
        for (int k = 1; k < cols && k <= x; ++k) {
            seq_t v = B[(size_t)(x - 1) * cols + (k - 1)];
            if (k <= x - 1) v = v + B[(size_t)(x - 1) * cols + k];
            B[(size_t)x * cols + k] = v;
        }
    }
    seq_t *V = mem_new(seq_t, cols);
    seq_t *D = mem_new(seq_t, cols);
    seq_t *W = mem_new(seq_t, cols);
    for (int x = 0; x <= N; ++x) {
        V[x] = (seq_t)((long long)(x + 1) * (x + 2) / 2);
    }
    for (int j = 3; j <= N; ++j) {
        int deg = j - 1;
        for (int i = 0; i <= deg; ++i) D[i] = V[i];
        for (int k = 1; k <= deg; ++k)
            for (int i = deg; i >= k; --i)
                D[i] = D[i] - D[i - 1];
        for (int i = 0; i <= N; ++i) {
            int x = 2 * i;
            seq_t s = (seq_t)0;
            for (int k = 0; k <= deg && k <= x; ++k)
                s = s + D[k] * B[(size_t)x * cols + k];
            W[i] = s;
        }
        seq_t run = (seq_t)0;
        for (int q = 0; q <= N; ++q) {
            run = run + W[q];
            V[q] = run;
        }
    }
    seq_t res = V[1];
    mem_free(B);
    mem_free(V);
    mem_free(D);
    mem_free(W);
    return res;
}
