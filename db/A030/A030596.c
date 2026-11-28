/*
 * A030596  Length of n-th run of digit 1 in A030588.
 * https://oeis.org/A030596
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 1 in the string
 *            of base-6 odd numbers (A030588), found by scanning that string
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
    idx_t found = 0;
    idx_t run = 0;
    uint64_t odd = 1;
    for (;;) {
        unsigned char d[64];
        int len = 0;
        uint64_t t = odd;
        do {
            d[len++] = (unsigned char)(t % 6);
            t /= 6;
        } while (t > 0);
        for (int i = len - 1; i >= 0; --i) {
            if (d[i] == 1) {
                ++run;
            } else if (run > 0) {
                ++found;
                if (found == n) return (seq_t)run;
                run = 0;
            }
        }
        odd += 2;
    }
}
