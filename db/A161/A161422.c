/*
 * A161422  a(n) = A161418(n)/6.
 * https://oeis.org/A161422
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  more, nonn, less
 * Formula:   a(n) = A161418(n)/6; equivalently a(0..3) = 0, a(4) = 1, for
 *            even n >= 6 a(n) = 2*a(n-2), for odd n >= 5 a(n) = a(n-1) +
 *            a(n-4)
 * Range:     u8 n <= 9, u16 n <= 9, u32 n <= 9, u64 n <= 9, u128 n <= 9,
 *            big any n
 * Validated: partial, pass, 10 terms through n = 9 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t w1 = 0, w2 = 0, w3 = 0, w4 = 0; /* a(i-1), a(i-2), a(i-3), a(i-4) */
    idx_t i;
    seq_t v = 0;

    if (n <= 3) return (seq_t)0;

    for (i = 4; i <= n; ++i) {
        if (i == 4) {
            v = (seq_t)1;
        } else if ((i & 1) == 0) {
            v = w2 + w2;
        } else {
            v = w1 + w4;
        }
        w4 = w3;
        w3 = w2;
        w2 = w1;
        w1 = v;
    }
    return w1;
}
