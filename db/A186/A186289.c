/*
 * A186289  Adjusted joint rank sequence of (f(i)) and (g(j)) with f(i) before
 *          g(j) when f(i)=g(j), where f and g are the squares and pentagonal
 *          numbers. Complement of A186288.
 * https://oeis.org/A186289
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n + floor(sqrt(n*(3*n-1)/2))
 * Range:     u8 n <= 13, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A186289_isqrt(seq_t v)
{
    seq_t res = 0;
    seq_t bit = 1;
    while (bit <= v / 4) bit *= 4;
    while (bit != 0) {
        if (v >= res + bit) {
            v -= res + bit;
            res = (res >> 1) + bit;
        } else {
            res >>= 1;
        }
        bit >>= 2;
    }
    return res;
}

seq_t a(idx_t n)
{
    seq_t N = (seq_t)n;
    seq_t P = N * (3 * N - 1) / 2;
    return N + A186289_isqrt(P);
}
