/*
 * A188188  Positions of 0 in A188187; complement of A004958.
 * https://oeis.org/A188188
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th positive integer not of the form
 *            ceiling(m*(2+sqrt(5))), m>=1; found by binary search on x -
 *            floor(x*(sqrt(5)-2)) = n, with floor(x*sqrt(5)) = isqrt(5x^2)
 * Range:     u8 n <= 84, u16 n <= 84, u32 n <= 84, u64 n <= 84, u128 n <= 84,
 *            big any n
 * Validated: partial, pass, 84 terms through n = 84 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A188188_isqrt(unsigned __int128 v)
{
    uint64_t lo = 0, hi = ~(uint64_t)0;
    while (lo < hi) {
        uint64_t mid = lo + ((hi - lo) >> 1) + 1;
        if ((unsigned __int128)mid * mid <= v) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

/* number of non-excluded integers in [1, x] */
static uint64_t A188188_f(uint64_t x)
{
    unsigned __int128 v = (unsigned __int128)5 * x * x;
    uint64_t e = A188188_isqrt(v) - 2 * x;  /* floor(x*(sqrt5-2)) */
    return x - e;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    uint64_t lo = N, hi = N + N / 3 + N / 8 + 4;
    while (lo < hi) {
        uint64_t mid = lo + ((hi - lo) >> 1);
        if (A188188_f(mid) >= N) hi = mid;
        else lo = mid + 1;
    }
    return (seq_t)lo;
}
