/*
 * A341489  Third row of A341458.
 * https://oeis.org/A341489
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A341458(3,n) = floor(P/2)+1, where P =
 *            A341288(A000069(3), A000069(n)) = A341288(4, A000069(n)), which
 *            flips bit 1 of each set bit's position, i.e. swaps the two low
 *            bit-pairs of every nibble of A000069(n)
 * Range:     u8 n <= 128, u16 n <= 2048, u32 n <= 2048, u64 n <= 2048,
 *            u128 n <= 2048, big any n
 * Validated: full, pass, 2048 terms through n = 2048 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t k = n - 1;
    idx_t x = k;
    int parity = 0;
    while (x) {
        parity ^= (int)(x & 1);
        x >>= 1;
    }
    /* odious number A000069(n) */
    seq_t m = (seq_t)k * 2 + (seq_t)(parity ? 0 : 1);

    seq_t res = 0;
    int shift = 0;
    while (m != 0) {
        unsigned nib = (unsigned)(m & 15);
        unsigned sw = ((nib & 3u) << 2) | (nib >> 2);
        res |= ((seq_t)sw) << shift;
        m >>= 4;
        shift += 4;
    }
    return (res >> 1) + 1;
}
