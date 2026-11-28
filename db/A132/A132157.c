/*
 * A132157  a(n) = number of times n occurs in A063882.
 * https://oeis.org/A132157
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of k with A063882(k) = n, where A063882(k) =
 *            A063882(k-A063882(k-1)) + A063882(k-A063882(k-4)), A063882(1..4)
 *            = 1; computed by generating A063882 far enough that all values
 *            <= n are final, then counting
 * Range:     u8 n <= 30, u16 n <= 200, u32 n <= 200, u64 n <= 200,
 *            u128 n <= 200, big any n
 * Validated: full, pass, 200 terms through n = 200 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t M = (size_t)n * 8 + 256;
    for (;;) {
        seq_t *b = mem_new(seq_t, M + 1);
        if (b == NULL) abort();
        for (size_t i = 1; i <= M; ++i) {
            if (i <= 4) b[i] = (seq_t)1;
            else {
                size_t i1 = i - (size_t)(long long)b[i - 1];
                size_t i4 = i - (size_t)(long long)b[i - 4];
                b[i] = b[i1] + b[i4];
            }
        }
        /* values below the minimum of the tail are assumed final */
        size_t V = M;
        for (size_t i = M / 2 + 1; i <= M; ++i) {
            size_t v = (size_t)(long long)b[i];
            if (v < V) V = v;
        }
        if ((size_t)n < V) {
            size_t count = 0;
            for (size_t i = 1; i <= M; ++i) {
                if ((size_t)(long long)b[i] == (size_t)n) count++;
            }
            mem_free(b);
            return (seq_t)count;
        }
        mem_free(b);
        M *= 2;
    }
}
