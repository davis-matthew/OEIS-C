/*
 * A030558  Length of n-th run of digit 2 in A030548.
 * https://oeis.org/A030558
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 2 in A030548
 *            (base-6 digits of 1,2,3,... concatenated); computed by scanning
 *            the digits
 * Range:     u8 n <= 88, u16 n <= 88, u32 n <= 88, u64 n <= 88, u128 n <= 88,
 *            big any n
 * Validated: partial, pass, 88 terms through n = 88 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    idx_t count = 0;
    uint64_t run = 0;
    for (uint64_t k = 1;; ++k) {
        int d[40];
        int len = 0;
        uint64_t t = k;
        while (t > 0) {
            d[len++] = (int)(t % 6);
            t /= 6;
        }
        for (int i = len - 1; i >= 0; --i) {
            if (d[i] == 2) {
                ++run;
            } else if (run > 0) {
                ++count;
                if (count == n) return (seq_t)run;
                run = 0;
            }
        }
    }
}
