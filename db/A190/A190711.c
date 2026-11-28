/*
 * A190711  Positions of 0 in A190710.
 * https://oeis.org/A190711
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in A190710, where A190710(m) =
 *            floor((4m+3)*sqrt(3)) - 4*floor(m*sqrt(3)) - 5; found by linear
 *            scan
 * Range:     u8 n <= 51, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

/* floor(k*sqrt(3)) = isqrt(3*k*k), exact */
static uint64_t A190711_fs3(uint64_t k)
{
    unsigned __int128 t = (unsigned __int128)3 * k * k;
    uint64_t r = (uint64_t)(1.7320508075688772 * (double)k);
    while ((unsigned __int128)r * r > t) r--;
    while ((unsigned __int128)(r + 1) * (r + 1) <= t) r++;
    return r;
}

seq_t a(idx_t n)
{
    uint64_t cnt = 0;
    uint64_t m = 0;
    uint64_t target = (uint64_t)n;
    while (cnt < target) {
        m++;
        uint64_t v = A190711_fs3(4 * m + 3) - 4 * A190711_fs3(m) - 5;
        if (v == 0) cnt++;
    }
    return (seq_t)m;
}
