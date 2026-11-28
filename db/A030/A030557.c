/*
 * A030557  Length of n-th run of digit 1 in A030548.
 * https://oeis.org/A030557
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of 1's in the base-6
 *            concatenation A030548 (direct scan of 1,2,3,... written in base
 *            6)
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
    idx_t count = 0;
    idx_t cur = 0;
    for (idx_t k = 1;; ++k) {
        unsigned char dig[40];
        int len = 0;
        idx_t t = k;
        while (t > 0) {
            dig[len++] = (unsigned char)(t % 6);
            t /= 6;
        }
        for (int i = len - 1; i >= 0; --i) {
            if (dig[i] == 1) {
                ++cur;
            } else if (cur > 0) {
                ++count;
                if (count == n) return (seq_t)cur;
                cur = 0;
            }
        }
    }
}
