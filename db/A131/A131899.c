/*
 * A131899  A002260 + A131821 - A000012.
 * https://oeis.org/A131899
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,k) = k + A131821(r,k) - 1, where A131821(r,k) = r if k==1 or
 *            k==r, else 1; read by rows, r>=1, 1<=k<=r
 * Range:     u8 n <= 54, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    uint64_t m = (uint64_t)n;
    /* find r (1-based row) with r*(r-1)/2 <= m < r*(r+1)/2 */
    uint64_t r = 1;
    uint64_t lo = 1, hi = 1;
    while (hi * (hi - 1) / 2 <= m) hi <<= 1;
    /* invariant: lo*(lo-1)/2 <= m < hi*(hi-1)/2 */
    while (lo + 1 < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if (mid * (mid - 1) / 2 <= m) lo = mid; else hi = mid;
    }
    r = lo;
    uint64_t k = m - r * (r - 1) / 2 + 1;
    uint64_t extra = (k == 1 || k == r) ? r : 1;
    return (seq_t)k + (seq_t)extra - 1;
}
