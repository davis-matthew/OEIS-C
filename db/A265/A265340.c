/*
 * A265340  Number of iterations of A265339 needed to reach zero; a(0) = 0;
 *          for n >= 1, a(n) = 1 + a(A265339(n)).
 * https://oeis.org/A265340
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 0; for n >= 1, a(n) = A070939(A263273(n)), i.e. the bit
 *            length of A263273(n) (A263273 = reverse base-3 digits after
 *            stripping trailing zeros, then multiply back by 3^k)
 * Range:     u8 n <= 244, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16385 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A265340_rev3(seq_t n)
{
    if (n == 0)
        return (seq_t)0;
    seq_t temp = n;
    seq_t p3 = (seq_t)1;
    while ((temp % 3) == 0) {
        temp /= 3;
        p3 *= 3;
    }
    seq_t rev = (seq_t)0;
    seq_t m = temp;
    while (m > 0) {
        rev = rev * 3 + (m % 3);
        m /= 3;
    }
    return rev * p3;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    seq_t x = A265340_rev3((seq_t)n);
    seq_t bits = (seq_t)0;
    while (x > 0) {
        ++bits;
        x >>= 1;
    }
    return bits;
}
