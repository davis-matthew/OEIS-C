/*
 * A168316  Triangle read by rows, square of triangle A101688.
 * https://oeis.org/A168316
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = T(r,k) = #{j : max(k,ceil(r/2)) <= j <= min(r,2k)}, i.e.
 *            (M^2)(r,k) where M(r,k)=1 iff k<=r<=2k (A101688 as a triangle);
 *            n-1 = r(r+1)/2 + k, 0<=k<=r
 * Range:     u8 n <= 91, u16 n <= 91, u32 n <= 91, u64 n <= 91, u128 n <= 91,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 91 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t i = (uint64_t)n - 1;
    uint64_t lo = 0, hi = 4294967296ULL, r = 0;
    while (lo <= hi) {
        uint64_t mid = (lo + hi) >> 1;
        /* mid*(mid+1)/2 <= i ? */
        unsigned __int128 t = ((unsigned __int128)mid * (mid + 1)) / 2;
        if (t <= i) {
            r = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    uint64_t k = i - (uint64_t)(((unsigned __int128)r * (r + 1)) / 2);
    uint64_t jl = (r + 1) / 2;
    if (k > jl) jl = k;
    uint64_t jh = 2 * k;
    if (r < jh) jh = r;
    if (jh < jl) return (seq_t)0;
    return (seq_t)(jh - jl + 1);
}
