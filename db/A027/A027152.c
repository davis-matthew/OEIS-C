/*
 * A027152  T(n,0) + T(n,1) + ... + T(n,[ n/2 ]), T given by A027144.
 * https://oeis.org/A027152
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..floor(n/2)} T(n,k), T = A027144 (T(0,0)=1,
 *            T(n,0)=1, T(1,1)=2, row recurrences as in A027144)
 * Range:     u8 n <= 7, u16 n <= 13, u32 n <= 26, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 29 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    size_t sz = N + 2;
    seq_t *pp = mem_new(seq_t, sz); /* row r-2 */
    seq_t *p  = mem_new(seq_t, sz); /* row r-1 */
    seq_t *c  = mem_new(seq_t, sz); /* row r   */
    seq_t *t;
    size_t r, k;

    pp[0] = 1;            /* row 0 */
    p[0] = 1; p[1] = 2;   /* row 1 */
    /* handle by treating current "row" holder */
    seq_t *cur;
    if (N == 0) {
        cur = pp;
    } else if (N == 1) {
        cur = p;
    } else {
        /* rotate so that pp = row0, p = row1, compute rows 2..N into c */
        for (r = 2; r <= N; ++r) {
            bool even_n = (r % 2 == 0);
            c[0] = 1;
            for (k = 1; k <= r; ++k) {
                if (k == r) {
                    if (even_n) c[k] = p[k - 1];
                    else c[k] = p[k - 1] + c[k - 1];
                } else if (k % 2 == 1) {
                    if (even_n) c[k] = pp[k - 1] + p[k - 1] + p[k];
                    else c[k] = c[k - 1] + p[k - 1] + p[k];
                } else {
                    c[k] = p[k - 1] + p[k];
                }
            }
            t = pp; pp = p; p = c; c = t;
        }
        cur = p;
    }

    seq_t sum = 0;
    for (k = 0; k <= N / 2; ++k) sum += cur[k];

    mem_free(pp);
    mem_free(p);
    mem_free(c);
    return sum;
}
