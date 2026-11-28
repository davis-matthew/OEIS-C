/*
 * A031263  Length of n-th run of digit 3 in A031253.
 * https://oeis.org/A031263
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 3 in the
 *            concatenation of base-5 representations of 1,3,5,... (A031253);
 *            computed by streaming the digits and counting runs
 * Range:     u8 n <= 87, u16 n <= 87, u32 n <= 87, u64 n <= 87, u128 n <= 87,
 *            big any n
 * Validated: partial, pass, 87 terms through n = 87 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;

    idx_t runs = 0;      /* completed runs of 3s so far */
    idx_t cur = 0;       /* length of current run */

    for (uint64_t odd = 1; ; odd += 2) {
        unsigned char digs[40];
        int len = 0;
        uint64_t tmp = odd;
        do {
            digs[len++] = (unsigned char)(tmp % 5);
            tmp /= 5;
        } while (tmp != 0);

        for (int i = len - 1; i >= 0; --i) {
            if (digs[i] == 3) {
                ++cur;
            } else if (cur > 0) {
                ++runs;
                if (runs == n) return (seq_t)cur;
                cur = 0;
            }
        }
    }
}
