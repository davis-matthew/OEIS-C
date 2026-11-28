/*
 * A023605  Convolution of A023532 and A014306.
 * https://oeis.org/A023605
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n+1} A023532(i)*A014306(n+1-i), i.e. the
 *            convolution of A023532 and A014306 (both offset 0), shifted so
 *            a(n) is the coefficient of x^(n+1)
 * Range:     u8 n <= 71, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A023605_isqrt(uint64_t x)
{
    uint64_t lo = 0, hi = 0xFFFFFFFFULL, r = 0;
    while (lo <= hi) {
        uint64_t mid = lo + ((hi - lo) >> 1);
        if ((unsigned __int128)mid * mid <= x) { r = mid; lo = mid + 1; }
        else { if (mid == 0) break; hi = mid - 1; }
    }
    return r;
}

/* A023532: 0 if 8k+9 is a perfect square, else 1 */
static int A023532_a(uint64_t k)
{
    uint64_t v = 8 * k + 9;
    uint64_t s = A023605_isqrt(v);
    return (s * s == v) ? 0 : 1;
}

/* A014306: 0 if k is a tetrahedral number m(m+1)(m+2)/6, else 1 */
static int A014306_a(uint64_t k)
{
    uint64_t m = 0;
    for (;;) {
        unsigned __int128 t = (unsigned __int128)m * (m + 1) * (m + 2) / 6;
        if (t == k) return 0;
        if (t > k) return 1;
        m++;
    }
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n + 1;
    seq_t sum = 0;
    for (uint64_t i = 0; i <= N; i++) {
        if (A023532_a(i) && A014306_a(N - i))
            sum++;
    }
    return sum;
}
