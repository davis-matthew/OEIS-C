/*
 * A170878  First differences of A072272.
 * https://oeis.org/A170878
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A072272(n+1) - A072272(n), where A072272(0)=1,
 *            A072272(2t)=A072272(t), A072272(4t+1)=5*A072272(t),
 *            A072272(4t+3)=3*A072272(2t+1)+2*A072272(t)
 * Range:     i8 n <= 13, i16 n <= 63, i32 n <= 63, i64 n <= 63, i128 n <= 63,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 63 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* Computes f = A072272(m) and s = A072272(2m+1) together */
static void A072272_pair(idx_t m, seq_t *f, seq_t *s)
{
    if (m == 0) {
        *f = 1;
        *s = 5;
        return;
    }
    idx_t t = m >> 1;
    seq_t ft, st;
    A072272_pair(t, &ft, &st);
    if ((m & 1) == 0) {
        *f = ft;
        *s = 5 * ft;
    } else {
        *f = st;
        *s = 3 * st + 2 * ft;
    }
}

seq_t a(idx_t n)
{
    seq_t f0, s0, f1, s1;
    A072272_pair(n, &f0, &s0);
    A072272_pair(n + 1, &f1, &s1);
    return f1 - f0;
}
