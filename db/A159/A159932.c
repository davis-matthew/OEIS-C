/*
 * A159932  a(m) = the product of the terms in row m of triangle A159931.
 * https://oeis.org/A159932
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = product of row n of A159931; row 1 = (1), and for m >= 2,
 *            row m has T(m,k) = T(m-1,k) + a(m-1) for k < m and T(m,m) =
 *            a(m-1). a(1) = 1
 * Range:     u8 n <= 3, u16 n <= 3, u32 n <= 4, u64 n <= 4, u128 n <= 5,
 *            big any n
 * Validated: partial, pass, 5 terms through n = 5 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    if (n <= 1) return (seq_t)1;
    seq_t *r = mem_new(seq_t, (size_t)n + 1);
    seq_t P = (seq_t)1;
    r[0] = (seq_t)1;
    for (idx_t m = 2; m <= n; ++m) {
        seq_t prod = (seq_t)1;
        for (idx_t i = 0; i + 1 < m; ++i) {
            r[i] = r[i] + P;
            prod = prod * r[i];
        }
        r[m - 1] = P;
        prod = prod * P;
        P = prod;
    }
    mem_free(r);
    return P;
}
