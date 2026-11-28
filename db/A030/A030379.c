/*
 * A030379  Length of n-th run of digit 0 in A030373.
 * https://oeis.org/A030379
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of 0's in the
 *            concatenation of base-4 representations of 1,2,3,... (A030373);
 *            computed by scanning the integers in order
 * Range:     u8 n <= 759, u16 n <= 759, u32 n <= 759, u64 n <= 759,
 *            u128 n <= 759, big any n
 * Validated: full, pass, 759 terms through n = 759 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    idx_t count = 0;
    for (idx_t m = 1;; ++m) {
        int dg[40];
        int len = 0;
        idx_t t = m;
        while (t > 0) {
            dg[len++] = (int)(t & 3);
            t >>= 2;
        }
        /* process digits from most significant to least */
        int run = 0;
        for (int i = len - 1; i >= 0; --i) {
            if (dg[i] == 0) {
                ++run;
            } else if (run > 0) {
                ++count;
                if (count == n) return (seq_t)run;
                run = 0;
            }
        }
        if (run > 0) {
            ++count;
            if (count == n) return (seq_t)run;
        }
    }
}
