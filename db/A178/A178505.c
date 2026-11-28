/*
 * A178505  Decimal form of the period of 1/n for n such that gcd(n,10)=1.
 *          Leading zeros are suppressed.
 * https://oeis.org/A178505
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = (10^L - 1)/m for the n-th m > 1 coprime to 10, L = ord_m(10) (exact)
 * Range:     u8 n <= 1, u16 n <= 1, u32 n <= 5, u64 n <= 8, u128 n <= 17,
 *            big any n
 * Validated: full, pass, 406 terms through n = 406 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t idx)
{
    uint64_t m = 1, c = 0;                          /* n-th number > 1 coprime to 10: 3, 7, 9, 11, ... */
    while (c < (uint64_t)idx) { m++; if (m % 2 && m % 5) c++; }
    uint64_t L = 1, r = 10 % m;
    while (r != 1 % m) { r = r * 10 % m; L++; }
    bn x = {0}, d = {0}, q = {0};
    bn_pow_u64(&x, 10, L); bn_sub_u64(&x, 1);
    bn_set_u64(&d, m);
    bn_divmod(&q, NULL, &x, &d);
    seq_t v = bn_to_seq(&q);
    bn_free(&x); bn_free(&d); bn_free(&q);
    return v;
}
