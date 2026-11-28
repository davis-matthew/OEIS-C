/*
 * A016728  Number of integer points (x,y,z) at distance <= 0.5 from sphere of
 *          radius n.
 * https://oeis.org/A016728
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=n*(n-1)+1..n*(n+1)} A005875(i) for n>0, a(0)=1;
 *            computed as N(n(n+1)) - N(n(n-1)), where N(m) = number of
 *            integer points (x,y,z) with x^2+y^2+z^2 <= m
 * Range:     u8 n <= 4, u16 n <= 71, u32 n <= 5981, u64 n <= 5959,
 *            u128 n <= 5995, big n <= 5956
 * Validated: full, timeout, 5957 terms through n = 5956 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A016728_isqrt(uint64_t x) {
    if (x == 0) return 0;
    uint64_t y = x, z = (y + 1) / 2;
    while (z < y) {
        y = z;
        z = (z + x / z) / 2;
    }
    return y;
}

static uint64_t A016728_ball(uint64_t m) {
    uint64_t total = 0;
    for (uint64_t x = 0; x * x <= m; x++) {
        uint64_t rem = m - x * x;
        uint64_t r = A016728_isqrt(rem);
        uint64_t wx = x ? 2 : 1;
        uint64_t sub = 0;
        for (uint64_t y = 0; y * y <= rem; y++) {
            uint64_t left = rem - y * y;
            while (r * r > left) r--;
            sub += (y ? 2 : 1) * (2 * r + 1);
        }
        total += wx * sub;
    }
    return total;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)1;
    uint64_t hi = (uint64_t)n * ((uint64_t)n + 1);
    uint64_t lo = (uint64_t)n * ((uint64_t)n - 1);
    return (seq_t)(A016728_ball(hi) - A016728_ball(lo));
}
