/*
 * A187971  Positions of 1 in A187969; complement of A187970.
 * https://oeis.org/A187971
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that floor((k+3)*sqrt(2)) - floor(k*sqrt(2))
 *            - 4 = 1 (A187969(k)=1); computed by a linear scan with exact
 *            integer square roots
 * Range:     u8 n <= 62, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t cnt = 0;
    uint64_t g = 0;   /* floor(m*sqrt2) */
    uint64_t h = 4;   /* floor((m+3)*sqrt2) */
    uint64_t m = 0;
    uint64_t target = (uint64_t)n;
    while (cnt < target) {
        m++;
        uint64_t s = 2ULL * m * m;
        while ((g + 1) * (g + 1) <= s) g++;
        uint64_t t = (m + 3) * (m + 3) * 2ULL;
        while ((h + 1) * (h + 1) <= t) h++;
        if (h - g - 4ULL == 1ULL) cnt++;
    }
    return (seq_t)m;
}
