/*
 * A026994  a(n) = Sum_{k=0..n-3} T(n,k) * T(n,k+3), with T given by A026692.
 * https://oeis.org/A026994
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-3} T(n,k)*T(n,k+3), with T the triangle of
 *            A026692 (rows n >= 0)
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 15, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static bool A026994_special(size_t j, size_t limit)
{
    return (j >= 2U) && ((j & 1U) == 0U) && (j <= 2U * limit);
}

seq_t a(idx_t n)
{
    if (n < 3U)
        return (seq_t)0;
    size_t N = (size_t)n;
    seq_t *p2 = mem_new(seq_t, N + 2U);
    seq_t *p1 = mem_new(seq_t, N + 2U);
    seq_t *cur = mem_new(seq_t, N + 2U);
    /* row 0 in p2, row 1 in p1 */
    p2[0] = (seq_t)1;
    p1[0] = (seq_t)1;
    p1[1] = (seq_t)1;
    for (size_t r = 2U; r <= N; ++r) {
        size_t limit = r / 4U;
        cur[0] = (seq_t)1;
        cur[r] = (seq_t)1;
        for (size_t k = 1U; k < r; ++k) {
            seq_t v = p1[k - 1U] + p1[k];
            if (A026994_special(k, limit) || A026994_special(r - k, limit))
                v += p2[k - 1U];
            cur[k] = v;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    /* p1 holds row N (if N==1 handled above since N>=3) */
    seq_t sum = (seq_t)0;
    for (size_t k = 0U; k + 3U <= N; ++k)
        sum += p1[k] * p1[k + 3U];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return sum;
}
