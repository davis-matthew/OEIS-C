/*
 * A030382  Length of n-th run of digit 3 in A030373.
 * https://oeis.org/A030382
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 3 in the base-4
 *            Champernowne string A030373 (found by scanning the concatenated
 *            digits)
 * Range:     u8 n <= 87, u16 n <= 87, u32 n <= 87, u64 n <= 87, u128 n <= 87,
 *            big any n
 * Validated: partial, pass, 87 terms through n = 87 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    idx_t count = 0;
    idx_t run = 0;
    for (idx_t k = 1;; ++k) {
        int dg[40];
        int len = 0;
        idx_t m = k;
        while (m > 0) {
            dg[len++] = (int)(m & 3);
            m >>= 2;
        }
        for (int i = len - 1; i >= 0; --i) {
            if (dg[i] == 3) {
                ++run;
            } else if (run > 0) {
                ++count;
                if (count == n) return (seq_t)run;
                run = 0;
            }
        }
    }
}
