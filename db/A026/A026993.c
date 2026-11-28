/*
 * A026993  a(n) = Sum_{k=0..n-2} T(n,k) * T(n,k+2), with T given by A026692.
 * https://oeis.org/A026993
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-2} T(n,k)*T(n,k+2), T = A026692 triangle (row
 *            0 = {1}); computed by the row recurrence
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 15, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 2U)
        return (seq_t)0;
    size_t N = (size_t)n;
    seq_t *p2 = mem_new(seq_t, N + 2U);
    seq_t *p1 = mem_new(seq_t, N + 2U);
    seq_t *cu = mem_new(seq_t, N + 2U);
    p2[0] = (seq_t)1;                 /* row 0 */
    p1[0] = (seq_t)1; p1[1] = (seq_t)1; /* row 1 */
    for (size_t r = 2U; r <= N; ++r) {
        size_t limit = r / 4U;
        cu[0] = (seq_t)1;
        cu[r] = (seq_t)1;
        for (size_t k = 1U; k < r; ++k) {
            seq_t s = p1[k - 1U] + p1[k];
            bool inc = false;
            if ((k & 1U) == 0U && k / 2U >= 1U && k / 2U <= limit)
                inc = true;
            size_t m = r - k;
            if ((m & 1U) == 0U && m / 2U >= 1U && m / 2U <= limit)
                inc = true;
            if (inc)
                s = s + p2[k - 1U];
            cu[k] = s;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cu;
        cu = t;
    }
    /* p1 holds row N */
    seq_t res = (seq_t)0;
    for (size_t k = 0U; k + 2U <= N; ++k)
        res = res + p1[k] * p1[k + 2U];
    mem_free(p2);
    mem_free(p1);
    mem_free(cu);
    return res;
}
