/*
 * A190699  Positions of 0 in A190698.
 * https://oeis.org/A190699
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A190698(m) = 0, i.e. {m*sqrt(3)} <
 *            (2-sqrt(3))/4; found by scanning m with exact integer test
 *            3(4m+1)^2 < (4*floor(m*sqrt(3))+2)^2
 * Range:     u8 none, u16 n <= 4, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    seq_t s = 0; /* floor(m*sqrt(3)) */
    while (1) {
        m++;
        seq_t sm = (seq_t)m;
        seq_t m2 = 3 * sm * sm;
        while ((s + 1) * (s + 1) <= m2)
            s++;
        seq_t t = 4 * sm + 1;
        seq_t lhs = 3 * t * t;
        seq_t r = 4 * s + 2;
        seq_t rhs = r * r;
        if (lhs < rhs) {
            count++;
            if (count == n)
                return sm;
        }
    }
}
