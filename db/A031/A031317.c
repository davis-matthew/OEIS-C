/*
 * A031317  Position of n-th 4 in A031312.
 * https://oeis.org/A031317
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 4 in the concatenation of the
 *            odd numbers 1,3,5,7,9,11,13,... (A031312); computed by direct
 *            scan
 * Range:     u8 n <= 10, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t pos = 0;
    idx_t cnt = 0;
    seq_t m = 1;
    for (;;) {
        unsigned char dg[48];
        int len = 0;
        seq_t t = m;
        while (t > 0) {
            dg[len++] = (unsigned char)(t % 10);
            t /= 10;
        }
        for (int i = len - 1; i >= 0; --i) {
            pos++;
            if (dg[i] == 4) {
                cnt++;
                if (cnt == n) return pos;
            }
        }
        m += 2;
    }
}
