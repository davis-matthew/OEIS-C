/*
 * A350747  Number of iterations required to terminate trajectory mapping
 *          described in A349824.
 * https://oeis.org/A350747
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of iterations of f (f = A349824) from n to reach
 *            the first member of the periodic part of its trajectory (fixed
 *            point, or 28/33 cycle); computed by direct iteration
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A349824_f(uint64_t n)
{
    if (n <= 1)
        return 0;
    uint64_t m = n, omega = 0, sum_pf = 0;
    while ((m & 1ULL) == 0) {
        omega++;
        sum_pf += 2;
        m >>= 1;
    }
    for (uint64_t d = 3; d <= (m / d); d += 2) {
        while (m % d == 0) {
            omega++;
            sum_pf += d;
            m /= d;
        }
    }
    if (m > 1) {
        omega++;
        sum_pf += m;
    }
    return omega * sum_pf;
}

seq_t a(idx_t n)
{
    uint64_t x = (uint64_t)n;
    seq_t steps = 0;
    for (;;) {
        if (x == 28 || x == 33)
            break;
        uint64_t y = A349824_f(x);
        if (y == x)
            break;
        x = y;
        steps++;
    }
    return steps;
}
