/*
 * A118008  Triangle, rows = inverse binomial transforms of A118007 diagonals.
 * https://oeis.org/A118008
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, more
 * Formula:   T(n,k) = Sum_{j=0..k} (-1)^(k-j)*binomial(k,j)*P_n(j+1), where
 *            P_0(x)=2, P_1(x)=x+2, P_d(x)=(x+2)*P_{d-1}(x)-P_{d-2}(x); a(n)
 *            lists T by rows
 * Range:     u8 n <= 15, u16 n <= 20, u32 n <= 20, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        ++r;
    idx_t k = n - r * (r + 1) / 2;

    seq_t *v = mem_new(seq_t, (size_t)k + 1);
    for (idx_t j = 0; j <= k; ++j) {
        seq_t x = (seq_t)j + 1;
        seq_t pp = (seq_t)2;
        seq_t p = x + 2;
        seq_t val;
        if (r == 0) {
            val = pp;
        } else {
            for (idx_t i = 2; i <= r; ++i) {
                seq_t cur = (x + 2) * p - pp;
                pp = p;
                p = cur;
            }
            val = p;
        }
        v[j] = val;
    }
    /* k-th forward difference at start (inverse binomial transform) */
    for (idx_t s = 1; s <= k; ++s) {
        for (idx_t i = k; i >= s; --i) {
            v[i] = v[i] - v[i - 1];
        }
    }
    seq_t res = v[k];
    mem_free(v);
    return res;
}
