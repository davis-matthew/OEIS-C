/*
 * A030590  Position of n-th 1 in A030588.
 * https://oeis.org/A030590
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 1 in the concatenation of
 *            base-6 representations of 1,3,5,7,... (A030588); computed by
 *            scanning odd numbers
 * Range:     u8 n <= 57, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t pos = 0;      /* digits consumed so far */
    idx_t count = 0;    /* ones seen so far */
    seq_t odd = 1;

    while (1) {
        unsigned char digs[200];
        int len = 0;
        seq_t t = odd;
        do {
            digs[len++] = (unsigned char)(int)(t % 6);
            t /= 6;
        } while (t > 0);

        /* digs[len-1] is most significant */
        for (int i = len - 1; i >= 0; --i) {
            if (digs[i] == 1) {
                ++count;
                if (count == n) {
                    return (seq_t)(pos + (idx_t)(len - 1 - i) + 1);
                }
            }
        }
        pos += (idx_t)len;
        odd += 2;
    }
}
