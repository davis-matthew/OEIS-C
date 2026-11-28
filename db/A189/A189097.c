/*
 * A189097  Zero-one sequence based on the sequence (3k-1):
 *          a(A016789(k))=a(k); a(A032766(k))=1-a(k), a(1)=0.
 * https://oeis.org/A189097
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=1 (per listed data); a(3k-1)=a(k); a(floor(3k/2))=1-a(k)
 *            for k>=2 (the other indices)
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
        idx_t r = n % 3;
        if (r == 2) {
            n = (n + 1) / 3;
        } else {
            n = 2 * (n / 3) + (r == 1 ? 1 : 0);
            flips++;
        }
    }
    return (seq_t)(1u ^ (flips & 1u));
}
