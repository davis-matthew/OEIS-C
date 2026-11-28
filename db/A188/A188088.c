/*
 * A188088  Positions of 1 in A188086; complement of A188087.
 * https://oeis.org/A188088
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with floor((m+3)*sqrt(3)) - floor(m*sqrt(3))
 *            - 5 = 1 (search over m, i.e. A188086(m)=1)
 * Range:     u8 n <= 50, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned long long A188088_isqrt128(unsigned __int128 x)
{
    unsigned long long lo = 0, hi = (unsigned long long)1ULL << 63, ans = 0;
    while (lo <= hi) {
        unsigned long long mid = lo + ((hi - lo) >> 1);
        unsigned __int128 m2 = (unsigned __int128)mid * mid;
        if (m2 <= x) {
            ans = mid;
            lo = mid + 1;
        } else {
            if (mid == 0) break;
            hi = mid - 1;
        }
    }
    return ans;
}

static unsigned long long A188088_fl(unsigned long long m)
{
    return A188088_isqrt128((unsigned __int128)3 * m * m);
}

seq_t a(idx_t n)
{
    unsigned long long count = 0, m = 0;
    unsigned long long target = (unsigned long long)n;
    unsigned long long f_m = 0;          /* floor(m*sqrt3) */
    while (count < target) {
        m++;
        f_m = A188088_fl(m);
        unsigned long long f_m3 = A188088_fl(m + 3);
        if (f_m3 - f_m - 5 == 1)
            count++;
    }
    return (seq_t)m;
}
