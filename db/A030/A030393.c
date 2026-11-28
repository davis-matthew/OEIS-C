/*
 * A030393  Length of n-th run of digit 1 in A030386.
 * https://oeis.org/A030393
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of 1's in A030386
 *            (concatenated base-4 digit-reversals of 0,1,2,...); computed by
 *            streaming the digits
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
    uint64_t num = 0;
    idx_t count = 0;
    uint64_t run = 0;
    for (;;) {
        uint64_t t = num;
        int first = 1;
        while (t > 0 || first) {
            unsigned d = (unsigned)(t % 4);
            t /= 4;
            first = 0;
            if (d == 1) {
                run++;
            } else if (run > 0) {
                count++;
                if (count == n) return (seq_t)run;
                run = 0;
            }
        }
        num++;
    }
}
