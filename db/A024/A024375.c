/*
 * A024375  a(n) = s(1)*t(n) + s(2)*t(n-1) + ... + s(k)*t(n+1-k), where k =
 *          floor((n+1)/2), s = A023532, t = A023533.
 * https://oeis.org/A024375
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..k} s(i)*t(n+1-i), k = floor((n+1)/2), s =
 *            A023532, t = A023533; computed by summing s(n+1-T) over
 *            tetrahedral numbers T with n+1-k <= T <= n
 * Range:     u8 n <= 5000, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned __int128 A024375_isqrt(unsigned __int128 x)
{
    uint64_t lo = 0, hi = ((uint64_t)1 << 63), r = 0;
    while (lo <= hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        unsigned __int128 sq = (unsigned __int128)mid * mid;
        if (sq == x) return mid;
        if (sq < x) { r = mid; lo = mid + 1; }
        else { if (mid == 0) break; hi = mid - 1; }
    }
    return r;
}

static int A024375_s(uint64_t i)
{
    unsigned __int128 v = (unsigned __int128)8 * i + 9;
    unsigned __int128 r = A024375_isqrt(v);
    return (r * r == v) ? 0 : 1;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    uint64_t k = (N + 1) / 2;
    uint64_t total = 0;
    for (uint64_t m = 1; ; m++) {
        unsigned __int128 T = (unsigned __int128)m * (m + 1) * (m + 2) / 6;
        if (T > (unsigned __int128)N) break;
        uint64_t i = N + 1 - (uint64_t)T;
        if (i >= 1 && i <= k)
            total += (uint64_t)A024375_s(i);
    }
    return (seq_t)total;
}
