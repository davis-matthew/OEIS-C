/*
 * A125786  Column 6 of table A125781.
 * https://oeis.org/A125786
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} [T^2](n+2,k+2), where T = A091351 (lower
 *            triangular), T(i,0)=1, T(i,k) = Sum_{j=0..i-k}
 *            T(i-k,j)*T(j+k-1,k-1)
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 11, u64 n <= 18, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 18 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t R = n + 2;
    idx_t W = R + 1;
    seq_t *T = mem_new(seq_t, W * W);
    idx_t i, k, j, c;
    for (i = 0; i <= R; ++i) {
        T[i * W + 0] = (seq_t)1;
        for (k = 1; k <= i; ++k) {
            seq_t s = (seq_t)0;
            for (j = 0; j <= i - k; ++j)
                s += T[(i - k) * W + j] * T[(j + k - 1) * W + (k - 1)];
            T[i * W + k] = s;
        }
    }
    seq_t total = (seq_t)0;
    for (c = 2; c <= R; ++c)
        for (j = c; j <= R; ++j)
            total += T[R * W + j] * T[j * W + c];
    mem_free(T);
    return total;
}
