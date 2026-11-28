/*
 * A186268  Central coefficients of A175105.
 * https://oeis.org/A186268
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n-1, n), where T is the triangle A175105: T(m,1)=1;
 *            T(m,k) = Sum_{i=1..k-1} (T(m-i,k-1) + T(m-i,k)) for k>1, with
 *            T(r,c)=0 if c>r or r<1
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 12, u64 n <= 17, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 17 (2026-11-21)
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
    size_t cols = (size_t)n;
    size_t N = 2 * cols - 1;
    size_t W = cols + 1;
    seq_t *T = mem_new(seq_t, (N + 1) * W);
    for (size_t r = 1; r <= N; ++r) {
        T[r * W + 1] = (seq_t)1;
        size_t kmax = (r < cols) ? r : cols;
        for (size_t k = 2; k <= kmax; ++k) {
            seq_t sum = 0;
            for (size_t i = 1; i < k && i < r; ++i) {
                size_t m = r - i;
                sum += T[m * W + (k - 1)];
                sum += T[m * W + k];
            }
            T[r * W + k] = sum;
        }
    }
    seq_t res = T[N * W + cols];
    mem_free(T);
    return res;
}
