/*
 * A188468  Positions of 0 in A188467.
 * https://oeis.org/A188468
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A188467(k) = 0, where A188467(k) = 6 -
 *            floor(k*phi) - floor((4-k)*phi), phi=(1+sqrt(5))/2; found by a
 *            linear scan
 * Range:     u8 n <= 77, u16 n <= 77, u32 n <= 77, u64 n <= 77, u128 n <= 77,
 *            big any n
 * Validated: partial, pass, 77 terms through n = 77 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A188468_fphi(uint64_t k)
{
    /* floor(k*phi) = floor((k + floor(sqrt(5k^2)))/2) */
    unsigned __int128 t = (unsigned __int128)5 * k * k;
    uint64_t s = 0;
    uint64_t lo = 0, hi = (uint64_t)1 << 33; /* sqrt(5)*k < 2^33 for k < 2^30 */
    if (k >= ((uint64_t)1 << 30)) hi = (uint64_t)1 << 63;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if ((unsigned __int128)mid * mid <= t) lo = mid;
        else hi = mid - 1;
    }
    s = lo;
    return (k + s) / 2;
}

static int A188468_iszero(uint64_t m)
{
    if (m == 1) return 0;
    if (m == 2) return 1;
    if (m == 3) return 0;
    if (m == 4) return 1;
    /* m > 4: value = 7 - f(m) + f(m-4) */
    long long v = 7 - (long long)A188468_fphi(m) + (long long)A188468_fphi(m - 4);
    return v == 0;
}

seq_t a(idx_t n)
{
    uint64_t cnt = 0, m = 0;
    while (cnt < (uint64_t)n) {
        m++;
        if (A188468_iszero(m)) cnt++;
    }
    return (seq_t)m;
}
