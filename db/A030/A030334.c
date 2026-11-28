/*
 * A030334  Position of n-th 2 in A003137.
 * https://oeis.org/A030334
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 2 in A003137 (base-3
 *            Champernowne digits); computed by scanning the digits of 1, 2,
 *            3, ... written in base 3 and counting 2s
 * Range:     u8 n <= 88, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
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
    idx_t found = 0;
    int dig[64];
    for (idx_t m = 1;; m++) {
        int nd = 0;
        idx_t t = m;
        while (t > 0) {
            dig[nd++] = (int)(t % 3);
            t /= 3;
        }
        for (int i = nd - 1; i >= 0; i--) {
            pos++;
            if (dig[i] == 2) {
                found++;
                if (found == n) return (seq_t)pos;
            }
        }
    }
}
