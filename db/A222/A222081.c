/*
 * A222081  Self-convolution equals A222080.
 * https://oeis.org/A222081
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   A(x)^2 = B(x) where B = A222080: B(n) = 2*(2*n-1)*B(n-1) -
 *            (2*n-3)^2*B(n-2), B(0)=1, B(1)=2; a(0)=1, a(n) = (B(n) -
 *            Sum_{k=1..n-1} a(k)*a(n-k))/2
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 9, u64 n <= 15, u128 n <= 26,
 *            big any n
 * Validated: full, pass, 301 terms through n = 300 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    size_t N = (size_t)n;
    seq_t *B = mem_new(seq_t, N + 2);
    seq_t *A = mem_new(seq_t, N + 2);
    B[0] = (seq_t)1;
    B[1] = (seq_t)2;
    for (size_t i = 2; i <= N; i++) {
        seq_t t = (seq_t)(2 * i - 3);
        B[i] = (seq_t)2 * (seq_t)(2 * i - 1) * B[i - 1] - t * t * B[i - 2];
    }
    A[0] = (seq_t)1;
    for (size_t m = 1; m <= N; m++) {
        seq_t s = (seq_t)0;
        for (size_t k = 1; k < m; k++) s += A[k] * A[m - k];
        A[m] = (B[m] - s) / 2;
    }
    seq_t r = A[N];
    mem_free(B);
    mem_free(A);
    return r;
}
