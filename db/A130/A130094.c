/*
 * A130094  A051731 * an infinite lower triangular matrix with A007427 in the
 *          main diagonal.
 * https://oeis.org/A130094
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(r,k) = A051731(r,k)*A007427(k), i.e. T(r,k) = A007427(k) if k
 *            | r, else 0, for 1 <= k <= r; a(n) = T(r,k) with n = r(r-1)/2 +
 *            k. A007427 is multiplicative with a(p) = -2, a(p^2) = 1, a(p^e)
 *            = 0 for e >= 3
 * Range:     i8 n <= 55, i16 n <= 55, i32 n <= 55, i64 n <= 55, i128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A130094_a007427(uint64_t m)
{
    seq_t result = 1;
    for (uint64_t p = 2; p * p <= m; p += (p == 2 ? 1 : 2)) {
        if (m % p == 0) {
            int e = 0;
            while (m % p == 0) { m /= p; e++; }
            if (e >= 3) return 0;
            if (e == 1) result *= -2;
        }
    }
    if (m > 1) result *= -2;
    return result;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    /* smallest r with r(r+1)/2 >= N */
    uint64_t lo = 1, hi = 6074001000ULL;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        unsigned __int128 cum = (unsigned __int128)mid * (mid + 1) / 2;
        if (cum >= N) hi = mid;
        else lo = mid + 1;
    }
    uint64_t r = lo;
    uint64_t before = (uint64_t)((unsigned __int128)r * (r - 1) / 2);
    uint64_t k = N - before;
    if (r % k != 0) return 0;
    return A130094_a007427(k);
}
