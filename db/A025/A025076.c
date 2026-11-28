/*
 * A025076  a(n) = s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n-k+1), where k = [ n/2
 *          ], s = A023532, t = A014306.
 * https://oeis.org/A025076
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..floor((n+1)/2)} s(i)*t(n+2-i), with s(i) =
 *            A023532(i), t(j) = A014306(j) (indices as fitted to the listed
 *            data; a(n) = F(n+1) where F(N) = Sum_{i=1..floor(N/2)}
 *            s(i)*t(N-i+1))
 * Range:     u8 n <= 84, u16 n <= 84, u32 n <= 84, u64 n <= 84, u128 n <= 84,
 *            big any n
 * Validated: partial, pass, 84 terms through n = 84 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A025076_isqrt(unsigned __int128 x)
{
    uint64_t lo = 0, hi = (uint64_t)1 << 33, r = 0;
    while (lo <= hi) {
        uint64_t mid = lo + ((hi - lo) >> 1);
        unsigned __int128 sq = (unsigned __int128)mid * mid;
        if (sq == x) return mid;
        if (sq < x) { r = mid; lo = mid + 1; }
        else { if (mid == 0) break; hi = mid - 1; }
    }
    return r;
}

/* A023532(i): 0 if 8i+9 is a perfect square, else 1 */
static int A023532_a(uint64_t i)
{
    unsigned __int128 v = (unsigned __int128)8 * i + 9;
    uint64_t s = A025076_isqrt(v);
    return ((unsigned __int128)s * s == v) ? 0 : 1;
}

/* A014306(j): 0 if j is tetrahedral m(m+1)(m+2)/6, else 1 */
static int A014306_a(uint64_t j)
{
    uint64_t m;
    for (m = 0;; m++) {
        unsigned __int128 t = (unsigned __int128)m * (m + 1) * (m + 2) / 6;
        if (t == j) return 0;
        if (t > j) return 1;
    }
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n + 1;
    uint64_t k = N / 2;
    seq_t sum = 0;
    uint64_t i;
    for (i = 1; i <= k; i++) {
        if (A023532_a(i) && A014306_a(N - i + 1))
            sum += 1;
    }
    return sum;
}
