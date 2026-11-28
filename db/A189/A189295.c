/*
 * A189295  Zero-one sequence based on the sequence (4n): a(A008586(k))=a(k);
 *          a(A042968(k))=1-a(k), a(1)=0, a(2)=1, a(3)=0.
 * https://oeis.org/A189295
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(4k) = a(k); a(m) = 1 - a(m - floor(m/4)) for m not divisible
 *            by 4, m >= 5; a(1)=1, a(2)=0, a(3)=1 (as listed in the data)
 * Range:     u8 n <= 135, u16 n <= 135, u32 n <= 135, u64 n <= 135,
 *            u128 n <= 135, big any n
 * Validated: partial, pass, 135 terms through n = 135 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t x = n;
    unsigned flip = 0;
    while (x > 3) {
        if ((x & 3) == 0) {
            x >>= 2;
        } else {
            flip ^= 1;
            x -= x / 4;
        }
    }
    unsigned base = (x == 2) ? 0u : 1u;
    return (seq_t)(base ^ flip);
}
