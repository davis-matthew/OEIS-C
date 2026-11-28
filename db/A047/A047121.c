/*
 * A047121  Sum{T(i,n-i): i=0,1,...,n}, array T as in A047120.
 * https://oeis.org/A047121
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} T(i,n-i), where T(0,0) = 1 and T(i,j) =
 *            T(i-1,j) + [step (i,j-1)->(i,j) allowed] * T(i,j-1), with the
 *            up-step into column i blocked when i mod 4 != 0 and floor(i/4) =
 *            j-1 (paths touch y = x/4 only at lattice points, array as in
 *            A047120)
 * Range:     u8 n <= 8, u16 n <= 16, u32 n <= 32, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 32 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n + 1;
    /* prev[j] = T(i-1, j), curr[j] = T(i, j) */
    seq_t *prev = mem_new(seq_t, N);
    seq_t *curr = mem_new(seq_t, N);
    if (!prev || !curr) {
        mem_free(prev);
        mem_free(curr);
        return (seq_t)0;
    }
    seq_t total = (seq_t)0;
    for (size_t i = 0; i < N; ++i) {
        size_t jmax = N - 1 - i;           /* i + j <= n */
        for (size_t j = 0; j <= jmax; ++j) {
            seq_t val = (seq_t)0;
            if (i == 0 && j == 0) {
                val = (seq_t)1;
            } else {
                if (i > 0) val += prev[j];
                if (j > 0) {
                    bool block = (i % 4 != 0) && (i / 4 == j - 1);
                    if (!block) val += curr[j - 1];
                }
            }
            curr[j] = val;
        }
        total += curr[jmax];               /* T(i, n-i) */
        seq_t *tmp = prev; prev = curr; curr = tmp;
    }
    mem_free(prev);
    mem_free(curr);
    return total;
}
