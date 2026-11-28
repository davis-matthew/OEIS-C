/*
 * A244528  Bisection of A030190 or of A030302.
 * https://oeis.org/A244528
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(n) = A030302(2n), the 2n-th bit of the binary Champernowne
 *            word 1,10,11,100,
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t rem = (seq_t)n * 2;
    rem -= 1; /* 0-based position in A030302 */
    unsigned len = 1;
    while (1) {
        seq_t count = ((seq_t)1) << (len - 1);
        seq_t bits = count * (seq_t)len;
        if (rem < bits) break;
        rem -= bits;
        len++;
    }
    seq_t index = rem / (seq_t)len;
    unsigned offset = (unsigned)(rem % (seq_t)len);
    seq_t number = (((seq_t)1) << (len - 1)) + index;
    unsigned shift = len - 1 - offset;
    return (number >> shift) & 1;
}
