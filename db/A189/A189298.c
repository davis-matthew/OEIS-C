/*
 * A189298  Zero-one sequence based on the sequence (4n): a(A008586(k))=a(k);
 *          a(A042968(k))=1-a(k), a(1)=0, a(2)=1, a(3)=1.
 * https://oeis.org/A189298
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = a(n/4) if 4|n; a(n) = 1 - a(n - floor(n/4)) otherwise (n
 *            >= 4); a(1) = 1, a(2) = 0, a(3) = 0
 * Range:     u8 n <= 136, u16 n <= 136, u32 n <= 136, u64 n <= 136,
 *            u128 n <= 136, big any n
 * Validated: partial, pass, 136 terms through n = 136 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    unsigned flips = 0;
    while (n > 3) {
        if (n % 4 == 0) {
            n /= 4;
        } else {
            flips ^= 1;
            n -= n / 4;
        }
    }
    unsigned base = (n == 1) ? 1u : 0u;
    return (seq_t)(base ^ flips);
}
