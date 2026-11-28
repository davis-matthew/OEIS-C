/*
 * A030356  Position of n-th 2 in A030353.
 * https://oeis.org/A030356
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 2 in A030353, the
 *            concatenation of the base-3 representations of 1, 3, 5, 7, ...;
 *            computed by a linear scan
 * Range:     u8 n <= 54, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t cnt = 0;
    uint64_t pos = 0;
    uint64_t v;
    for (v = 1;; v += 2) {
        int d[64];
        int len = 0;
        uint64_t t = v;
        while (t > 0) {
            d[len++] = (int)(t % 3);
            t /= 3;
        }
        for (int i = len - 1; i >= 0; --i) {
            pos++;
            if (d[i] == 2) {
                cnt++;
                if (cnt == (uint64_t)n) return (seq_t)pos;
            }
        }
    }
}
