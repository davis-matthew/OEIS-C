/*
 * A188042  Positions of 0 in A188041; complement of A188043.
 * https://oeis.org/A188042
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with floor(m*sqrt(2)) - 4 -
 *            floor((m-3)*sqrt(2)) = 0 (A188041(m)=0); computed by a linear
 *            scan
 * Range:     u8 n <= 194, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned __int128 A188042_isqrt(unsigned __int128 t) {
    unsigned __int128 lo = 0, hi = (unsigned __int128)1 << 63;
    while (lo < hi) {
        unsigned __int128 mid = (lo + hi + 1) >> 1;
        if (mid * mid <= t) lo = mid; else hi = mid - 1;
    }
    return lo;
}

/* floor(k*sqrt(2)) for signed k */
static int64_t A188042_f(int64_t k) {
    if (k >= 0) {
        unsigned __int128 t = (unsigned __int128)2 * (unsigned __int128)k * (unsigned __int128)k;
        return (int64_t)A188042_isqrt(t);
    } else {
        int64_t m = -k;
        unsigned __int128 t = (unsigned __int128)2 * (unsigned __int128)m * (unsigned __int128)m;
        return -((int64_t)A188042_isqrt(t) + 1);
    }
}

seq_t a(idx_t n) {
    uint64_t count = 0, m = 0;
    while (count < (uint64_t)n) {
        m++;
        int64_t v = A188042_f((int64_t)m) - 4 - A188042_f((int64_t)m - 3);
        if (v == 0) count++;
    }
    return (seq_t)m;
}
