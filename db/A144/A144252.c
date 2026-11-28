/*
 * A144252  Eigentriangle, row sums = A144251 shifted, right border = A144251.
 * https://oeis.org/A144252
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A054142(n,k)*A144251(k) = binomial(2n-k,k)*b(k), where
 *            b = A144251 is b(0)=1, b(m+1) = Sum_{k=0..m}
 *            binomial(2m-k,k)*b(k); a(n) is the row-major flattening of T
 * Range:     u8 n <= 18, u16 n <= 41, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   binomial, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/binomial.h"
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t r = 0;
    while (n >= r + 1) {
        n -= r + 1;
        r++;
    }
    idx_t k = n;
    seq_t *b = mem_new(seq_t, (size_t)r + 1);
    b[0] = 1;
    for (idx_t m = 0; m < r; m++) {
        seq_t s = 0;
        for (idx_t j = 0; j <= m; j++) {
            s += binomial(2 * m - j, j) * b[j];
        }
        b[m + 1] = s;
    }
    seq_t res = binomial(2 * r - k, k) * b[k];
    mem_free(b);
    return res;
}
