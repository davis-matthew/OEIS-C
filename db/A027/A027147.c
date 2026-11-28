/*
 * A027147  a(n) = A027144(2n, n-2).
 * https://oeis.org/A027147
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A027144(2n, n-2), where A027144 is the triangle with
 *            T(n,0)=1, T(1,1)=2, and the row recurrences listed in A027144
 *            (computed by row DP)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 14, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t R = 2 * n;
    idx_t K = n - 2;
    idx_t sz = R + 2;
    seq_t *pp = mem_new(seq_t, sz);   /* row r-2 */
    seq_t *p  = mem_new(seq_t, sz);   /* row r-1 */
    seq_t *c  = mem_new(seq_t, sz);   /* row r   */

    pp[0] = 1;          /* row 0 */
    p[0] = 1;           /* row 1 */
    p[1] = 2;

    for (idx_t r = 2; r <= R; ++r) {
        bool even_n = (r % 2 == 0);
        c[0] = 1;
        for (idx_t col = 1; col <= r; ++col) {
            if (col == r) {
                if (even_n) c[col] = p[col - 1];
                else        c[col] = p[col - 1] + c[col - 1];
            } else if (col % 2 == 1) {
                if (even_n) c[col] = pp[col - 1] + p[col - 1] + p[col];
                else        c[col] = c[col - 1] + p[col - 1] + p[col];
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
