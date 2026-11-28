/*
 * A030561  Length of n-th run of digit 5 in A030548.
 * https://oeis.org/A030561
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 5 in the
 *            concatenated base-6 expansions of 1,2,3,... (A030548); computed
 *            by scanning the digit stream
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
    uint64_t k = 1;
    uint64_t run = 0;
    idx_t count = 0;
    for (;;) {
        unsigned char buf[64];
        int len = 0;
        uint64_t t = k;
        while (t > 0) {
            buf[len++] = (unsigned char)(t % 6);
            t /= 6;
        }
        for (int i = len - 1; i >= 0; --i) {
            if (buf[i] == 5) {
                ++run;
            } else if (run > 0) {
                ++count;
                if (count == n) return (seq_t)run;
                run = 0;
            }
        }
        ++k;
    }
}
