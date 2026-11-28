/*
 * A024316  a(n) = s(1)*s(n) + s(2)*s(n-1) + ... + s(k)*s(n+1-k), where k =
 *          floor((n+1)/2), s = A023531.
 * https://oeis.org/A024316
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=1..floor((n+1)/2)} s(j)*s(n+1-j), where s(x) = 1
 *            if x = m(m+3)/2 for some m >= 0, else 0 (s = A023531)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A024316_isqrt(unsigned __int128 x)
{
    uint64_t lo = 0, hi = ((uint64_t)1 << 33);
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if ((unsigned __int128)mid * mid <= x) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

static int A024316_s(uint64_t x)
{
    unsigned __int128 d = (unsigned __int128)8 * x + 9;
    uint64_t r = A024316_isqrt(d);
    return (unsigned __int128)r * r == d;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    uint64_t k = (N + 1) / 2;
    uint64_t count = 0;
    /* s(j)=1 at j = m(m+3)/2, m>=0 (j=0 is outside range, so start at m=1) */
    for (uint64_t m = 1;; m++) {
        uint64_t j = m * (m + 3) / 2;
        if (j > k) break;
        if (A024316_s(N + 1 - j)) count++;
    }
    return (seq_t)count;
}
