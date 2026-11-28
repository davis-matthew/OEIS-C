/*
 * A188302  Positions of 1 in A188300; complement of A188301.
 * https://oeis.org/A188302
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A188300, where A188300(m) =
 *            floor(m/sqrt(2)) - floor((m-3)/sqrt(2)) - 2 for m >= 3 (and 0
 *            for m = 1, 2); found by scanning m upward
 * Range:     u8 n <= 30, u16 n <= 7950, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned __int128 A188302_isqrt(unsigned __int128 x)
{
    if (x < 2) return x;
    unsigned __int128 lo = 0, hi = 1;
    while (hi * hi <= x) hi <<= 1;
    while (lo + 1 < hi) {
        unsigned __int128 mid = lo + (hi - lo) / 2;
        if (mid * mid <= x) lo = mid; else hi = mid;
    }
    return lo;
}

/* floor(m / sqrt(2)) = isqrt(floor(m^2 / 2)) */
static uint64_t A188302_f(uint64_t m)
{
    unsigned __int128 mm = (unsigned __int128)m * m;
    return (uint64_t)A188302_isqrt(mm >> 1);
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t m = 2;
    uint64_t f0 = A188302_f(0), f1 = A188302_f(1), f2 = A188302_f(2);
    /* window: f(m-3), f(m-2), f(m-1) */
    uint64_t w0 = f0, w1 = f1, w2 = f2;
    for (;;) {
        m++;
        uint64_t fm = A188302_f(m);
        if (fm - w0 == 3) {
            count++;
            if (count == (uint64_t)n) return (seq_t)m;
        }
        w0 = w1; w1 = w2; w2 = fm;
    }
}
