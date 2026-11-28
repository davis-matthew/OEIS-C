/*
 * A131088  2*A051731 - A054525 as infinite lower triangular matrices.
 * https://oeis.org/A131088
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,k) = 2*A051731(r,k) - A054525(r,k) = 2 - mu(r/k) if k | r,
 *            else 0; read by rows, 1<=k<=r
 * Range:     u8 n <= 91, u16 n <= 91, u32 n <= 91, u64 n <= 91, u128 n <= 91,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 91 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A131088_mu(uint64_t m)
{
    int s = 1;
    for (uint64_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            m /= p;
            if (m % p == 0) return 0;
            s = -s;
        }
    }
    if (m > 1) s = -s;
    return s;
}

seq_t a(idx_t n)
{
    uint64_t lo = 1, hi = 6100000000ULL;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        unsigned __int128 cum = (unsigned __int128)mid * (mid + 1) / 2;
        if (cum >= (unsigned __int128)n) hi = mid;
        else lo = mid + 1;
    }
    uint64_t r = lo;
    uint64_t before = (uint64_t)((unsigned __int128)r * (r - 1) / 2);
    uint64_t k = (uint64_t)n - before;
    if (r % k != 0) return (seq_t)0;
    int mu = A131088_mu(r / k);
    return (seq_t)(2 - mu);
}
