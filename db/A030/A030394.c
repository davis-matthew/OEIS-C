/*
 * A030394  Length of n-th run of digit 2 in A030386.
 * https://oeis.org/A030394
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 2 in A030386
 *            (base-4 digits of 0,1,2,... each written least-significant
 *            first, concatenated); found by scanning the digit stream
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
    idx_t count = 0;
    idx_t run = 0;
    idx_t num = 0;
    while (1) {
        idx_t t = num;
        do {
            unsigned d = (unsigned)(t % 4);
            t /= 4;
            if (d == 2) {
                run++;
            } else if (run > 0) {
                count++;
                if (count == n) return (seq_t)run;
                run = 0;
            }
        } while (t > 0);
        num++;
    }
}
