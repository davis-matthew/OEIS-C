/*
 * A049738  a(n) = Sum_{i=0..floor(n/2)} T(2i,n-2i), array T as in A049735.
 * https://oeis.org/A049738
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..floor(n/2)} T(2i,n-2i), where T(i,j) = number
 *            of lattice points (x,y) with x^2+y^2 <= i^2+j^2
 * Range:     u8 n <= 5, u16 n <= 36, u32 n <= 36, u64 n <= 36, u128 n <= 36,
 *            big any n
 * Validated: partial, pass, 37 terms through n = 36 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static uint64_t A049738_isqrt(uint64_t x)
{
    uint64_t lo = 0, hi = 4294967296ULL; /* answer < 2^32 */
    while (lo + 1 < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if (mid * mid <= x)
            lo = mid;
        else
            hi = mid;
    }
    return lo;
}

static uint64_t A049738_points(uint64_t i, uint64_t j)
{
    uint64_t R = i * i + j * j;
    uint64_t m = A049738_isqrt(R);
    uint64_t y = m;
    uint64_t count = 0;
    for (uint64_t x = 0; x <= m; ++x) {
        while (x * x + y * y > R)
            --y;
        uint64_t contrib = 2 * y + 1;
        if (x == 0)
            count += contrib;
        else
            count += 2 * contrib;
    }
    return count;
}

seq_t a(idx_t n)
{
    seq_t total = 0;
    uint64_t N = (uint64_t)n;
    for (uint64_t i = 0; i <= N; i += 2)
        total += (seq_t)A049738_points(i, N - i);
    return total;
}
