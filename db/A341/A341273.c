/*
 * A341273  If A261283(n) = 0, then a(n) = n, otherwise a(n) is obtained by
 *          flipping the A261283(n)-th rightmost bit in the binary expansion
 *          of n.
 * https://oeis.org/A341273
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look, base
 * Formula:   k = A261283(n) = XOR of (i+1) over set bits i of n; a(n) = n if
 *            k = 0, else n with its k-th rightmost bit flipped (n XOR
 *            2^(k-1))
 * Range:     u8 n <= 128, u16 n <= 32768, u32 n <= 32768, u64 n <= 32768,
 *            u128 n <= 32768, big any n
 * Validated: full, pass, 32769 terms through n = 32768 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned A341273_xorbits(idx_t n)
{
    unsigned result = 0;
    unsigned bit = 0;
    while (n) {
        if (n & 1U) {
            result ^= (bit + 1);
        }
        n >>= 1;
        ++bit;
    }
    return result;
}

seq_t a(idx_t n)
{
    unsigned k = A341273_xorbits(n);
    seq_t v = (seq_t)n;
    if (k == 0) {
        return v;
    }
    seq_t p = 1;
    for (unsigned i = 1; i < k; ++i) {
        p *= 2;
    }
    return v ^ p;
}
