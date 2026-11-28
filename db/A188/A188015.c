/*
 * A188015  Positions of 0 in A188014; complement of A188016.
 * https://oeis.org/A188015
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that A188014(k) = 0, where A188014(k) =
 *            floor(k*r) - floor((k-4)*r) - 6, r = (1+sqrt(5))/2; found by a
 *            linear scan
 * Range:     u8 n <= 82, u16 n <= 82, u32 n <= 82, u64 n <= 82, u128 n <= 82,
 *            big any n
 * Validated: partial, pass, 82 terms through n = 82 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <math.h>

typedef unsigned __int128 A188015_u128;

static uint64_t A188015_isqrt(A188015_u128 x)
{
    uint64_t s = (uint64_t)sqrt((double)x);
    while ((A188015_u128)s * s > x) s--;
    while ((A188015_u128)(s + 1) * (s + 1) <= x) s++;
    return s;
}

/* floor(k*phi) for k >= 0, exact */
static int64_t A188015_floor_phi(uint64_t k)
{
    A188015_u128 x = (A188015_u128)5 * k * k;
    return (int64_t)(((A188015_u128)k + A188015_isqrt(x)) / 2);
}

/* floor(k*phi) for signed k */
static int64_t A188015_fl(int64_t k)
{
    if (k >= 0) return A188015_floor_phi((uint64_t)k);
    return -(A188015_floor_phi((uint64_t)(-k)) + 1);
}

static bool A188015_is_zero(int64_t m)
{
    return A188015_fl(m) - A188015_fl(m - 4) - 6 == 0;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    int64_t m = 0;
    while (count < (uint64_t)n) {
        m++;
        if (A188015_is_zero(m)) count++;
    }
    return (seq_t)m;
}
