/*
 * A318985  Theta series of quadratic form x^2 + x*y + 41*y^2.
 * https://oeis.org/A318985
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = #{(x,y) : x^2 + xy + 41y^2 = n}; for each y with 163y^2 <= 4n,
 *            x = (-y +- D)/2 where D^2 = 4n - 163y^2
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int64_t isq(int64_t v)
{
    int64_t r = 0;
    for (int64_t b = (int64_t)1 << 31; b; b >>= 1) if ((r + b) * (r + b) <= v) r += b;
    return r;
}

seq_t a(idx_t n)
{
    int64_t N = (int64_t)n, c = 0;
    for (int64_t y = 0; 163 * y * y <= 4 * N; y++) {
        int64_t D2 = 4 * N - 163 * y * y, D = isq(D2);
        if (D * D != D2 || ((y + D) & 1)) continue;     /* x = (-y +- D)/2 integral */
        int64_t sols = (D == 0) ? 1 : 2;
        c += (y == 0) ? sols : 2 * sols;               /* y and -y */
    }
    return (seq_t)c;
}
