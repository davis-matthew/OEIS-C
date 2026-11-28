/*
 * A286925  {0->01,1->00}-transform of the Sturmian word A080764.
 * https://oeis.org/A286925
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 1 if n is even and floor((n/2+1)/sqrt(2)) =
 *            floor((n/2)/sqrt(2)), else 0 (from A080764 under 0->01, 1->00;
 *            positions of 1 are A286927)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A286925_isqrt(unsigned __int128 x)
{
    uint64_t lo = 0, hi = ((uint64_t)1 << 63), res = 0;
    while (lo <= hi) {
        uint64_t mid = lo + ((hi - lo) >> 1);
        unsigned __int128 sq = (unsigned __int128)mid * mid;
        if (sq <= x) {
            res = mid;
            lo = mid + 1;
        } else {
            if (mid == 0) break;
            hi = mid - 1;
        }
    }
    return res;
}

/* floor(k / sqrt(2)) */
static uint64_t A286925_fl(uint64_t k)
{
    unsigned __int128 s = (unsigned __int128)k * k;
    s /= 2;
    return A286925_isqrt(s);
}

seq_t a(idx_t n)
{
    if (n & 1) return (seq_t)0;
    uint64_t m = (uint64_t)(n / 2);
    uint64_t d = A286925_fl(m + 1) - A286925_fl(m);
    return (seq_t)(d == 0 ? 1 : 0);
}
