/*
 * A031318  Position of n-th 5 in A031312.
 * https://oeis.org/A031318
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 5 in the concatenation of the
 *            odd numbers 1,3,5,7,... (A031312); computed by direct scan
 * Range:     u8 n <= 31, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t pos = 0;
    idx_t cnt = 0;
    seq_t k = 1;
    for (;;) {
        int dig[64];
        int d = 0;
        seq_t t = k;
        while (t > 0) {
            dig[d++] = (int)(t % 10);
            t /= 10;
        }
        for (int j = 0; j < d; j++) {
            if (dig[d - 1 - j] == 5) {
                cnt++;
                if (cnt == n) {
                    return pos + (seq_t)(j + 1);
                }
            }
        }
        pos += (seq_t)d;
        k += 2;
    }
}
