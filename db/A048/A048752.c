/*
 * A048752  Mean integral divisors associated with A048751.
 * https://oeis.org/A048752
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = k^(d/2)/d for the n-th composite k with d = tau(k) | k^(d/2)
 *            (k^(d/2) = sqrt(k)^d when d is odd); exact
 * Range:     u8 n <= 4, u16 n <= 10, u32 n <= 24, u64 n <= 85, u128 n <= 255,
 *            big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

/* k qualifies iff v_q(d) <= v_q(k) d / 2 for every prime q | d */
static int ok(uint64_t k, uint64_t *dd)
{
    uint64_t pr[64], ex[64], m = k, d = 1;
    int c = 0;
    for (uint64_t p = 2; p * p <= m; p++)
        if (m % p == 0) { pr[c] = p; ex[c] = 0; while (m % p == 0) { m /= p; ex[c]++; } d *= ex[c] + 1; c++; }
    if (m > 1) { pr[c] = m; ex[c] = 1; d *= 2; c++; }
    if (c == 1 && ex[0] == 1) return 0;          /* prime */
    uint64_t t = d;
    for (uint64_t q = 2; q * q <= t || t > 1; q++) {
        if (q * q > t) q = t;
        if (t % q) continue;
        uint64_t v = 0;
        while (t % q == 0) { t /= q; v++; }
        uint64_t vk = 0;
        for (int i = 0; i < c; i++) if (pr[i] == q) vk = ex[i];
        if (2 * v > vk * d) return 0;
    }
    *dd = d;
    return 1;
}

seq_t a(idx_t n)
{
    static uint64_t at = 0, k = 3;
    uint64_t d = 0;
    if ((uint64_t)n <= at) { at = 0; k = 3; }
    while (at < (uint64_t)n) { k++; if (ok(k, &d)) at++; }
    ok(k, &d);
    bn x = {0}, dv = {0}, q = {0};
    if (d % 2 == 0) bn_pow_u64(&x, k, d / 2);
    else { uint64_t s = 1; while ((s + 1) * (s + 1) <= k) s++; bn_pow_u64(&x, s, d); }
    bn_set_u64(&dv, d);
    bn_divmod(&q, NULL, &x, &dv);
    seq_t v = bn_to_seq(&q);
    bn_free(&x); bn_free(&dv); bn_free(&q);
    return v;
}
