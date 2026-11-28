/*
 * A158902  Triangle read by rows: the matrix product A051731 * A158821.
 * https://oeis.org/A158902
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,1) = sigma(n) - d(n) + 1; for 2 <= k <= n, T(n,k) = 1 if k
 *            divides n, else 0. Flattened row-major, a(m) = T(r,k)
 * Range:     u8 n <= 78, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t lo = 1, hi = n;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        unsigned __int128 cum = (unsigned __int128)mid * (mid + 1) / 2;
        if (cum >= n)
            hi = mid;
        else
            lo = mid + 1;
    }
    uint64_t r = lo;
    uint64_t k = n - (uint64_t)((unsigned __int128)r * (r - 1) / 2);

    if (k != 1)
        return (seq_t)(r % k == 0 ? 1 : 0);

    seq_t sig = 0;
    seq_t d = 0;
    for (uint64_t i = 1; i <= r / i; ++i) {
        if (r % i == 0) {
            uint64_t j = r / i;
            sig += (seq_t)i;
            ++d;
            if (j != i) {
                sig += (seq_t)j;
                ++d;
            }
        }
    }
    return sig - d + 1;
}
