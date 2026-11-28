/*
 * A338248  Nonnegative values in A053985, in order of appearance.
 * https://oeis.org/A338248
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(0) = 0; a(n) = A053985(A053738(n)) for n > 0 (A053738(n) = nth
 *            number with odd binary length)
 * Range:     u8 n <= 85, u16 n <= 5461, u32 n <= 5461, u64 n <= 5461,
 *            u128 n <= 5461, big any n
 * Validated: full, pass, 5462 terms through n = 5461 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    seq_t nn = (seq_t)n;
    seq_t cum = 0;
    seq_t p = 1; /* count of numbers in block: 2^(L-1) */
    while (cum + p < nn) {
        cum += p;
        p = p * 4;
    }
    seq_t m = p + (nn - cum - 1);

    /* A053985(m): sum bits at even positions minus bits at odd positions */
    seq_t pos = 0, neg = 0;
    seq_t term = 1;
    int parity = 0;
    while (m != 0) {
        if ((m & 1) != 0) {
            if (parity == 0) pos += term;
            else neg += term;
        }
        term = term * 2;
        parity ^= 1;
        m >>= 1;
    }
    return pos - neg;
}
