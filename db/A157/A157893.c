/*
 * A157893  Values of m in A080075.
 * https://oeis.org/A157893
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = m where A080075(n) = k*2^m + 1 (k odd); i.e. the 2-adic
 *            valuation of A080075(n)-1. A080075: a(1) = 3, a(n) = a(n-1) +
 *            2^round(L(a(n-1))/2), L = number of binary digits
 * Range:     u8 n <= 22, u16 n <= 382, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned A157893_bitlen(seq_t x)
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
        unsigned L = A157893_bitlen(p);
        unsigned t = (L + 1) / 2;
        p = p + (((seq_t)1) << t);
    }
    seq_t x = p - 1;
    seq_t m = 0;
    while (!(x & 1)) {
        x >>= 1;
        ++m;
    }
    return m;
}
