/*
 * A254055  Square array: A(row,col) = A003602(A254051(row,col)), read by
 *          antidiagonals A(1,1), A(1,2), A(2,1), A(1,3), A(2,2), A(3,1), ...
 * https://oeis.org/A254055
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A(r,c) = A003602(x), x = (1 + 3^(r-1) (2 floor(3c/2) - 1))/2, A003602(x) = (odd part of x + 1)/2;
 *            antidiagonals A(1,1), A(1,2), A(2,1), ... (exact)
 * Range:     u8 n <= 33, u16 n <= 76, u32 n <= 251, u64 n <= 945,
 *            u128 n <= 3567, big any n
 * Validated: full, pass, 10440 terms through n = 10440 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, d = 1;
    while (d * (d + 1) / 2 < N) d++;
    uint64_t off = N - d * (d - 1) / 2, r = off, c = d - off + 1;
    bn x = {0};
    bn_pow_u64(&x, 3, r - 1);
    bn_mul_u64(&x, 2 * (3 * c / 2) - 1);
    bn_add_u64(&x, 1); bn_shr(&x, 1);
    bn_shr(&x, bn_ctz(&x));
    bn_add_u64(&x, 1); bn_shr(&x, 1);
    seq_t v = bn_to_seq(&x);
    bn_free(&x);
    return v;
}
