/*
 * A027156  Self-convolution of array T given by A027144.
 * https://oeis.org/A027156
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n+1} T(n+1,k)*T(n+1,n+1-k), where T is the
 *            triangle of A027144 (T(n,0)=1, T(1,1)=2, with the A027144
 *            recurrences); computed by row DP
 * Range:     u8 n <= 2, u16 n <= 5, u32 n <= 12, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = n + 1;
    seq_t *pp = mem_new(seq_t, 1);
    pp[0] = 1;
    seq_t *p = mem_new(seq_t, 2);
    p[0] = 1;
    p[1] = 2;
    for (idx_t i = 2; i <= r; ++i) {
        seq_t *c = mem_new(seq_t, (size_t)(i + 1));
        c[0] = 1;
        bool even_n = (i % 2 == 0);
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
        mem_free(pp);
        pp = p;
        p = c;
    }
    seq_t sum = 0;
    for (idx_t k = 0; k <= r; ++k) {
        sum += p[k] * p[r - k];
    }
    mem_free(pp);
    mem_free(p);
    return sum;
}
