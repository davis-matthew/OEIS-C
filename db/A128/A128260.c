/*
 * A128260  A128229 * A051731.
 * https://oeis.org/A128260
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = [k | n] + (n-1)*[k | n-1] (for n>=2), read by rows;
 *            T(1,1) = 1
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
    if (hi < 1) hi = 1;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        unsigned __int128 cum = (unsigned __int128)mid * (mid + 1) / 2;
        if (cum >= (unsigned __int128)n)
            hi = mid;
        else
            lo = mid + 1;
    }
    uint64_t r = lo;
    uint64_t before = (uint64_t)((unsigned __int128)r * (r - 1) / 2);
    uint64_t k = (uint64_t)n - before;

    seq_t res = (seq_t)0;
    if (r % k == 0)
        res += (seq_t)1;
    if (r > 1 && (r - 1) % k == 0)
        res += (seq_t)(r - 1);
    return res;
}
