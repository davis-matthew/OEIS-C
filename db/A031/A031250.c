/*
 * A031250  (# 3's)-(# 4's) in first n terms of A031235.
 * https://oeis.org/A031250
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (# of 3's) - (# of 4's) among the first n terms of
 *            A031235, where A031235 (as indexed here) concatenates the base-5
 *            digits of m = 1, 2, 3, ... with each number's digits reversed
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static long long A031250_count(idx_t n)
{
    long long diff = 0;
    idx_t rem = n;
    idx_t m = 1;
    while (rem > 0) {
        idx_t t = m;
        int len = 0;
        while (t > 0) { len++; t /= 5; }
        t = m;
        /* digits are emitted least significant first */
        int take = (rem < (idx_t)len) ? (int)rem : len;
        for (int i = 0; i < take; i++) {
            int d = (int)(t % 5);
            t /= 5;
            if (d == 3) diff++;
            else if (d == 4) diff--;
        }
        rem -= (idx_t)take;
        m++;
    }
    return diff;
}

seq_t a(idx_t n)
{
    long long d = A031250_count(n);
    return (seq_t)d;
}
