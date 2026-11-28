/*
 * A027148  a(n) = A027144(2n-1, n-1).
 * https://oeis.org/A027148
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A027144(2n-1, n-1), where A027144 is the triangle with
 *            T(n,0)=1, T(1,1)=2, and the row recurrences given in its
 *            definition; computed by row-by-row dynamic programming up to row
 *            2n-1
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 2 * n - 1;
    idx_t k = n - 1;
    idx_t sz = r + 2;
    seq_t *pp = mem_new(seq_t, sz);   /* row i-2 */
    seq_t *p = mem_new(seq_t, sz);    /* row i-1 */
    seq_t *c = mem_new(seq_t, sz);    /* row i   */
    pp[0] = 1;
    p[0] = 1;
    p[1] = 2;
    for (idx_t i = 2; i <= r; ++i) {
        bool even_n = (i % 2 == 0);
        c[0] = 1;
        for (idx_t col = 1; col <= i; ++col) {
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
    seq_t res = p[k];
    mem_free(pp);
    mem_free(p);
    mem_free(c);
    return res;
}
