/*
 * A206774  First differences of A033922.
 * https://oeis.org/A206774
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, base
 * Formula:   a(n) = A033922(n) - A033922(n-1), A033922(0) = 1,
 *            A033922(m) = Sum over set bits 2^k of m of A033922(k)
 * Range:     i8 n <= 16383, i16 n <= 16383, i32 n <= 16383, i64 n <= 16383,
 *            i128 n <= 16383, big any n
 * Validated: full, pass, 16383 terms through n = 16383 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int64_t b33922(uint64_t m)
{
    if (m == 0) return 1;
    int64_t s = 0;
    for (uint64_t k = 0; k < 64; k++)
        if ((m >> k) & 1) s += b33922(k);
    return s;
}

seq_t a(idx_t n)
{
    return (seq_t)(b33922((uint64_t)n) - b33922((uint64_t)n - 1));
}
