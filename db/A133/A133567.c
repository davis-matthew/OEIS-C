/*
 * A133567  A007318 * A133566.
 * https://oeis.org/A133567
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,k) = C(r,k) + [k odd]*C(r,k+1), 0 <= k <= r, read by rows
 *            (A007318 * A133566)
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"

seq_t a(idx_t n) {
    idx_t m = n - 1;
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= m)
        r++;
    idx_t k = m - r * (r + 1) / 2;
    seq_t res = binomial(r, k);
    if ((k & 1) && k + 1 <= r)
        res += binomial(r, k + 1);
    return res;
}
