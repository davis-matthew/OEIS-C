/*
 * A027145  a(n) = A027144(2n, n).
 * https://oeis.org/A027145
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A027144(2n, n) = T(2n, n), where T is the triangle with
 *            T(n,0)=1, T(1,1)=2, and the row recurrences of A027144; computed
 *            by DP over rows 0..2n (columns <= n only)
 * Range:     u8 n <= 3, u16 n <= 7, u32 n <= 13, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    idx_t r = 2 * n;
    idx_t sz = n + 2;
    seq_t *pp = mem_new(seq_t, sz);   /* row i-2 */
    seq_t *p  = mem_new(seq_t, sz);   /* row i-1 */
    seq_t *c  = mem_new(seq_t, sz);   /* row i   */
    pp[0] = 1;
    p[0] = 1;
    p[1] = 2;
    for (idx_t i = 2; i <= r; ++i) {
        bool even_n = (i % 2 == 0);
        idx_t lim = (i < n) ? i : n;
        c[0] = 1;
        for (idx_t col = 1; col <= lim; ++col) {
            if (col == i) {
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
    seq_t res = p[n];
    mem_free(pp);
    mem_free(p);
    mem_free(c);
    return res;
}
