/*
 * A144515  Triangle read by rows: A051731 * A103451.
 * https://oeis.org/A144515
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,0) = d(n+1) (A000005); for 1<=k<=n, T(n,k) = 1 if (k+1)
 *            divides (n+1), else 0; a(n) is T read by rows, n = r(r+1)/2 + k,
 *            0 <= k <= r
 * Range:     u8 n <= 54, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    /* find row r: largest r with r(r+1)/2 <= n */
    uint64_t lo = 0, hi = ((uint64_t)1 << 33);
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        unsigned __int128 t = (unsigned __int128)mid * (mid + 1) / 2;
        if (t <= (unsigned __int128)n)
            lo = mid;
        else
            hi = mid - 1;
    }
    uint64_t r = lo;
    uint64_t k = (uint64_t)(n - (idx_t)(((unsigned __int128)r * (r + 1)) / 2));
    uint64_t m = r + 1;

    if (k == 0) {
        /* number of divisors of m */
        seq_t result = 1;
        uint64_t p;
        for (p = 2; p <= m / p; p++) {
            if (m % p == 0) {
                unsigned e = 0;
                while (m % p == 0) {
                    m /= p;
                    e++;
                }
                result *= (seq_t)(e + 1);
            }
        }
        if (m > 1)
            result *= 2;
        return result;
    }
    return (seq_t)(m % (k + 1) == 0 ? 1 : 0);
}
