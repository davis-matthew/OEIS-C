/*
 * A115955  Product of A115952 and summing matrix (1/(1-x),x).
 * https://oeis.org/A115955
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = Sum_{j=k..r} A115952(r,j) for the triangle entry
 *            T(r,k)=a(n), r(r+1)/2 <= n < (r+1)(r+2)/2, k = n - r(r+1)/2;
 *            where A115952(r,r)=1, A115952(r,r-1)=-1 if r-1 even,
 *            A115952(r,(r-2)/2)=-1 if r even and r>=2, else 0
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A115955_find_row(idx_t n)
{
    idx_t lo = 0, hi = n;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo + 1) / 2;
        unsigned __int128 t = (unsigned __int128)mid * (mid + 1) / 2;
        if (t <= n)
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo;
}

seq_t a(idx_t n)
{
    idx_t r = A115955_find_row(n);
    idx_t start = (idx_t)((unsigned __int128)r * (r + 1) / 2);
    idx_t k = n - start;
    int v = 0;
    if (k <= r)
        v += 1;
    if (r >= 1 && ((r - 1) & 1u) == 0u && k <= r - 1)
        v -= 1;
    if (r >= 2 && (r & 1u) == 0u && k <= (r - 2) / 2)
        v -= 1;
    return (seq_t)v;
}
