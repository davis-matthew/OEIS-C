/*
 * A030333  Position of n-th 1 in A003137.
 * https://oeis.org/A030333
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A003137 (base-3 Champernowne
 *            digits of 1,2,3,...); computed by scanning the digit stream
 * Range:     u8 n <= 102, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t pos = 0;
    idx_t count = 0;
    for (idx_t m = 1;; m++) {
        int d[64];
        int len = 0;
        idx_t t = m;
        while (t > 0) {
            d[len++] = (int)(t % 3);
            t /= 3;
        }
        for (int i = len - 1; i >= 0; i--) {
            pos++;
            if (d[i] == 1) {
                count++;
                if (count == n) return (seq_t)pos;
            }
        }
    }
}
