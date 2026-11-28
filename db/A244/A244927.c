/*
 * A244927  Least positive number k such that k*n written in base 10 is either
 *          a repunit or of the form 1111....0000.
 * https://oeis.org/A244927
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   n = 2^x 5^y m, gcd(m,10) = 1: the least repunit-type multiple is R_e 10^max(x,y) with
 *            e the least with 9m | 10^e - 1; a(n) = R_e 10^max(x,y) / n (exact)
 * Range:     u8 n <= 6, u16 n <= 8, u32 n <= 16, u64 n <= 22, u128 n <= 46,
 *            big any n
 * Validated: full, pass, 1016 terms through n = 1016 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n, x = 0, y = 0;
    while (m % 2 == 0) { m /= 2; x++; }
    while (m % 5 == 0) { m /= 5; y++; }
    uint64_t M9 = 9 * m, r = 10 % M9, e = 1;
    while (r != 1 % M9) { r = (unsigned __int128)r * 10 % M9; e++; }
    bn v = {0}, d = {0}, q = {0};
    bn_set_u64(&v, 0);
    for (uint64_t i = 0; i < e; i++) { bn_mul_u32(&v, 10); bn_add_u64(&v, 1); }
    for (uint64_t i = 0; i < (x > y ? x : y); i++) bn_mul_u32(&v, 10);
    bn_set_u64(&d, (uint64_t)n);
    bn_divmod(&q, NULL, &v, &d);
    seq_t s = bn_to_seq(&q);
    bn_free(&v); bn_free(&d); bn_free(&q);
    return s;
}
