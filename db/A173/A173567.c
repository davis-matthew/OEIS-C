/*
 * A173567  Triangle T(n, k) = (f(k, n-k+1) + f(n-k+1, k))/2 where f(n, k) =
 *          (1/2)*Sum_{j=1..2*n} k^j, read by rows.
 * https://oeis.org/A173567
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = (f(k, n-k+1) + f(n-k+1, k))/2, f(m, x) = Sum_{j=1..2m} x^j; rows n >= 1 (exact)
 * Range:     u8 n <= 11, u16 n <= 24, u32 n <= 69, u64 n <= 157,
 *            u128 n <= 412, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static void f(bn *s, uint64_t m, uint64_t x)
{
    bn p = {0};
    bn_set_u64(s, 0); bn_set_u64(&p, 1);
    for (uint64_t j = 1; j <= 2 * m; j++) { bn_mul_u64(&p, x); bn_add(s, s, &p); }
    bn_free(&p);
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 1;
    while (n * (n + 1) / 2 < N) n++;
    uint64_t k = N - n * (n - 1) / 2;              /* row n >= 1, k = 1..n */
    bn s = {0}, t = {0};
    f(&s, k, n - k + 1); f(&t, n - k + 1, k);
    bn_add(&s, &s, &t); bn_shr(&s, 1);
    seq_t v = bn_to_seq(&s);
    bn_free(&s); bn_free(&t);
    return v;
}
