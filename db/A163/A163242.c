/*
 * A163242  Row sums of A163233 and A163235.
 * https://oeis.org/A163242
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} (2*I(G(i)) + I(G(n-i))) = 3*Sum_{i=0..n}
 *            I(G(i)), where G(i) = i XOR floor(i/2) (A003188) and I(x)
 *            spreads the bits of x to even positions (A000695). This is the
 *            sum of the n-th antidiagonal of A163233
 * Range:     u8 n <= 7, u16 n <= 43, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A163242_spread(seq_t v)
{
    seq_t r = 0;
    seq_t p = 1;
    while (v != 0) {
        if ((v & 1) != 0)
            r += p;
        v >>= 1;
        p *= 4;
    }
    return r;
}

seq_t a(idx_t n)
{
    seq_t s = 0;
    for (idx_t i = 0; i <= n; i++) {
        seq_t x = (seq_t)i;
        seq_t g = x ^ (x >> 1);
        s += A163242_spread(g);
    }
    return s * 3;
}
