/*
 * A030591  Position of n-th 2 in A030588.
 * https://oeis.org/A030591
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 2 in the concatenation of the
 *            base-6 representations of the odd numbers 1, 3, 5, ...
 *            (A030588); computed by scanning
 * Range:     u8 n <= 33, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t cum = 0;      /* digits consumed so far */
    idx_t cnt = 0;      /* 2s found so far */
    seq_t odd = 1;

    while (1) {
        int digs[130];
        int len = 0;
        seq_t t = odd;
        do {
            digs[len++] = (int)(long long)(t % 6);
            t /= 6;
        } while (t > 0);

        /* digs[len-1] is most significant digit */
        for (int i = len - 1; i >= 0; --i) {
            cum++;
            if (digs[i] == 2) {
                cnt++;
                if (cnt == n) return (seq_t)cum;
            }
        }
        odd += 2;
    }
}
