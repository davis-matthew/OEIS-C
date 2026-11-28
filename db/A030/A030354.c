/*
 * A030354  Position of n-th 0 in A030353.
 * https://oeis.org/A030354
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in A030353, the concatenation of
 *            the base-3 representations of 2k-1 for k = 1, 2, ...; computed
 *            by direct scan over the odd numbers
 * Range:     u8 n <= 53, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t pos = 0, cnt = 0;
    seq_t v = 1;
    for (;;) {
        unsigned char dg[200];
        int len = 0;
        seq_t t = v;
        while (t > 0) {
            dg[len++] = (unsigned char)(int)(t % 3);
            t /= 3;
        }
        for (int i = len - 1; i >= 0; --i) {
            pos++;
            if (dg[i] == 0) {
                cnt++;
                if (cnt == n) return (seq_t)pos;
            }
        }
        v += 2;
    }
}
