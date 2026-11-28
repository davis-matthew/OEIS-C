/*
 * A027280  a(n) = Sum_{k=0..2n-3} T(n,k) * T(n,k+3), with T given by A026568.
 * https://oeis.org/A027280
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..2n-3} T(n,k)*T(n,k+3), T = A026568 (row n built
 *            by the triangle recurrence, O(n^2))
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 3) return 0;
    size_t N = (size_t)n;
    size_t cap = 2 * N + 1;
    seq_t *prev = mem_new(seq_t, cap);
    seq_t *cur = mem_new(seq_t, cap);
    prev[0] = 1; /* row 0 */
    for (size_t i = 1; i <= N; ++i) {
        size_t len = 2 * i + 1;
        cur[0] = 1;
        cur[len - 1] = 1;
        cur[1] = (seq_t)((i + 1) / 2);
        cur[len - 2] = (seq_t)((i + 1) / 2);
        if (i >= 2) {
            for (size_t j = 2; j + 2 <= len - 1; ++j) {
                if ((i + j) & 1u)
                    cur[j] = prev[j - 2] + prev[j];
                else
                    cur[j] = prev[j - 2] + prev[j - 1] + prev[j];
            }
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t s = 0;
    for (size_t k = 0; k + 3 <= 2 * N; ++k)
        s += prev[k] * prev[k + 3];
    mem_free(prev);
    mem_free(cur);
    return s;
}
