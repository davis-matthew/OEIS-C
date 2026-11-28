/*
 * A027155  Greatest number in row n of array T given by A027144.
 * https://oeis.org/A027155
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = max_{0<=k<=n+1} T(n+1,k), where T is the triangle of
 *            A027144 (rows from 0; T(n,0)=1, T(1,1)=2, with the A027144
 *            recurrences), computed by row DP
 * Range:     u8 n <= 5, u16 n <= 12, u32 n <= 24, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 27 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t R = n + 1;
    seq_t *pp = mem_new(seq_t, R + 2);
    seq_t *p  = mem_new(seq_t, R + 2);
    seq_t *c  = mem_new(seq_t, R + 2);
    pp[0] = 1;
    p[0] = 1;
    p[1] = 2;
    seq_t best = 2;
    if (R >= 2) {
        for (idx_t r = 2; r <= R; ++r) {
            bool even_n = (r % 2 == 0);
            c[0] = 1;
            best = 1;
            for (idx_t k = 1; k <= r; ++k) {
                if (k == r) {
                    if (even_n) c[k] = p[k - 1];
                    else c[k] = p[k - 1] + c[k - 1];
                } else if (k % 2 == 1) {
                    if (even_n) c[k] = pp[k - 1] + p[k - 1] + p[k];
                    else c[k] = c[k - 1] + p[k - 1] + p[k];
                } else {
                    c[k] = p[k - 1] + p[k];
                }
                if (c[k] > best) best = c[k];
            }
            seq_t *t = pp;
            pp = p;
            p = c;
            c = t;
        }
    }
    mem_free(pp);
    mem_free(p);
    mem_free(c);
    return best;
}
