/*
 * A391246  Number of natural number pairs (x, y) such that x >= y, x*y = n
 *          and n = A048720(x, A065621(y)).
 * https://oeis.org/A391246
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d|n, d <= n/d} [n = A048720(n/d, A065621(d))]
 *            (carryless GF(2) product; divisor loop up to sqrt(n))
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A391246_bl(uint64_t x)
{
    int b = 0;
    while (x) { b++; x >>= 1; }
    return b;
}

static uint64_t A391246_rev(uint64_t n)
{
    uint64_t low = n & (~n + 1);
    return n ^ ((n - low) << 1);
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    int bn = A391246_bl(N);
    uint64_t cnt = 0;
    for (uint64_t d = 1; d <= N / d; d++) {
        if (N % d) continue;
        uint64_t x = N / d;
        uint64_t r = A391246_rev(d);
        /* top degree of carryless product is deg(x)+deg(r) */
        if (A391246_bl(x) + A391246_bl(r) - 1 != bn) continue;
        uint64_t res = 0, sh = r, xx = x;
        while (xx) {
            if (xx & 1) res ^= sh;
            sh <<= 1;
            xx >>= 1;
        }
        if (res == N) cnt++;
    }
    return (seq_t)cnt;
}
