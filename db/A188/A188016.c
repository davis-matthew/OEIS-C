/*
 * A188016  Positions of 1 in A188014; complement of A188015.
 * https://oeis.org/A188016
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A188014, where A188014(m) =
 *            floor(m*r) - floor((m-4)*r) - 6, r=(1+sqrt(5))/2; found by a
 *            linear scan over m
 * Range:     u8 n <= 80, u16 n <= 80, u32 n <= 80, u64 n <= 80, u128 n <= 80,
 *            big any n
 * Validated: partial, pass, 80 terms through n = 80 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <math.h>

static uint64_t A188016_isqrt(unsigned __int128 x)
{
    uint64_t s = (uint64_t)sqrt((double)x);
    while ((unsigned __int128)s * s > x) s--;
    while ((unsigned __int128)(s + 1) * (s + 1) <= x) s++;
    return s;
}

/* floor(k*r) for k >= 0: floor((k + isqrt(5k^2)) / 2) */
static int64_t A188016_fphi(uint64_t k)
{
    unsigned __int128 sq = (unsigned __int128)k * k * 5;
    uint64_t s = A188016_isqrt(sq);
    return (int64_t)((k + s) / 2);
}

static int A188016_bit(uint64_t m)
{
    int64_t f1 = A188016_fphi(m);
    int64_t f2;
    if (m >= 4) {
        f2 = A188016_fphi(m - 4);
    } else {
        f2 = -(A188016_fphi(4 - m) + 1);
    }
    return (f1 - f2 - 6) == 1;
}

seq_t a(idx_t n)
{
    uint64_t cnt = 0;
    uint64_t m = 0;
    uint64_t target = (uint64_t)n;
    while (cnt < target) {
        m++;
        if (A188016_bit(m)) cnt++;
    }
    return (seq_t)m;
}
