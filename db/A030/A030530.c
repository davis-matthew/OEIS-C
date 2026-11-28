/*
 * A030530  n appears A070939(n) times.
 * https://oeis.org/A030530
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = least k with A083652(k) > n, where A083652(k) = 2 +
 *            (k+1)*ceil(log_2(k+1)) - 2^ceil(log_2(k+1)); found by binary
 *            search
 * Range:     u8 n <= 1793, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned __int128 A030530_u128;

static A030530_u128 A030530_S(A030530_u128 k)
{
    A030530_u128 t = k + 1;
    A030530_u128 m = t - 1;
    unsigned r = 0;
    while (m) { ++r; m >>= 1; }
    A030530_u128 p = ((A030530_u128)1) << r;
    return 2 + t * r - p;
}

seq_t a(idx_t n)
{
    A030530_u128 lo = 0, hi = (A030530_u128)n;
    A030530_u128 target = (A030530_u128)n;
    while (lo < hi) {
        A030530_u128 mid = lo + (hi - lo) / 2;
        if (A030530_S(mid) > target)
            hi = mid;
        else
            lo = mid + 1;
    }
    return (seq_t)(idx_t)lo;
}
