/*
 * A201106  a(n) = binomial(n^2,3)/(2*n).
 * https://oeis.org/A201106
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = C(n^2,3)/(2n) = (n-1) n (n^3+n^2-2n-2)/12 (exact)
 * Range:     u8 n <= 5, u16 n <= 15, u32 n <= 138, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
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
    if (N < 2) return 0;
    bn x = {0};
    bn_set_u64(&x, N - 1);
    bn_mul_u64(&x, N);
    bn_mul_u64(&x, N * N * N + N * N - 2 * N - 2);
    bn_divmod_u32(&x, 12);
    seq_t v = bn_to_seq(&x);
    bn_free(&x);
    return v;
}
