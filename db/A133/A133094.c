/*
 * A133094  A007318 * A133080 * A097806, as infinite lower triangular
 *          matrices.
 * https://oeis.org/A133094
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=k..min(n,k+2)} C(n-1,j-1)*M(j,k), with M =
 *            A133080*A097806, M(j,k) = [k==j or k==j-1] + [j even]*[k==j-1 or
 *            k==j-2]; a(n) read by rows, 1<=k<=r
 * Range:     u8 n <= 48, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"

static seq_t A133094_bc(idx_t j, idx_t c) {
    seq_t v = 0;
    if (c == j || c + 1 == j) v += 1;
    if ((j & 1u) == 0 && (c + 1 == j || c + 2 == j)) v += 1;
    return v;
}

seq_t a(idx_t n) {
    idx_t r = 1;
    idx_t rem = n; /* 1-based position within the triangle */
    while (rem > r) {
        rem -= r;
        r++;
    }
    idx_t c = rem;
    seq_t res = 0;
    for (idx_t j = c; j <= c + 2 && j <= r; j++) {
        seq_t m = A133094_bc(j, c);
        if (m == 0) continue;
        res += binomial(r - 1, j - 1) * m;
    }
    return res;
}
