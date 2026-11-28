/*
 * A127371  Triangle read by rows: A051731 * A054521, as infinite lower
 *          triangular matrices.
 * https://oeis.org/A127371
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,k) = Sum_{j|r, j>=k} [gcd(j,k)=1], read by rows (A051731 *
 *            A054521)
 * Range:     u8 n <= 78, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A127371_gcd(uint64_t x, uint64_t y)
{
    while (y) {
        uint64_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    uint64_t lo = 1, hi = 6000000000ULL;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        unsigned __int128 cum = (unsigned __int128)mid * (mid + 1) / 2;
        if (cum >= (unsigned __int128)n)
            hi = mid;
        else
            lo = mid + 1;
    }
    uint64_t r = lo;
    uint64_t k = (uint64_t)((unsigned __int128)n - (unsigned __int128)r * (r - 1) / 2);

    seq_t cnt = 0;
    uint64_t j;
    for (j = k; j <= r; j++) {
        if (r % j == 0 && A127371_gcd(j, k) == 1)
            cnt++;
    }
    return cnt;
}
