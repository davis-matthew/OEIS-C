/*
 * A027153  a(n) = Sum_{0<=j<=i<=n} A027144(i, j).
 * https://oeis.org/A027153
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} Sum_{j=0..i} T(i,j), where T is A027144 as a
 *            triangle with rows i = 0, 1, 2, ...; the code builds the rows by
 *            the A027144 recurrences and adds up every entry. a(0) = 1, a(1)
 *            = 4
 * Range:     u8 n <= 5, u16 n <= 11, u32 n <= 23, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t *pp = mem_new(seq_t, n + 3);   /* row i-2 */
    seq_t *p  = mem_new(seq_t, n + 3);   /* row i-1 */
    seq_t *c  = mem_new(seq_t, n + 3);   /* row i   */
    seq_t total = 1;

    pp[0] = 1;                           /* row 0 */
    if (n >= 1) {
        p[0] = 1;
        p[1] = 2;                        /* row 1 */
        total += 3;
    }
    for (idx_t r = 2; r <= n; ++r) {
        bool even_n = (r % 2 == 0);
        c[0] = 1;
        seq_t sum = 1;
        for (idx_t k = 1; k <= r; ++k) {
            seq_t v;
            if (k == r) {
                if (even_n) v = p[k - 1];
                else        v = p[k - 1] + c[k - 1];
            } else if (k % 2 == 1) {
                if (even_n) v = pp[k - 1] + p[k - 1] + p[k];
                else        v = c[k - 1] + p[k - 1] + p[k];
            } else {
                v = p[k - 1] + p[k];
            }
            c[k] = v;
            sum += v;
        }
        total += sum;
        seq_t *t = pp;
        pp = p;
        p = c;
        c = t;
    }
    mem_free(pp);
    mem_free(p);
    mem_free(c);
    return total;
}
