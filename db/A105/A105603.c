/*
 * A105603  Sylvester-Jacobsthal cyclotomic numbers.
 * https://oeis.org/A105603
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(1) = 1; a(n) = Prod_{d|n} f(d)^mu(n/d), f(d) = 2^d - 1 (d even), 2^d + 1 (d odd)
 *            (= |Phi_n(-2)| for n >= 3; exact)
 * Range:     u8 n <= 10, u16 n <= 18, u32 n <= 36, u64 n <= 66, u128 n <= 130,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static int mobius(uint64_t m)
{
    int r = 1;
    for (uint64_t p = 2; p * p <= m; p++)
        if (m % p == 0) { m /= p; if (m % p == 0) return 0; r = -r; }
    return m > 1 ? -r : r;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N == 1) return 1;
    bn num = {0}, den = {0}, f = {0}, q = {0};
    bn_set_u64(&num, 1); bn_set_u64(&den, 1);
    for (uint64_t d = 1; d <= N; d++) {
        if (N % d) continue;
        int mu = mobius(N / d);
        if (!mu) continue;
        bn_pow_u64(&f, 2, d);
        if (d % 2 == 0) bn_sub_u64(&f, 1); else bn_add_u64(&f, 1);
        if (mu > 0) bn_mul(&num, &num, &f); else bn_mul(&den, &den, &f);
    }
    bn_divmod(&q, NULL, &num, &den);
    seq_t v = bn_to_seq(&q);
    bn_free(&num); bn_free(&den); bn_free(&f); bn_free(&q);
    return v;
}
