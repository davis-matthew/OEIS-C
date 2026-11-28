/*
 * A128184  A051731 * A097806.
 * https://oeis.org/A128184
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = [k divides n] + [(k+1) divides n], 1 <= k <= n, read by
 *            rows; a(m) = T(r,k) for m = r(r-1)/2 + k
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t lo = 1, hi = (uint64_t)n;
    if (hi > 6000000000ULL) hi = 6000000000ULL;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        unsigned __int128 cum = (unsigned __int128)mid * (mid + 1) / 2;
        if (cum >= (unsigned __int128)n)
            hi = mid;
        else
            lo = mid + 1;
    }
    uint64_t r = lo;
    uint64_t k = (uint64_t)n - r * (r - 1) / 2;
    uint64_t v = 0;
    if (r % k == 0) v++;
    if (r % (k + 1) == 0) v++;
    return (seq_t)v;
}
