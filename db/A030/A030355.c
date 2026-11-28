/*
 * A030355  Position of n-th 1 in A030353.
 * https://oeis.org/A030355
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A030353, the digits of 1, 3, 5,
 *            7, ... (2k-1) written in base 3 and concatenated; computed by
 *            scanning the digits
 * Range:     u8 n <= 58, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t pos = 0;
    idx_t cnt = 0;
    seq_t v = 1;
    while (1) {
        unsigned char dg[200];
        int len = 0;
        seq_t t = v;
        while (t > 0) {
            dg[len++] = (unsigned char)(long long)(t % 3);
            t /= 3;
        }
        for (int i = len - 1; i >= 0; --i) {
            pos++;
            if (dg[i] == 1) {
                cnt++;
                if (cnt == n) return pos;
            }
        }
        v += 2;
    }
}
