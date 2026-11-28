/*
 * A188036  Positions of 1 in A188034; complement of A188035.
 * https://oeis.org/A188036
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with floor(m*phi) - floor((m-12)*phi) - 19 =
 *            1, phi=(1+sqrt(5))/2 (i.e. frac(m*phi) < frac(12*phi)); found by
 *            scanning m with exact integer arithmetic
 * Range:     u8 n <= 79, u16 n <= 79, u32 n <= 79, u64 n <= 79, u128 n <= 79,
 *            big any n
 * Validated: partial, pass, 79 terms through n = 79 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A188036_isqrt5(uint64_t k)
{
    unsigned __int128 target = (unsigned __int128)5 * k * k;
    uint64_t lo = 0, hi = 3 * k + 1;
    while (lo < hi) {
        uint64_t mid = lo + ((hi - lo + 1) >> 1);
        if ((unsigned __int128)mid * mid <= target) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

/* floor(k*phi) for k >= 0 */
static int64_t A188036_fphi(uint64_t k)
{
    return (int64_t)((k + A188036_isqrt5(k)) / 2);
}

static int A188036_test(uint64_t m)
{
    int64_t f = A188036_fphi(m);
    int64_t g;
    if (m >= 12) g = A188036_fphi(m - 12);
    else g = -(A188036_fphi(12 - m) + 1);
    return (f - g - 19) == 1;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t m = 0;
    while (count < (uint64_t)n) {
        m++;
        if (A188036_test(m)) count++;
    }
    return (seq_t)m;
}
