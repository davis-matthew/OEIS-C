/*
 * A189126  Zero-one sequence based on the sequence (4n-2):
 *          a(A016825(k))=a(k); a(A042965(k))=1-a(k), a(1)=0.
 * https://oeis.org/A189126
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=1; a(4k-2)=a(k); a(S(k))=1-a(k) for k>=2, where S(k) is the
 *            k-th positive integer not congruent to 2 (mod 4)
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
    unsigned flips = 0;
    while (n > 1) {
        if (n % 4 == 2) {
            n = (n + 2) / 4;
        } else {
            idx_t q = n / 4;
            idx_t r = n % 4;
            idx_t k = 3 * q + (r == 1 ? 1 : (r == 3 ? 2 : 0));
            n = k;
            flips ^= 1u;
        }
    }
    /* a(1) = 1 per the listed data */
    return (seq_t)(1u ^ flips);
}
