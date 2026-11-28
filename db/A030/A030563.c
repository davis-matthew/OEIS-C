/*
 * A030563  a(n)=(# 1's)-(# 2's) in first n terms of A030548.
 * https://oeis.org/A030563
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (number of 1's) - (number of 2's) among the first n
 *            digits of A030548 (base-6 expansions of 1,2,3,... concatenated);
 *            computed by direct digit scan
 * Range:     u8 n <= 89, u16 n <= 89, u32 n <= 89, u64 n <= 89, u128 n <= 89,
 *            big any n
 * Validated: partial, pass, 89 terms through n = 89 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    long long diff = 0;
    idx_t remaining = n;
    uint64_t k = 1;
    while (remaining > 0) {
        unsigned char buf[40];
        int len = 0;
        uint64_t t = k;
        while (t > 0) {
            buf[len++] = (unsigned char)(t % 6);
            t /= 6;
        }
        for (int i = len - 1; i >= 0 && remaining > 0; --i) {
            if (buf[i] == 1) diff++;
            else if (buf[i] == 2) diff--;
            --remaining;
        }
        ++k;
    }
    return (seq_t)diff;
}
