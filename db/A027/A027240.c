/*
 * A027240  a(n) = Sum_{k=0..n-1} T(n,k) * T(n,k+1), with T given by A026769.
 * https://oeis.org/A027240
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-1} T(n,k)*T(n,k+1), T = A026769 triangle
 *            (computed row by row)
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 15, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t w = (size_t)n + 2;
    seq_t *p2 = mem_new(seq_t, w); /* row r-2 */
    seq_t *p1 = mem_new(seq_t, w); /* row r-1 */
    seq_t *cu = mem_new(seq_t, w); /* row r   */
    p1[0] = 1; /* row 0 */
    for (idx_t r = 1; r <= n; ++r) {
        for (idx_t k = 0; k <= r; ++k) {
            seq_t v;
            if (k == 0 || k == r) v = 1;
            else if (r == 2 && k == 1) v = 2;
            else if (r >= 3 && k <= (r - 1) / 2)
                v = p1[k - 1] + p2[k - 1] + p1[k];
            else
                v = p1[k - 1] + p1[k];
            cu[k] = v;
        }
        seq_t *t = p2; p2 = p1; p1 = cu; cu = t;
    }
    seq_t s = 0;
    for (idx_t k = 0; k < n; ++k)
        s += p1[k] * p1[k + 1];
    mem_free(p2);
    mem_free(p1);
    mem_free(cu);
    return s;
}
