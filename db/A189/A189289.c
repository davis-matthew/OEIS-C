/*
 * A189289  Zero-one sequence based on the sequence (4n): a(A008586(k))=a(k);
 *          a(A042968(k))=1-a(k), a(1)=0, a(2)=0, a(3)=0.
 * https://oeis.org/A189289
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(4k)=a(k); for n not divisible by 4, a(n)=1-a(n-floor(n/4));
 *            a(1)=a(2)=a(3)=1 (as in the listed terms)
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
    int flips = 0;
    while (n > 3) {
        if (n % 4 == 0) {
            n /= 4;
        } else {
            n = n - n / 4;
            flips ^= 1;
        }
    }
    /* base value is 1 for n = 1, 2, 3 */
    return (seq_t)(flips ? 0 : 1);
}
