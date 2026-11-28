/*
 * A050162  T(n,k)=S(2n+2,n-1,k-1), 0<=k<=n, n >= 0, array S as in A050157.
 * https://oeis.org/A050162
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = C(2n+2,n-1) - C(2n+2,n-k-1) for 1<=k<=n; T(n,0) =
 *            C(2n+1,n-1) - C(2n+1,n-2) (n>=1), T(0,0)=0; a(m) lists T by rows
 * Range:     u8 n <= 15, u16 n <= 43, u32 n <= 43, u64 n <= 43, u128 n <= 43,
 *            big any n
 * Validated: partial, pass, 44 terms through n = 43 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/binomial.h"

static seq_t A050162_bin(idx_t n, idx_t k)
{
    if (k > n) return (seq_t)0;
    return binomial(n, k);
}

seq_t a(idx_t m)
{
    idx_t lo = 0, hi = 1;
    while ((unsigned __int128)hi * (hi + 1) / 2 <= m)
        hi <<= 1;
    while (lo < hi) {
        idx_t mid = lo + ((hi - lo + 1ULL) >> 1);
        if ((unsigned __int128)mid * (mid + 1) / 2 <= m)
            lo = mid;
        else
            hi = mid - 1;
    }
    idx_t n = lo;
    idx_t k = m - (idx_t)((unsigned __int128)n * (n + 1) / 2);

    if (n == 0) return (seq_t)0;
    if (k == 0) {
        seq_t x = A050162_bin(2 * n + 1, n - 1);
        seq_t y = (n >= 2) ? A050162_bin(2 * n + 1, n - 2) : (seq_t)0;
        return x - y;
    }
    seq_t top = A050162_bin(2 * n + 2, n - 1);
    seq_t bad = (n >= k + 1) ? A050162_bin(2 * n + 2, n - k - 1) : (seq_t)0;
    return top - bad;
}
