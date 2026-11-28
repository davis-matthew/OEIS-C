/*
 * A030384  a(n)=(# 1's)-(# 2's) in first n terms of s=A030373.
 * https://oeis.org/A030384
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (# of 1's) - (# of 2's) among the first n digits of the
 *            base-4 Champernowne sequence A030373 (concatenated base-4
 *            expansions of 1,2,3,...)
 * Range:     u8 n <= 75, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    idx_t ones = 0, twos = 0, consumed = 0;
    idx_t k = 1;
    while (consumed < n) {
        int dg[40];
        int len = 0;
        idx_t t = k;
        while (t > 0) {
            dg[len++] = (int)(t % 4);
            t /= 4;
        }
        for (int i = len - 1; i >= 0 && consumed < n; --i) {
            if (dg[i] == 1) ones++;
            else if (dg[i] == 2) twos++;
            consumed++;
        }
        k++;
    }
    if (ones >= twos) return (seq_t)(ones - twos);
    return (seq_t)0;
}
