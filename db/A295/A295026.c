/*
 * A295026  a(n) = floor(Pi*(n + sqrt(2))^2).
 * https://oeis.org/A295026
 *
 * Offset:    -1    (a(-1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = floor(Pi (n + sqrt 2)^2), in long double (relative error
 *            about 1e-19; the old code used Pi ~ 104348/33215, off by 1e-9)
 * Range:     u8 n <= 7, u16 n <= 143, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5002 terms through n = 5000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

seq_t a(idx_t n)
{
    const long double PI = 3.141592653589793238462643383279502884L;
    const long double R2 = 1.414213562373095048801688724209698079L;
    long double x = (long double)(int64_t)n + R2;
    return (seq_t)(int64_t)floorl(PI * x * x);
}
