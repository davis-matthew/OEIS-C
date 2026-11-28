/*
 * A047917  Triangular array read by rows: a(n,k) = phi(n/k)*(n/k)^k*k!/n if
 *          k|n else 0 (1<=k<=n).
 * https://oeis.org/A047917
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl, nice, easy
 * Formula:   T(r,k) = phi(r/k) (r/k)^k k!/r if k | r, else 0 (exact)
 * Range:     u8 n <= 27, u16 n <= 54, u32 n <= 104, u64 n <= 252,
 *            u128 n <= 665, big any n
 * Validated: full, pass, 7875 terms through n = 7875 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, r = 1;
    while (r * (r + 1) / 2 < N) r++;
    uint64_t k = N - r * (r - 1) / 2;
    if (r % k) return 0;
    uint64_t m = r / k, ph = m, t = m;
    for (uint64_t p = 2; p * p <= t; p++)
        if (t % p == 0) { while (t % p == 0) t /= p; ph -= ph / p; }
    if (t > 1) ph -= ph / t;
    bn x = {0}, d = {0}, q = {0};
    bn_pow_u64(&x, m, k);
    bn_mul_u64(&x, ph);
    for (uint64_t i = 2; i <= k; i++) bn_mul_u64(&x, i);
    bn_set_u64(&d, r);
    bn_divmod(&q, NULL, &x, &d);
    seq_t v = bn_to_seq(&q);
    bn_free(&x); bn_free(&d); bn_free(&q);
    return v;
}
