/*
 * A030340  a(n)=(# 1's)-(# 2's) in first n terms of A003137.
 * https://oeis.org/A030340
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = (# of 1's) - (# of 2's) among the first n digits of
 *            A003137 (base-3 Champernowne digits of 1,2,3,...); computed by
 *            direct digit scan
 * Range:     u8 n <= 2291, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    long long diff = 0;
    idx_t remaining = n;
    uint64_t num = 1;
    while (remaining > 0) {
        int buf[64];
        int len = 0;
        uint64_t t = num;
        while (t > 0) {
            buf[len++] = (int)(t % 3);
            t /= 3;
        }
        for (int i = len - 1; i >= 0 && remaining > 0; i--, remaining--) {
            if (buf[i] == 1) diff++;
            else if (buf[i] == 2) diff--;
        }
        num++;
    }
    return (seq_t)diff;
}
