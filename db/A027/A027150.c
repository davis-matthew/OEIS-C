/*
 * A027150  a(n) = A027144(n, floor(n/2)).
 * https://oeis.org/A027150
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A027144(n, floor(n/2)); computed by the row recurrence of
 *            A027144 (T(n,0)=1, T(1,1)=2, ...)
 * Range:     u8 n <= 7, u16 n <= 14, u32 n <= 26, u64 n <= 29, u128 n <= 29,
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
    idx_t k = n / 2;
    if (n == 0) return (seq_t)1;
    if (n == 1) return (seq_t)1;

    seq_t *pp = mem_new(seq_t, n + 2);
    seq_t *p  = mem_new(seq_t, n + 2);
    seq_t *c  = mem_new(seq_t, n + 2);

    pp[0] = 1;
    p[0] = 1;
    p[1] = 2;

    for (idx_t r = 2; r <= n; ++r) {
        bool even_n = (r % 2 == 0);
        c[0] = 1;
        for (idx_t col = 1; col <= r; ++col) {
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

    seq_t res = p[k];
    mem_free(pp);
    mem_free(p);
    mem_free(c);
    return res;
}
