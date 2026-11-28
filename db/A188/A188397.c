/*
 * A188397  Positions of 1 in A188395; complement of A188396.
 * https://oeis.org/A188397
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A188395, where A188395(m) =
 *            floor((m+4)*r) - floor(m*r) - 2 with r = 1/sqrt(2); computed by
 *            a scan over m
 * Range:     u8 n <= 212, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A188397_fl(uint64_t m)
{
    /* floor(m/sqrt(2)) = isqrt(floor(m^2/2)) */
    uint64_t x = (m * m) / 2;
    uint64_t s = (uint64_t)__builtin_sqrt((double)x);
    while (s * s > x) s--;
    while ((s + 1) * (s + 1) <= x) s++;
    return s;
}

seq_t a(idx_t n)
{
    uint64_t cnt = 0, m = 0;
    uint64_t prev = A188397_fl(1);
    uint64_t f4[5];
    (void)prev;
    (void)f4;
    while (cnt < (uint64_t)n)
    {
        m++;
        if (A188397_fl(m + 4) - A188397_fl(m) - 2 == 1)
            cnt++;
    }
    return (seq_t)m;
}
