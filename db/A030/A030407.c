/*
 * A030407  Length of n-th run of digit 0 in A030401.
 * https://oeis.org/A030407
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of 0s in the concatenated
 *            base-4 expansions of 1,3,5,... (A030401); found by scanning odd
 *            numbers in order
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t remaining = n;
    for (uint64_t m = 1;; m += 2) {
        int d[40];
        int len = 0;
        uint64_t t = m;
        while (t > 0) {
            d[len++] = (int)(t & 3);
            t >>= 2;
        }
        /* d[len-1] is the most significant digit; scan from it downward */
        int run = 0;
        for (int i = len - 1; i >= 0; --i) {
            if (d[i] == 0) {
                ++run;
            } else {
                if (run > 0) {
                    if (--remaining == 0)
                        return (seq_t)run;
                    run = 0;
                }
            }
        }
        /* odd numbers end in a nonzero digit, so no run is left open */
    }
}
