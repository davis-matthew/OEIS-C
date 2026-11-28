/*
 * A131219  Triangle read by rows: T(n, k) = A047999(n, k)*A131218(n-k, k).
 * https://oeis.org/A131219
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, less
 * Formula:   T(n,k) = A047999(n,k)*A131218(n-k,k), i.e. 1 iff (k & ~n)==0 and
 *            gray(n-k) & gray(k) == 0; a(m) = T(r,k) with r = row, k = m -
 *            r(r+1)/2
 * Range:     u8 n <= 5150, u16 n <= 5150, u32 n <= 5150, u64 n <= 5150,
 *            u128 n <= 5150, big any n
 * Validated: full, pass, 5151 terms through n = 5150 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    /* largest r with r(r+1)/2 <= n */
    uint64_t lo = 0, hi = (uint64_t)1 << 33;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if ((unsigned __int128)mid * (mid + 1) / 2 <= (unsigned __int128)n)
            lo = mid;
        else
            hi = mid - 1;
    }
    uint64_t r = lo;
    uint64_t k = (uint64_t)n - (uint64_t)(((unsigned __int128)r * (r + 1)) / 2);

    if ((k & ~r) != 0)
        return (seq_t)0;

    uint64_t x = r - k;
    uint64_t gx = x ^ (x >> 1);
    uint64_t gk = k ^ (k >> 1);
    return (seq_t)(((gx & gk) == 0) ? 1 : 0);
}
