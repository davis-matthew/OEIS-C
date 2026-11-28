/*
 * A038835  Partial sums of A008443.
 * https://oeis.org/A038835
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} A008443(k) = number of ordered triples
 *            (i,j,k) of triangular numbers T_i+T_j+T_k <= n; computed via
 *            pair-count prefix sums
 * Range:     u8 n <= 30, u16 n <= 1250, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t *P = mem_new(seq_t, (size_t)n + 1);
    /* P[m] = number of ordered pairs of triangular numbers with sum m */
    for (idx_t i = 0; i <= n; i++) {
        idx_t ti = i * (i + 1) / 2;
        if (ti > n) break;
        for (idx_t j = 0; j <= n; j++) {
            idx_t tj = j * (j + 1) / 2;
            if (ti + tj > n) break;
            P[ti + tj]++;
        }
    }
    /* prefix sums */
    for (idx_t m = 1; m <= n; m++)
        P[m] += P[m - 1];
    seq_t total = 0;
    for (idx_t k = 0; k <= n; k++) {
        idx_t tk = k * (k + 1) / 2;
        if (tk > n) break;
        total += P[n - tk];
    }
    mem_free(P);
    return total;
}
