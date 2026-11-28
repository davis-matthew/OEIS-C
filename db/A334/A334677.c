/*
 * A334677  Number of integer-sided triangles with nonintegral area and
 *          perimeter A009005(n).
 * https://oeis.org/A334677
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of integer triangles (a<=b<=c) with perimeter P =
 *            A009005(n) (P=3 if n=1, else n+3) whose area is not an integer;
 *            found by brute force using Heron's formula
 * Range:     u8 n <= 71, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A009005_a(idx_t n)
{
    if (n == (idx_t)1) {
        return (seq_t)3;
    } else {
        return (seq_t)n + (seq_t)3;
    }
}

static uint64_t A334677_isqrt(uint64_t x)
{
    uint64_t lo = 0, hi = 1;
    while (hi * hi <= x) hi <<= 1;
    while (lo + 1 < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if (mid * mid <= x) lo = mid; else hi = mid;
    }
    return lo;
}

seq_t a(idx_t n)
{
    uint64_t P = (uint64_t)(long long)A009005_a(n);
    uint64_t cnt = 0;
    uint64_t x, y;
    for (x = 1; 3 * x <= P; x++) {
        for (y = x; x + 2 * y <= P; y++) {
            uint64_t z = P - x - y;
            if (x + y <= z) continue;
            /* 16*Area^2 = P*(P-2x)*(P-2y)*(P-2z) */
            uint64_t s = P * (P - 2 * x) * (P - 2 * y) * (P - 2 * z);
            int integral = 0;
            if (s % 16 == 0) {
                uint64_t q = s / 16;
                uint64_t r = A334677_isqrt(q);
                if (r * r == q) integral = 1;
            }
            if (!integral) cnt++;
        }
    }
    return (seq_t)cnt;
}
