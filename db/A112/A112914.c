/*
 * A112914  Column 3 of triangle A112911.
 * https://oeis.org/A112914
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-1} (n-k+3)*A088716(k)*a(n-k-1), a(0)=1;
 *            A088716(m) = Sum_{k=1..m} k*A088716(k-1)*A088716(m-k),
 *            A088716(0)=1
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 10, u64 n <= 17, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 17 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *B = mem_new(seq_t, N + 1);
    seq_t *R = mem_new(seq_t, N + 1);
    B[0] = 1;
    for (size_t i = 1; i <= N; ++i) {
        seq_t s = 0;
        for (size_t k = 1; k <= i; ++k) {
            s += (seq_t)k * B[k - 1] * B[i - k];
        }
        B[i] = s;
    }
    R[0] = 1;
    for (size_t m = 1; m <= N; ++m) {
        seq_t s = 0;
        for (size_t k = 0; k < m; ++k) {
            s += (seq_t)(m - k + 3) * B[k] * R[m - k - 1];
        }
        R[m] = s;
    }
    seq_t res = R[N];
    mem_free(B);
    mem_free(R);
    return res;
}
