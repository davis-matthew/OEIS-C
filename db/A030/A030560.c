/*
 * A030560  Length of n-th run of digit 4 in A030548.
 * https://oeis.org/A030560
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of consecutive 4's in the
 *            concatenation of base-6 representations of 1,2,3,... (A030548);
 *            computed by direct scan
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
    unsigned long long m;
    idx_t cnt = 0;
    unsigned long long run = 0;
    for (m = 1; ; ++m) {
        unsigned char d[40];
        int len = 0;
        unsigned long long t = m;
        while (t > 0) {
            d[len++] = (unsigned char)(t % 6);
            t /= 6;
        }
        for (int i = len - 1; i >= 0; --i) {
            if (d[i] == 4) {
                ++run;
            } else if (run > 0) {
                ++cnt;
                if (cnt == n) return (seq_t)run;
                run = 0;
            }
        }
    }
}
