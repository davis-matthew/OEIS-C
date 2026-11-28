/*
 * A144334  Triangle read by rows, A144328^2.
 * https://oeis.org/A144334
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,1) = n(n-1)/2 + 1; for 2<=k<=n, T(n,k) = (k-1)*((n-1)*n/2 -
 *            (k-2)*(k-1)/2); read by rows, a(m) = T(r,k) with m = r(r-1)/2 +
 *            k
 * Range:     u8 n <= 66, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t m)
{
    if (m == 0) return (seq_t)0;

    /* smallest r with r(r+1)/2 >= m */
    idx_t lo = 1, hi = 1;
    while ((unsigned __int128)hi * (hi + 1) / 2 < m) hi <<= 1;
    lo = hi >> 1;
    if (lo < 1) lo = 1;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        if ((unsigned __int128)mid * (mid + 1) / 2 < m) lo = mid + 1;
        else hi = mid;
    }
    idx_t r = lo;
    idx_t prev = (idx_t)((unsigned __int128)(r - 1) * r / 2);
    idx_t k = m - prev;

    seq_t N = (seq_t)r;
    seq_t tn = (N - 1) * N / 2;   /* (r-1)r/2 */
    if (k == 1)
        return tn + 1;

    seq_t K = (seq_t)k;
    seq_t tk = (K - 2) * (K - 1) / 2;
    return (K - 1) * (tn - tk);
}
