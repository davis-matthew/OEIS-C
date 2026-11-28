/*
 * A030360  Length of n-th run of digit 2 in A030353.
 * https://oeis.org/A030360
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 2 in A030353
 *            (base-3 digits of 1,3,5,7,... concatenated); computed by
 *            scanning the digit stream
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
    uint64_t m;
    idx_t count = 0;
    uint64_t run = 0;
    for (m = 1;; m += 2) {
        unsigned char buf[48];
        int len = 0, i;
        uint64_t t = m;
        while (t > 0) {
            buf[len++] = (unsigned char)(t % 3);
            t /= 3;
        }
        for (i = len - 1; i >= 0; --i) {
            if (buf[i] == 2) {
                run++;
            } else if (run > 0) {
                count++;
                if (count == n) return (seq_t)run;
                run = 0;
            }
        }
    }
}
