/*
 * A195540  Hypotenuses of primitive Pythagorean triples in A195538 and
 *          A195539.
 * https://oeis.org/A195540
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 35*a(n-2) - 35*a(n-4) + a(n-6) for n >= 7, with a(1..6) =
 *            13, 37, 433, 1261, 14701, 42841
 * Range:     u8 n <= 2, u16 n <= 6, u32 n <= 12, u64 n <= 21, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 21 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    static const unsigned init[6] = {13, 37, 433, 1261, 14701, 42841};
    if (n < 1) return (seq_t)0;
    if (n <= 6) return (seq_t)init[n - 1];

    seq_t w[6];
    for (int i = 0; i < 6; ++i) w[i] = (seq_t)init[i];

    /* w[k] holds a(i-6+k) when computing a(i) */
    for (idx_t i = 7; i <= n; ++i) {
        seq_t v = (seq_t)35 * w[4] + w[0];
        v -= (seq_t)35 * w[2];
        w[0] = w[1];
        w[1] = w[2];
        w[2] = w[3];
        w[3] = w[4];
        w[4] = w[5];
        w[5] = v;
    }
    return w[5];
}
