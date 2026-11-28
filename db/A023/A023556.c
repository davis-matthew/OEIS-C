/*
 * A023556  Convolution of A023531 and A023532.
 * https://oeis.org/A023556
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..n-1} A023531(i+1)*A023532(n-i), where
 *            A023531(k) = 1 iff k = m(m+3)/2, and A023532(j) = 0 iff j =
 *            m(m+3)/2, else 1
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A023556_isqrt(uint64_t x)
{
    uint64_t lo = 0, hi = 4294967296ULL;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if ((unsigned __int128)mid * mid <= x) lo = mid; else hi = mid - 1;
    }
    return lo;
}

static int A023556_B(uint64_t j)
{
    uint64_t d = 8 * j + 9;
    uint64_t s = A023556_isqrt(d);
    return (s * s == d) ? 0 : 1;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    uint64_t cnt = 0;
    for (uint64_t m = 1;; m++) {
        uint64_t i = m * (m + 3) / 2 - 1;
        if (i + 1 > N) break;          /* need j = N - i >= 1 */
        cnt += A023556_B(N - i);
    }
    return (seq_t)cnt;
}
