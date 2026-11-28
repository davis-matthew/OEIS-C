/*
 * A184291  Table read by antidiagonals: T(n,k) = number of distinct n X k
 *          toroidal 0..5 arrays.
 * https://oeis.org/A184291
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = (1/(nk)) Sum_{c|n} Sum_{d|k} phi(c) phi(d) 6^(nk/lcm(c,d)); antidiagonal s lists
 *            T(s-k+1, k), k = 1..s (exact)
 * Range:     u8 n <= 4, u16 n <= 11, u32 n <= 23, u64 n <= 48, u128 n <= 96,
 *            big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static uint64_t phi(uint64_t m)
{
    uint64_t r = m;
    for (uint64_t p = 2; p * p <= m; p++) if (m % p == 0) { while (m % p == 0) m /= p; r -= r / p; }
    if (m > 1) r -= r / m;
    return r;
}
static uint64_t g64(uint64_t x, uint64_t y) { while (y) { uint64_t t = x % y; x = y; y = t; } return x; }

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, s = 1;
    while (s * (s + 1) / 2 < N) s++;
    uint64_t k = N - s * (s - 1) / 2, n = s - k + 1;
    bn sum = {0}, t = {0}, D = {0}, q = {0};
    bn_set_u64(&sum, 0);
    for (uint64_t c = 1; c <= n; c++) {
        if (n % c) continue;
        for (uint64_t d = 1; d <= k; d++) {
            if (k % d) continue;
            uint64_t l = c / g64(c, d) * d;
            bn_pow_u64(&t, 6, n * k / l);
            bn_mul_u64(&t, phi(c) * phi(d));
            bn_add(&sum, &sum, &t);
        }
    }
    bn_set_u64(&D, n * k);
    bn_divmod(&q, NULL, &sum, &D);
    seq_t v = bn_to_seq(&q);
    bn_free(&sum); bn_free(&t); bn_free(&D); bn_free(&q);
    return v;
}
