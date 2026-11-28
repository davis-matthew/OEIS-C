/*
 * A027267  a(n) = self-convolution of row n of array T given by A026536.
 * https://oeis.org/A027267
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..2*n} T(n,k)*T(n,2*n-k), where T is the triangle
 *            A026536 (rows built by its recurrence)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 26, u128 n <= 51,
 *            big any n
 * Validated: full, pass, 501 terms through n = 500 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t *prev = NULL;
    seq_t *cur = NULL;
    for (idx_t i = 0; i <= n; ++i) {
        idx_t len = 2 * i + 1;
        cur = mem_new(seq_t, len);
        cur[0] = (seq_t)1;
        cur[2 * i] = (seq_t)1;
        if (i >= 1) {
            seq_t half = (seq_t)(i / 2);
            cur[1] = half;
            cur[2 * i - 1] = half;
        }
        if (i >= 2) {
            if ((i & 1) == 0) {
                for (idx_t j = 2; j <= 2 * i - 2; ++j)
                    cur[j] = prev[j - 2] + prev[j - 1] + prev[j];
            } else {
                for (idx_t j = 2; j <= 2 * i - 2; ++j)
                    cur[j] = prev[j - 2] + prev[j];
            }
        }
        if (prev) mem_free(prev);
        prev = cur;
    }
    seq_t s = (seq_t)0;
    for (idx_t k = 0; k <= 2 * n; ++k)
        s += prev[k] * prev[2 * n - k];
    mem_free(prev);
    return s;
}
