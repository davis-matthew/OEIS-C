/*
 * A130267  A051731 * A051340.
 * https://oeis.org/A130267
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j|n, j>=k} A051340(j,k) = #{j|n : j>=k} +
 *            (k-1)*[k|n], 1<=k<=n, read by rows; a(0) = T(1,1)
 * Range:     u8 n <= 54, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t i)
{
    /* largest m with m(m-1)/2 <= i */
    uint64_t lo = 1, hi = (uint64_t)1 << 33;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        unsigned __int128 s = (unsigned __int128)mid * (mid - 1) / 2;
        if (s <= (unsigned __int128)i)
            lo = mid;
        else
            hi = mid - 1;
    }
    uint64_t n = lo;
    uint64_t k = (uint64_t)(i - (idx_t)(((unsigned __int128)n * (n - 1)) / 2)) + 1;

    uint64_t cnt = 0;
    for (uint64_t d = 1; d <= n / d; d++) {
        if (n % d == 0) {
            uint64_t e = n / d;
            if (d >= k) cnt++;
            if (e != d && e >= k) cnt++;
        }
    }
    seq_t r = (seq_t)cnt;
    if (n % k == 0)
        r += (seq_t)(k - 1);
    return r;
}
