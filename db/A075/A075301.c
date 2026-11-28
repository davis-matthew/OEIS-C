/*
 * A075301  Inverse permutation to A075300.
 * https://oeis.org/A075301
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(s) + k, where n+1 = 2^r*(2k+1), s = r+k, T(s) =
 *            s*(s+1)/2 (inverse of A075300, which reads 2^r*(2k+1)-1 along
 *            antidiagonals)
 * Range:     u8 n <= 43, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 63 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t v = (seq_t)n + 1;
    seq_t r = 0;
    while (v % 2 == 0) {
        v = v / 2;
        ++r;
    }
    seq_t k = (v - 1) / 2;
    seq_t s = r + k;
    seq_t t;
    if (s % 2 == 0)
        t = (s / 2) * (s + 1);
    else
        t = s * ((s + 1) / 2);
    return t + k;
}
