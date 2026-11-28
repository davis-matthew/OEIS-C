/*
 * A398698  a(n) = numerator(Sum_{k=1..n} sigma(floor(n/k))/floor(n/k)), where
 *          sigma(n) = A000203(n) is the sum of divisors of n.
 * https://oeis.org/A398698
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac, easy, changed
 * Formula:   a(n) = numerator(Sum_{k=1..n} sigma(m)/m, m = floor(n/k)), summed over the distinct m with
 *            their multiplicities over L = lcm of those m (bignums), then reduced once
 * Range:     u8 n <= 6, u16 n <= 21, u32 n <= 58, u64 n <= 214,
 *            u128 n <= 1005, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/bignum.h"

static uint64_t A398698_g(uint64_t x, uint64_t y) { while (y) { uint64_t t = x % y; x = y; y = t; } return x; }

static uint64_t A398698_sig(uint64_t n)
{
    uint64_t s = 0;
    for (uint64_t d = 1; d * d <= n; d++) if (n % d == 0) { s += d; if (d != n / d) s += n / d; }
    return s;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    bn L = {0}, S = {0}, t = {0}, G = {0}, q = {0}, r = {0};
    bn_set_u64(&L, 1);
    for (uint64_t cur = 1; cur <= N; cur = N / (N / cur) + 1) {
        uint64_t m = N / cur;
        uint64_t g = A398698_g(m, bn_mod_u32(&L, (uint32_t)m));
        bn_mul_u64(&L, m / g);
    }
    bn_set_u64(&S, 0);
    for (uint64_t cur = 1; cur <= N; ) {
        uint64_t m = N / cur, nxt = N / m + 1;
        bn_copy(&t, &L); bn_divmod_u32(&t, (uint32_t)m);
        bn_mul_u64(&t, A398698_sig(m)); bn_mul_u64(&t, nxt - cur);
        bn_add(&S, &S, &t);
        cur = nxt;
    }
    bn_gcd(&G, &S, &L);
    bn_divmod(&q, &r, &S, &G);
    seq_t res = bn_to_seq(&q);
    bn_free(&L); bn_free(&S); bn_free(&t); bn_free(&G); bn_free(&q); bn_free(&r);
    return res;
}
