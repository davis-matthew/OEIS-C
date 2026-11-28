/*
 * A181714  Numbers k such that A181712(k) = 1.
 * https://oeis.org/A181714
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with floor(3k*phi) - floor(2k*phi) -
 *            floor(k*phi) = 1, phi=(1+sqrt(5))/2; found by scanning k with
 *            integer square roots
 * Range:     u8 n <= 126, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static __uint128_t A181714_isqrt(__uint128_t x)
{
    __uint128_t lo = 0, hi = (((__uint128_t)1) << 64) - 1, mid, ans = 0;
    while (lo <= hi) {
        mid = (lo + hi) >> 1;
        if (mid * mid <= x) {
            ans = mid;
            lo = mid + 1;
        } else {
            if (mid == 0) break;
            hi = mid - 1;
        }
    }
    return ans;
}

static int A181714_is_one(__uint128_t k)
{
    __uint128_t f  = A181714_isqrt(5 * k * k);
    __uint128_t f3 = A181714_isqrt(45 * k * k);
    __uint128_t w1 = (3 * k + f3) >> 1;
    __uint128_t w2 = k + f;
    __uint128_t w3 = (k + f) >> 1;
    return (w1 - w2 - w3) == 1;
}

seq_t a(idx_t n)
{
    __uint128_t k = 0;
    idx_t cnt = 0;
    while (cnt < n) {
        k++;
        if (A181714_is_one(k)) cnt++;
    }
    return (seq_t)k;
}
