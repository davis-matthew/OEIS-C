/*
 * A064707  Inverse square of permutation defined by A003188.
 * https://oeis.org/A064707
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look, easy
 * Formula:   a(n) = A180200(A233279(n)), a(0) = 0
 * Range:     u8 n <= 255, u16 n <= 8191, u32 n <= 8191, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8192 terms through n = 8191 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A233279_a(idx_t n)
{
    seq_t g = (seq_t)n;
    seq_t s = (seq_t)n;
    while (s > 0) {
        s >>= 1;
        g ^= s;
    }
    if (g == 0) return (seq_t)0;

    seq_t t = g;
    seq_t p = 1;
    while (t > 1) {
        t >>= 1;
        p <<= 1;
    }
    return (p << 1) - 1 - (g - p);
}

static seq_t A180200_a(seq_t n)
{
    if (n < 2)
        return n;
    seq_t m = A180200_a(n >> 1);
    seq_t res = 2 * m;
    if ((n & 1) == (m & 1))
        res += 1;
    return res;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    return A180200_a(A233279_a(n));
}
