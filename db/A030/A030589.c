/*
 * A030589  Position of n-th 0 in A030588.
 * https://oeis.org/A030589
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in the digit string formed by
 *            concatenating the base-6 representations of the odd numbers 1,
 *            3, 5, ... (A030588); found by direct scan
 * Range:     u8 n <= 14, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t zeros = 0;        /* zeros seen so far */
    seq_t pos = 0;          /* digits consumed so far */
    seq_t odd = 1;          /* current odd number */

    while (1) {
        int digs[128];
        int len = 0;
        int z = 0;
        seq_t t = odd;
        do {
            int d = (int)(t % 6);
            digs[len++] = d;
            if (d == 0) z++;
            t /= 6;
        } while (t > 0);

        if (zeros + (idx_t)z >= n) {
            /* digs holds least significant first; scan from most significant */
            for (int i = len - 1; i >= 0; --i) {
                if (digs[i] == 0) {
                    ++zeros;
                    if (zeros == n) {
                        return pos + (seq_t)(len - i);
                    }
                }
            }
        }
        zeros += (idx_t)z;
        pos += (seq_t)len;
        odd += 2;
    }
}
