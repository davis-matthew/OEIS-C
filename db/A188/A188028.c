/*
 * A188028  Positions of 0 in A188027; complement of A188029.
 * https://oeis.org/A188028
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A188027(m) = 0, where A188027(m) =
 *            floor(m*r) - floor((m-9)*r) - 14, r = (1+sqrt(5))/2 (found by
 *            scanning m upward with exact integer floors)
 * Range:     u8 n <= 71, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static uint64_t A188028_isqrt(uint64_t x)
{
    uint64_t s = (uint64_t)sqrtl((long double)x);
    while (s * s > x) s--;
    while ((s + 1) * (s + 1) <= x) s++;
    return s;
}

/* floor(m*r) for m >= 0 */
static int64_t A188028_fl(uint64_t m)
{
    uint64_t s = A188028_isqrt(5 * m * m);
    return (int64_t)((m + s) / 2);
}

static int64_t A188028_flsigned(int64_t m)
{
    if (m >= 0) return A188028_fl((uint64_t)m);
    return -(A188028_fl((uint64_t)(-m)) + 1);
}

seq_t a(idx_t n)
{
    uint64_t cnt = 0;
    uint64_t m = 0;
    while (cnt < (uint64_t)n) {
        m++;
        int64_t v = A188028_flsigned((int64_t)m) - A188028_flsigned((int64_t)m - 9) - 14;
        if (v == 0) cnt++;
    }
    return (seq_t)m;
}
