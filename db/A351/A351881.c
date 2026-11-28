/*
 * A351881  Expansion of e.g.f. 1 / (1 - x)^cosh(x).
 * https://oeis.org/A351881
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1; a(n) = Sum_{k=1..n} binomial(n-1,k-1) * |A009416(k)| *
 *            a(n-k), with |A009416(k)| = Sum_{i even, 0<=i<=k-1}
 *            binomial(k,i)*(k-i-1)!
 * Range:     u8 n <= 5, u16 n <= 7, u32 n <= 12, u64 n <= 20, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    size_t W = N + 1;
    seq_t *C = mem_new(seq_t, W * W);   /* Pascal triangle */
    seq_t *F = mem_new(seq_t, W);       /* factorials */
    seq_t *B = mem_new(seq_t, W);       /* |A009416(k)| */
    seq_t *R = mem_new(seq_t, W);       /* result terms */

    for (size_t i = 0; i <= N; ++i) {
        C[i * W] = 1;
        for (size_t j = 1; j <= i; ++j)
            C[i * W + j] = C[(i - 1) * W + j - 1] + (j <= i - 1 ? C[(i - 1) * W + j] : (seq_t)0);
    }
    F[0] = 1;
    for (size_t i = 1; i <= N; ++i)
        F[i] = F[i - 1] * (seq_t)i;

    B[0] = 0;
    for (size_t k = 1; k <= N; ++k) {
        seq_t s = 0;
        for (size_t i = 0; i + 1 <= k; i += 2)
            s += C[k * W + i] * F[k - i - 1];
        B[k] = s;
    }

    R[0] = 1;
    for (size_t m = 1; m <= N; ++m) {
        seq_t s = 0;
        for (size_t k = 1; k <= m; ++k)
            s += C[(m - 1) * W + (k - 1)] * B[k] * R[m - k];
        R[m] = s;
    }
    seq_t res = R[N];
    mem_free(C);
    mem_free(F);
    mem_free(B);
    mem_free(R);
    return res;
}
