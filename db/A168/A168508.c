/*
 * A168508  Triangle read by rows: A101688 * A051731.
 * https://oeis.org/A168508
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = floor(n/k) - floor(floor(n/2)/k), 1<=k<=n (row n of
 *            A101688-matrix * A051731-matrix; A101688 row n has ones in
 *            columns floor(n/2)+1..n); a(n) is the row-major flattening
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    /* find row r: r(r-1)/2 < n <= r(r+1)/2 via binary search */
    uint64_t lo = 1, hi = 6442450945ULL; /* > sqrt(2*2^64) */
    uint64_t nn = (uint64_t)n;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        unsigned __int128 cum = (unsigned __int128)mid * (mid + 1) / 2;
        if (cum >= nn)
            hi = mid;
        else
            lo = mid + 1;
    }
    uint64_t r = lo;
    uint64_t before = (uint64_t)((unsigned __int128)r * (r - 1) / 2);
    uint64_t k = nn - before; /* column, 1-based */
    uint64_t v = r / k - (r / 2) / k;
    return (seq_t)v;
}
