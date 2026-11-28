/*
 * A027042  a(n) = Sum_{k=0..n-1} T(n,k) * T(n,2n-k), with T given by A027023.
 * https://oeis.org/A027042
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-1} T(n,k)*T(n,2n-k), T = A027023 triangle
 *            (rows built by the Tribonacci recurrence)
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 17, u64 n <= 35, u128 n <= 71,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *prev = mem_new(seq_t, 2 * N + 3);
    seq_t *cur = mem_new(seq_t, 2 * N + 3);
    prev[0] = (seq_t)1;
    for (size_t i = 1; i <= N; ++i) {
        size_t last = 2 * i;
        for (size_t k = 0; k <= last; ++k) {
            if (k <= 2 || k == last)
                cur[k] = (seq_t)1;
            else
                cur[k] = prev[k - 3] + prev[k - 2] + prev[k - 1];
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t s = (seq_t)0;
    for (size_t k = 0; k < N; ++k)
        s += prev[k] * prev[2 * N - k];
    mem_free(prev);
    mem_free(cur);
    return s;
}
