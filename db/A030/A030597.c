/*
 * A030597  Length of n-th run of digit 2 in A030588.
 * https://oeis.org/A030597
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 2 in the base-6
 *            odd-number concatenation A030588 (computed by scanning the digit
 *            stream)
 * Range:     u8 n <= 20000, u16 n <= 20000, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t cur = 0;
    idx_t m = 1;
    while (1) {
        idx_t odd = 2 * m - 1;
        int d[64];
        int len = 0;
        idx_t t = odd;
        do {
            d[len++] = (int)(t % 6);
            t /= 6;
        } while (t > 0);
        for (int i = len - 1; i >= 0; --i) {
            if (d[i] == 2) {
                ++cur;
            } else if (cur > 0) {
                ++count;
                if (count == n) return (seq_t)cur;
                cur = 0;
            }
        }
        ++m;
    }
}
