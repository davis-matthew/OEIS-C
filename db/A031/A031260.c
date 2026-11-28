/*
 * A031260  Length of n-th run of digit 0 in A031253.
 * https://oeis.org/A031260
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of 0's in the
 *            concatenation of base-5 representations of 1,3,5,7,...
 *            (A031253); computed by direct scan
 * Range:     u8 n <= 79, u16 n <= 79, u32 n <= 79, u64 n <= 79, u128 n <= 79,
 *            big any n
 * Validated: partial, pass, 79 terms through n = 79 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    idx_t count = 0;
    for (uint64_t odd = 1; ; odd += 2) {
        unsigned char digs[40];
        int len = 0;
        uint64_t tmp = odd;
        do {
            digs[len++] = (unsigned char)(tmp % 5);
            tmp /= 5;
        } while (tmp != 0);

        /* scan most significant digit first */
        int i = len - 1;
        while (i >= 0) {
            if (digs[i] == 0) {
                int run = 0;
                while (i >= 0 && digs[i] == 0) {
                    ++run;
                    --i;
                }
                ++count;
                if (count == n) return (seq_t)run;
            } else {
                --i;
            }
        }
    }
}
