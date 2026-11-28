/*
 * A356106  a(n) = A001950(A022839(n)).
 * https://oeis.org/A356106
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A001950(A022839(n)) = m + floor(m*phi), m =
 *            floor(n*sqrt(5)), phi = (1+sqrt(5))/2
 * Range:     u8 n <= 3, u16 n <= 51, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   isqrt_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_seq.h"

seq_t a(idx_t n)
{
    seq_t N = (seq_t)n;
    /* A022839(n) = floor(sqrt(5 n^2)) */
    seq_t m = isqrt_seq(5 * N * N);
    /* A001950(m) = m + floor((m + sqrt(5 m^2))/2) */
    seq_t r = isqrt_seq(5 * m * m);
    return m + (m + r) / 2;
}
