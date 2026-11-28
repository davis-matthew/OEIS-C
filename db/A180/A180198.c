/*
 * A180198  a(n) = A180200(A180200(n)).
 * https://oeis.org/A180198
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A180200(A180200(n)); A180200(0)=0, A180200(1)=1,
 *            A180200(n) = 2*m + [n mod 2 == m mod 2] with m =
 *            A180200(floor(n/2))
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A180200_f(seq_t n)
{
    if (n < 2)
        return n;

    seq_t m = A180200_f(n >> 1);
    seq_t res = 2 * m;

    if ((n & 1) == (m & 1))
        res += 1;

    return res;
}

seq_t a(idx_t n)
{
    seq_t x = (seq_t)n;
    return A180200_f(A180200_f(x));
}
