/*
 * A189292  Zero-one sequence based on the sequence (4n): a(A008586(k))=a(k);
 *          a(A042968(k))=1-a(k), a(1)=0, a(2)=0, a(3)=1.
 * https://oeis.org/A189292
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(4k)=a(k); a(A042968(k))=1-a(k) i.e. a(n)=1-a(n-floor(n/4)) for
 *            n not divisible by 4, n>=5; initial a(1)=1, a(2)=1, a(3)=0
 *            (matching the listed terms)
 * Range:     u8 n <= 137, u16 n <= 137, u32 n <= 137, u64 n <= 137,
 *            u128 n <= 137, big any n
 * Validated: partial, pass, 137 terms through n = 137 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    unsigned flip = 0;
    if (n == 0)
        return 0;
    while (n > 3) {
        if ((n & 3) == 0) {
            n >>= 2;
        } else {
            flip ^= 1;
            n = n - n / 4;
        }
    }
    unsigned base = (n == 3) ? 0u : 1u;
    return (seq_t)(base ^ flip);
}
