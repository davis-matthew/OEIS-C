/*
 * A027285  a(n) = Sum_{k=0..2*n-3} T(n,k) * T(n,k+3), with T given by
 *          A026584.
 * https://oeis.org/A027285
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..2n-3} T(n,k)*T(n,k+3), T = A026584 triangle
 *            (row n computed by its recurrence)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 25, u128 n <= 48,
 *            big any n
 * Validated: full, pass, 998 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 2) return (seq_t)0;
    idx_t len = 2 * n + 1;
    seq_t *prev = mem_new(seq_t, len + 1);
    seq_t *cur = mem_new(seq_t, len + 1);
    prev[0] = (seq_t)1;
    for (idx_t i = 1; i <= n; ++i) {
        idx_t cl = 2 * i + 1;
        cur[0] = (seq_t)1;
        cur[cl - 1] = (seq_t)1;
        seq_t half = (seq_t)(i / 2);
        cur[1] = half;
        cur[cl - 2] = half;
        for (idx_t j = 2; j + 2 <= 2 * i; ++j) {
            if (((i + j) & 1) == 0)
                cur[j] = prev[j - 2] + prev[j];
            else
                cur[j] = prev[j - 2] + prev[j - 1] + prev[j];
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t s = (seq_t)0;
    for (idx_t k = 0; k + 3 <= 2 * n; ++k)
        s += prev[k] * prev[k + 3];
    mem_free(prev);
    mem_free(cur);
    return s;
}
