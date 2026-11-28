/*
 * A120701  Number of unit circles which fit touching a circle of radius n-1,
 *          i.e., with their centers on a circle of radius n.
 * https://oeis.org/A120701
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = floor(Pi / arcsin(1/n)), a(1) = 2: the largest k with
 *            k arcsin(1/n) <= Pi, in long double. (It is not floor(n Pi): Pi /
 *            arcsin(1/n) = n Pi - Pi/(6n) - ..., which is just below 355 at
 *            n = 113.)
 * Range:     u8 n <= 81, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

seq_t a(idx_t n)
{
    const long double PI = 3.141592653589793238462643383279502884L;
    if (n <= 1) return (seq_t)2;
    return (seq_t)(uint64_t)floorl(PI / asinl(1.0L / (long double)n));
}
