/*
 * A076943  Smallest k > 0 such that n*k + 1 is an n-th power.
 * https://oeis.org/A076943
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nice, nonn
 * Formula:   a(n) = (m^n - 1)/n for the least m >= 2 with m^n == 1 (mod n); a(1) = 1 (exact)
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 10, u64 n <= 16, u128 n <= 28,
 *            big any n
 * Validated: full, pass, 150 terms through n = 150 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static uint64_t pw(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    b %= m;
    while (e) { if (e & 1) r = (unsigned __int128)r * b % m; b = (unsigned __int128)b * b % m; e >>= 1; }
    return r;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N == 1) return 1;
    uint64_t m = 2;
    while (pw(m, N, N) != 1 % N) m++;
    bn x = {0}, d = {0}, q = {0};
    bn_pow_u64(&x, m, N);
    bn_sub_u64(&x, 1);
    bn_set_u64(&d, N);
    bn_divmod(&q, NULL, &x, &d);
    seq_t v = bn_to_seq(&q);
    bn_free(&x); bn_free(&d); bn_free(&q);
    return v;
}
