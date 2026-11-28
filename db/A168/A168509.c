/*
 * A168509  Triangle read by rows, A051731 * A101688.
 * https://oeis.org/A168509
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,k) = #{d : d | r, k <= d <= 2k-1} (inverse Mobius transform
 *            of the triangle M(j,k)=1 if k > floor(j/2), else 0); a(n) =
 *            T(r,k) with n = r(r-1)/2 + k, 1 <= k <= r
 * Range:     u8 n <= 78, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t lo = 1, hi = (uint64_t)n;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        unsigned __int128 cum = (unsigned __int128)mid * (mid + 1) / 2;
        if (cum >= (unsigned __int128)n)
            hi = mid;
        else
            lo = mid + 1;
    }
    uint64_t r = lo;
    uint64_t k = (uint64_t)n - (uint64_t)((unsigned __int128)r * (r - 1) / 2);
    uint64_t top = 2 * k - 1;
    if (top > r) top = r;
    uint64_t cnt = 0;
    for (uint64_t d = k; d <= top; ++d) {
        if (r % d == 0) ++cnt;
    }
    return (seq_t)cnt;
}
