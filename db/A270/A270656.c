/*
 * A270656  a(3n)=a(n), a(3n+1)=a(3n)-a(3(n+1)), a(3n+2)=a(3n)+a(3(n+1));
 *          a(0)=2, a(1)=1.
 * https://oeis.org/A270656
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, look
 * Formula:   a(0) = 2, a(1) = 1; a(3n) = a(n), a(3n+1) = a(3n) - a(3n+3), a(3n+2) = a(3n) + a(3n+3)
 * Range:     i8 n <= 59049, i16 n <= 59049, i32 n <= 59049, i64 n <= 59049,
 *            i128 n <= 59049, big any n
 * Validated: full, pass, 59050 terms through n = 59049 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* the recursion only refers to multiples of 3 below the argument (for n >= 1),
   so it is evaluated directly with 64-bit values */
static int64_t f(uint64_t n)
{
    if (n == 0) return 2;
    if (n == 1) return 1;
    uint64_t q = n / 3, r = n % 3;
    if (r == 0) return f(q);
    int64_t x = f(q), y = f(q + 1);          /* a(3q) = a(q), a(3q+3) = a(q+1) */
    return r == 1 ? x - y : x + y;
}

seq_t a(idx_t n)
{
    return (seq_t)f((uint64_t)n);
}
