/*
 * A400179  a(n) = number of iterations of the map n -> A053188(n) needed to
 *          reach 0, starting from n.
 * https://oeis.org/A400179
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 0; a(n) = 1 + a(A053188(n)) for n > 0, where A053188(n) =
 *            |floor(sqrt(n)+1/2)^2 - n|
 * Range:     u8 n <= 255, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A400179_floor_sqrt(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (hi * hi <= x)
        hi <<= 1;
    while (lo < hi)
    {
        seq_t mid = (lo + hi) >> 1;
        if (mid * mid <= x)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo - 1;
}

static seq_t A400179_A053188(seq_t N)
{
    seq_t r = A400179_floor_sqrt(N);
    seq_t lowDiff = N - r * r;
    seq_t r1 = r + 1;
    seq_t highDiff = r1 * r1 - N;
    return (lowDiff <= highDiff) ? lowDiff : highDiff;
}

seq_t a(idx_t n)
{
    seq_t x = (seq_t)n;
    seq_t cnt = 0;
    while (x > 0)
    {
        x = A400179_A053188(x);
        cnt++;
    }
    return cnt;
}
