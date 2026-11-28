/*
 * A031261  Length of n-th run of digit 1 in A031253.
 * https://oeis.org/A031261
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of 1's in the digit string
 *            of A031253 (base-5 representations of 1,3,5,... concatenated);
 *            computed by scanning the digits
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
    if (n == 0) return 0;
    idx_t count = 0;
    idx_t cur = 0;
    for (uint64_t odd = 1; ; odd += 2) {
        unsigned char digs[40];
        int len = 0;
        uint64_t t = odd;
        do {
            digs[len++] = (unsigned char)(t % 5);
            t /= 5;
        } while (t != 0);
        for (int i = len - 1; i >= 0; --i) {
            if (digs[i] == 1) {
                ++cur;
            } else if (cur > 0) {
                ++count;
                if (count == n) return (seq_t)cur;
                cur = 0;
            }
        }
    }
}
