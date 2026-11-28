/*
 * A177826  Sub-triangle of A060187: even-indexed entries of even-indexed
 *          rows.
 * https://oeis.org/A177826
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = T(2m+1, 2j+1) where m(m+1)/2 <= n < (m+1)(m+2)/2, j = n -
 *            m(m+1)/2, and T is A060187 (Eulerian numbers of type B):
 *            T(r,1)=T(r,r)=1, T(r,k) = (2r-2k+1)*T(r-1,k-1) + (2k-1)*T(r-1,k)
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 22, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 35 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t m = 0;
    while ((idx_t)((m + 1) * (m + 2) / 2) <= n) ++m;
    idx_t j = n - m * (m + 1) / 2;
    idx_t k = 2 * j + 1;
    idx_t R = 2 * m + 1;

    seq_t *t = mem_new(seq_t, (size_t)(R + 2));
    t[1] = 1;
    for (idx_t i = 2; i <= R; ++i) {
        for (idx_t c = i; c >= 2; --c) {
            t[c] = (seq_t)(2 * i - 2 * c + 1) * t[c - 1] + (seq_t)(2 * c - 1) * t[c];
        }
        t[1] = 1;
    }
    seq_t res = t[k];
    mem_free(t);
    return res;
}
