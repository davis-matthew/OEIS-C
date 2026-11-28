/*
 * A030594  Position of n-th 5 in A030588.
 * https://oeis.org/A030594
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 5 in the concatenation of
 *            base-6 representations of the odd numbers 1, 3, 5, ...
 *            (A030588); computed by a direct scan
 * Range:     u8 n <= 47, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t pos = 0;      /* digits emitted so far */
    idx_t count = 0;    /* number of 5s seen so far */
    idx_t odd = 1;

    for (;;) {
        unsigned char d[70];
        int len = 0;
        idx_t t = odd;
        do {
            d[len++] = (unsigned char)(t % 6);
            t /= 6;
        } while (t > 0);

        /* d[len-1] is the most significant digit */
        for (int i = len - 1; i >= 0; --i) {
            ++pos;
            if (d[i] == 5) {
                ++count;
                if (count == n) return (seq_t)pos;
            }
        }
        odd += 2;
    }
}
