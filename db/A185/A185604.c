/*
 * A185604  Complement of A185603.
 * https://oeis.org/A185604
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th positive integer not in A185603, where A185603(k) =
 *            floor(k^(5/4)); found by binary search on m with m - #{k : k^5 <
 *            (m+1)^4} >= n
 * Range:     u8 none, u16 n <= 6, u32 n <= 172, u64 n <= 5000, u128 n <= 5000,
 *            big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* number of k >= 1 with floor(k^(5/4)) <= m, i.e. k^5 < (m+1)^4 */
static seq_t A185604_count(seq_t m)
{
    seq_t m1 = m + 1;
    seq_t M = m1 * m1 * m1 * m1;
    seq_t lo = 0, hi = m1;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo + 1) / 2;
        seq_t p = mid * mid * mid * mid;
        if (p <= (M - 1) / mid)
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo;
}

seq_t a(idx_t n)
{
    seq_t N = (seq_t)n;
    seq_t lo = N, hi = 2 * N + 64;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo) / 2;
        if (mid - A185604_count(mid) >= N)
            hi = mid;
        else
            lo = mid + 1;
    }
    return lo;
}
