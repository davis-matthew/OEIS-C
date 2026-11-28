/*
 * A124529  a(n) = Sum_{k=0..n} k!*A124526(n+k,k) for n>=0.
 * https://oeis.org/A124529
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} k!*A124526(n+k,k), where A124526(r,k) =
 *            A049020(floor(r/2),k)*A049020(floor((r+1)/2),k); A049020(m,k) =
 *            (k+1)*A049020(m-1,k) + A049020(m-1,k-1) +
 *            (k+1)*A049020(m-1,k+1), A049020(0,0)=1
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 10, u64 n <= 17, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 18 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    size_t N = (size_t)n;
    size_t W = N + 3;
    seq_t *T = mem_new(seq_t, (N + 1) * W);
    T[0] = (seq_t)1;
    for (size_t m = 1; m <= N; ++m) {
        seq_t *prev = T + (m - 1) * W;
        seq_t *cur = T + m * W;
        for (size_t k = 0; k <= m; ++k) {
            seq_t t = (seq_t)(k + 1) * prev[k] + (seq_t)(k + 1) * prev[k + 1];
            if (k > 0) t += prev[k - 1];
            cur[k] = t;
        }
    }
    seq_t sum = 0;
    seq_t fact = 1;
    for (size_t k = 0; k <= N; ++k) {
        if (k > 0) fact *= (seq_t)k;
        size_t r = N + k;
        size_t n0 = r / 2, n1 = (r + 1) / 2;
        seq_t v = T[n0 * W + k] * T[n1 * W + k];
        sum += fact * v;
    }
    mem_free(T);
    return sum;
}
