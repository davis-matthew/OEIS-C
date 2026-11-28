/*
 * A157892  Values of k in A080075.
 * https://oeis.org/A157892
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = odd part of (P(n) - 1), where P = A080075 (Proth
 *            numbers), P(1) = 3, P(n) = P(n-1) + 2^round(L(P(n-1))/2), L(x) =
 *            number of binary digits of x
 * Range:     u8 n <= 22, u16 n <= 382, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned A157892_bitlen(seq_t x)
{
    unsigned len = 0;
    while (x) {
        x >>= 1;
        ++len;
    }
    return len;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    seq_t p = (seq_t)3;
    for (idx_t i = 1; i < n; ++i) {
        unsigned L = A157892_bitlen(p);
        unsigned t = (L + 1) / 2;
        p = p + (((seq_t)1) << t);
    }
    seq_t y = p - 1;
    while ((y & 1) == 0) y >>= 1;
    return y;
}
