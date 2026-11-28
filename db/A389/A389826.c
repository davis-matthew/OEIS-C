/*
 * A389826  a(n) = floor(n*A030101(n)/(n + A030101(n))).
 * https://oeis.org/A389826
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = floor(n*A030101(n)/(n + A030101(n))), where A030101(n) is
 *            n with its binary digits reversed
 * Range:     u8 n <= 73, u16 n <= 73, u32 n <= 73, u64 n <= 73, u128 n <= 73,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 73 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A030101_a(idx_t n)
{
    seq_t rev = 0;
    while (n > 0) {
        rev = (rev << 1) | (seq_t)(n & 1);
        n >>= 1;
    }
    return rev;
}

seq_t a(idx_t n)
{
    seq_t x = (seq_t)n;
    seq_t r = A030101_a(n);
    return (x * r) / (x + r);
}
