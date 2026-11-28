/*
 * A338277  Greatest integer whose square root is less than or equal to
 *          Sum_{j=0..n} sqrt(j).
 * https://oeis.org/A338277
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = floor(s^2), s = sum_{j=0..n} sqrt(j), s summed in long
 *            double with compensation (the old fixed-point sum lost up to 1 unit
 *            per term)
 * Range:     u8 n <= 7, u16 n <= 52, u32 n <= 2000, u64 n <= 2000,
 *            u128 n <= 2000, big any n
 * Validated: full, pass, 2001 terms through n = 2000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

seq_t a(idx_t n)
{
    long double s = 0.0L, c = 0.0L;
    uint64_t j;
    for (j = 1; j <= (uint64_t)n; j++) {     /* Kahan summation */
        long double y = sqrtl((long double)j) - c, t = s + y;
        c = (t - s) - y;
        s = t;
    }
    return (seq_t)(uint64_t)floorl(s * s);
}
