/*
 * A049741  a(n)=T(n,n+1), array T as in A049735.
 * https://oeis.org/A049741
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of lattice points (x,y) with x^2+y^2 <=
 *            n^2+(n+1)^2 = 2n^2+2n+1 (Gauss circle count, computed by a
 *            two-pointer scan)
 * Range:     u8 n <= 5, u16 n <= 39, u32 n <= 39, u64 n <= 39, u128 n <= 39,
 *            big any n
 * Validated: partial, pass, 40 terms through n = 39 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t N = (seq_t)n;
    seq_t R = 2 * N * N + 2 * N + 1;

    /* floor sqrt of R by binary search; sqrt(R) < 2n+2 */
    seq_t lo = 0, hi = 2 * N + 2;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo + 1) / 2;
        if (mid * mid <= R)
            lo = mid;
        else
            hi = mid - 1;
    }
    seq_t m = lo;

    seq_t count = 0;
    seq_t y = m;
    for (seq_t x = 0; x <= m; ++x) {
        seq_t rem = R - x * x;
        while (y > 0 && y * y > rem)
            --y;
        seq_t contrib = 2 * y + 1;
        if (x == 0)
            count += contrib;
        else
            count += 2 * contrib;
    }
    return count;
}
