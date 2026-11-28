/*
 * A026590  a(n) = T(2*n, n), where T is given by A026584.
 * https://oeis.org/A026590
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A026584(n, n) in the OEIS row/column reading = T(2n, n),
 *            with T(i,0) = T(i,2i) = 1, T(i,1) = T(i,2i-1) = floor(i/2), and
 *            for 2 <= j <= 2i-2: T(i,j) = T(i-1,j-2) + T(i-1,j) if i+j is
 *            even, else T(i-1,j-2) + T(i-1,j-1) + T(i-1,j). Only columns 0..n
 *            are computed
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 16, u64 n <= 30, u128 n <= 59,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t w = (size_t)n + 1;
    seq_t *prev = mem_new(seq_t, w);
    seq_t *cur = mem_new(seq_t, w);
    idx_t rows = 2 * n;
    seq_t result;

    for (idx_t i = 0; i <= rows; i++) {
        for (idx_t j = 0; j <= n; j++) {
            seq_t v;
            if (j > 2 * i) v = 0;
            else if (j == 0 || j == 2 * i) v = 1;
            else if (j == 1 || j == 2 * i - 1) v = (seq_t)(i / 2);
            else {
                seq_t s = prev[j - 2] + prev[j];
                if (((i + j) & 1) != 0) s += prev[j - 1];
                v = s;
            }
            cur[j] = v;
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    result = prev[n];
    mem_free(prev);
    mem_free(cur);
    return result;
}
