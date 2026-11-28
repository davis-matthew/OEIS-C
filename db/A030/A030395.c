/*
 * A030395  Length of n-th run of digit 3 in A030386.
 * https://oeis.org/A030395
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 3 in A030386
 *            (concatenated base-4 digit-reversed integers 0,1,2,...);
 *            computed by scanning the digit stream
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
    idx_t num = 0;
    while (1) {
        idx_t t = num;
        /* emit digits least-significant first (reversed base-4); 0 emits a single 0 */
        do {
            unsigned d = (unsigned)(t & 3);
            t >>= 2;
            if (d == 3) {
                cur++;
            } else if (cur > 0) {
                count++;
                if (count == n) return (seq_t)cur;
                cur = 0;
            }
        } while (t > 0);
        num++;
    }
}
