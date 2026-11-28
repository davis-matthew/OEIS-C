/*
 * A027149  a(n) = A027144(2n-1, n-2).
 * https://oeis.org/A027149
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A027144(2n-1, n-2), rows and columns of A027144 counted
 *            from 0; computed by the row recurrence of A027144, keeping only
 *            columns 0..n-2
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 14, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t R = 2 * n - 1;
    idx_t K = n - 2;
    size_t w = (size_t)K + 2;
    seq_t *pp = mem_new(seq_t, w);   /* row r-2 */
    seq_t *p  = mem_new(seq_t, w);   /* row r-1 */
    seq_t *c  = mem_new(seq_t, w);   /* row r   */
    pp[0] = 1;
    p[0] = 1;
    p[1] = 2;
    for (idx_t r = 2; r <= R; ++r) {
        bool even_n = (r % 2 == 0);
        idx_t lim = (r < K) ? r : K;
        c[0] = 1;
        for (idx_t col = 1; col <= lim; ++col) {
            if (col == r) {
                if (even_n) c[col] = p[col - 1];
                else c[col] = p[col - 1] + c[col - 1];
            } else if (col % 2 == 1) {
                if (even_n) c[col] = pp[col - 1] + p[col - 1] + p[col];
                else c[col] = c[col - 1] + p[col - 1] + p[col];
            } else {
                c[col] = p[col - 1] + p[col];
            }
        }
        seq_t *t = pp;
        pp = p;
        p = c;
        c = t;
    }
    seq_t res = p[K];
    mem_free(pp);
    mem_free(p);
    mem_free(c);
    return res;
}
