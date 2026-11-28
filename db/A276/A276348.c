/*
 * A276348  a(n) = the smallest number k such that k*n is a number with a
 *          string of 1's followed by a string of 0's.
 * https://oeis.org/A276348
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   n = 2^b 5^c m, gcd(m,10) = 1, q = least with 9m | 10^q - 1, d = max(b,c) or 1 if b = c = 0:
 *            a(n) = (10^q - 1)/9 * 10^d / n (exact)
 * Range:     u8 n <= 2, u16 n <= 6, u32 n <= 16, u64 n <= 22, u128 n <= 46,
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
    uint64_t m = (uint64_t)n, b = 0, c = 0;
    while (m % 2 == 0) { m /= 2; b++; }
    while (m % 5 == 0) { m /= 5; c++; }
    uint64_t M9 = 9 * m, r = 10 % M9, q = 1;
    while (r != 1 % M9) { r = (unsigned __int128)r * 10 % M9; q++; }
    uint64_t d = (b > c ? b : c);
    if (d == 0) d = 1;
    bn v = {0}, D = {0}, Q = {0};
    bn_set_u64(&v, 0);
    for (uint64_t i = 0; i < q; i++) { bn_mul_u32(&v, 10); bn_add_u64(&v, 1); }
    for (uint64_t i = 0; i < d; i++) bn_mul_u32(&v, 10);
    bn_set_u64(&D, (uint64_t)n);
    bn_divmod(&Q, NULL, &v, &D);
    seq_t s = bn_to_seq(&Q);
    bn_free(&v); bn_free(&D); bn_free(&Q);
    return s;
}
