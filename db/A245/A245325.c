/*
 * A245325  Numerators of an enumeration system of the reduced nonnegative
 *          rational numbers.
 * https://oeis.org/A245325
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = A002487(A059893(A180200(n))), where A180200(1)=1,
 *            A180200(n) = 2*m + [n mod 2 == m mod 2] with m =
 *            A180200(floor(n/2)); A059893 reverses all bits except the
 *            leading one; A002487 is Stern's diatomic series
 * Range:     u8 n <= 100, u16 n <= 100, u32 n <= 100, u64 n <= 100,
 *            u128 n <= 100, big any n
 * Validated: partial, pass, 100 terms through n = 100 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;

    /* bit length of n */
    unsigned len = 0;
    idx_t t = n;
    while (t) { ++len; t >>= 1; }

    /* A180200(n): build from the most significant bit downward */
    idx_t m = 1;
    for (int i = (int)len - 2; i >= 0; --i) {
        idx_t nn = n >> i;                 /* floor(n / 2^i) */
        idx_t bit = nn & 1;
        m = 2 * m + ((bit == (m & 1)) ? 1 : 0);
    }

    /* A059893: reverse all bits but the leading one */
    unsigned mlen = len - 1;               /* m has the same bit length as n */
    idx_t r = m - ((idx_t)1 << mlen);
    idx_t rev = 0;
    for (unsigned i = 0; i < mlen; ++i)
        if (r & ((idx_t)1 << i))
            rev |= (idx_t)1 << (mlen - 1 - i);
    idx_t k = ((idx_t)1 << mlen) | rev;

    /* A002487(k) iteratively */
    seq_t x = 1, y = 0;
    while (k) {
        if (k & 1) y += x;
        else x += y;
        k >>= 1;
    }
    return y;
}
