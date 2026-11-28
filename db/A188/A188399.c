/*
 * A188399  Positions of 0 in A188398; complement of A188265.
 * https://oeis.org/A188399
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with floor((m+5)/sqrt(2)) - floor(m/sqrt(2))
 *            - 3 = 0 (positions of 0 in A188398); found by linear scan
 * Range:     u8 n <= 118, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A188399_fl(uint64_t m)
{
    /* floor(m/sqrt(2)) = floor(sqrt(floor(m*m/2))) */
    uint64_t x = m * m / 2;
    uint64_t lo = 0, hi = (uint64_t)1 << 32;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if (mid * mid <= x) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t m = 0;
    uint64_t prev = A188399_fl(0);
    uint64_t next5 = 0;
    (void)next5;
    for (;;) {
        m++;
        uint64_t f0 = A188399_fl(m);
        uint64_t f1 = A188399_fl(m + 5);
        (void)prev;
        if (f1 - f0 == 3) {
            count++;
            if (count == (uint64_t)n) return (seq_t)m;
        }
    }
}
