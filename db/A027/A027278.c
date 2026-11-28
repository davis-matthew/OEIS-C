/*
 * A027278  a(n) = Sum_{k=0..2n-1} T(n,k) * T(n,k+1), with T given by A026568.
 * https://oeis.org/A027278
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..2n-1} T(n,k)*T(n,k+1), T = A026568 (row i has
 *            2i+1 terms; rows built by the triangle recurrence)
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 12, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    size_t len_max = (size_t)(2 * n + 1);
    seq_t *prev = mem_new(seq_t, len_max);
    seq_t *cur = mem_new(seq_t, len_max);
    prev[0] = 1;
    for (idx_t i = 1; i <= n; ++i) {
        size_t len = (size_t)(2 * i + 1);
        cur[0] = 1;
        cur[len - 1] = 1;
        seq_t h = (seq_t)((i + 1) / 2);
        cur[1] = h;
        cur[len - 2] = h;
        for (size_t j = 2; j + 2 <= len - 1 && len >= 5; ++j) {
            if (((size_t)i + j) & 1u)
                cur[j] = prev[j - 2] + prev[j];
            else
                cur[j] = prev[j - 2] + prev[j - 1] + prev[j];
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t s = 0;
    for (size_t k = 0; k < (size_t)(2 * n); ++k)
        s += prev[k] * prev[k + 1];
    mem_free(prev);
    mem_free(cur);
    return s;
}
