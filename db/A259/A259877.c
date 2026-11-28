/*
 * A259877  If n is even then a(n) = n!/( 2^(n/2)*(n/2)! ), otherwise a(n) =
 *          n!/( 3*2^((n-1)/2)*((n-3)/2)! ).
 * https://oeis.org/A259877
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   even n: n!/(2^(n/2) (n/2)!) = (n-1)!!; odd n: n!/(3 2^((n-1)/2) ((n-3)/2)!) (exact)
 * Range:     u8 n <= 8, u16 n <= 12, u32 n <= 20, u64 n <= 32, u128 n <= 56,
 *            big any n
 * Validated: full, pass, 500 terms through n = 501 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    bn x = {0}, d = {0}, q = {0};
    bn_set_u64(&x, 1); bn_set_u64(&d, 1);
    for (uint64_t i = 2; i <= N; i++) bn_mul_u64(&x, i);
    if (N % 2 == 0) {
        for (uint64_t i = 2; i <= N / 2; i++) bn_mul_u64(&d, i);
        bn_shl(&d, (int)(N / 2));
    } else {
        for (uint64_t i = 2; i <= (N - 3) / 2; i++) bn_mul_u64(&d, i);
        bn_mul_u32(&d, 3);
        bn_shl(&d, (int)((N - 1) / 2));
    }
    bn_divmod(&q, NULL, &x, &d);
    seq_t v = bn_to_seq(&q);
    bn_free(&x); bn_free(&d); bn_free(&q);
    return v;
}
