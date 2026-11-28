/*
 * A128259  Inverse Moebius transform of A128229.
 * https://oeis.org/A128259
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A051731 * A128229 as triangles: T(r,k) = [k | r] + k*[(k+1) |
 *            r], 1 <= k <= r; read by rows
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t lo = 1, hi = (uint64_t)n;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        unsigned __int128 cum = (unsigned __int128)mid * (mid + 1) / 2;
        if (cum >= n) hi = mid;
        else lo = mid + 1;
    }
    uint64_t r = lo;
    uint64_t before = (uint64_t)((unsigned __int128)r * (r - 1) / 2);
    uint64_t k = (uint64_t)n - before;

    seq_t res = 0;
    if (r % k == 0) res += 1;
    if ((r % (k + 1)) == 0) res += (seq_t)k;
    return res;
}
