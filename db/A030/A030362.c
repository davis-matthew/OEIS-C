/*
 * A030362  a(n) = (# 1's) - (# 2's) in first n terms of A030353.
 * https://oeis.org/A030362
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (# of 1's) - (# of 2's) among the first n digits of
 *            A030353 (base-3 expansions of 1,3,5,7,... concatenated);
 *            computed by direct digit scan
 * Range:     u8 n <= 80, u16 n <= 80, u32 n <= 80, u64 n <= 80, u128 n <= 80,
 *            big any n
 * Validated: partial, pass, 80 terms through n = 80 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t rem = n;
    uint64_t val = 1;
    long long diff = 0;
    while (rem > 0) {
        int buf[64];
        int len = 0;
        uint64_t v = val;
        while (v > 0) {
            buf[len++] = (int)(v % 3);
            v /= 3;
        }
        for (int i = len - 1; i >= 0 && rem > 0; --i, --rem) {
            if (buf[i] == 1) diff++;
            else if (buf[i] == 2) diff--;
        }
        val += 2;
    }
    return (seq_t)diff;
}
