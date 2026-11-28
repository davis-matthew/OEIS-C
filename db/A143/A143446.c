/*
 * A143446  Triangle read by rows: A000012 * A143424.
 * https://oeis.org/A143446
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) = 2^(k-1) * M(floor(n/k)), where M is the Mertens
 *            function M(m) = Sum_{j=1..m} mu(j); triangle read by rows, 1 <=
 *            k <= n
 * Range:     i8 n <= 35, i16 n <= 78, i32 n <= 78, i64 n <= 78, i128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   mobius, pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mobius.h"
#include "../utils/pow2.h"

seq_t a(idx_t n)
{
    /* smallest row r with r(r+1)/2 >= n */
    idx_t lo = 1, hi = 1;
    while ((unsigned __int128)hi * (hi + 1) / 2 < (unsigned __int128)n)
        hi <<= 1;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        if ((unsigned __int128)mid * (mid + 1) / 2 >= (unsigned __int128)n)
            hi = mid;
        else
            lo = mid + 1;
    }
    idx_t r = lo;
    idx_t first = (idx_t)((unsigned __int128)(r - 1) * r / 2) + 1;
    idx_t k = n - first + 1;

    idx_t q = r / k;
    long long mert = 0;
    for (idx_t m = 1; m <= q; ++m)
        mert += (long long)mobius(m);

    if (mert == 0) return (seq_t)0;

    seq_t res = pow2(k - 1);
    res = res * (seq_t)mert;
    return res;
}
