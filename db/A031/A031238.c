/*
 * A031238  Position of n-th 2 in A031235.
 * https://oeis.org/A031238
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 0-based position of the n-th 2 in A031235 (base-5 digits
 *            of 0,1,2,... each written in reverse order and concatenated);
 *            computed by skipping whole digit-length blocks, then scanning
 * Range:     u8 n <= 51, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static idx_t A031238_p5(int e)
{
    idx_t r = 1;
    for (int i = 0; i < e; i++) r *= 5;
    return r;
}

seq_t a(idx_t n)
{
    if (n == 1) return (seq_t)2;
    n -= 1;
    idx_t pos = 5; /* digits 0..4 occupy positions 0..4 */
    for (int d = 2;; d++) {
        idx_t start = A031238_p5(d - 1);
        idx_t count = 4 * start;
        idx_t twos = start + (idx_t)(d - 1) * 4 * A031238_p5(d - 2);
        if (n > twos) {
            n -= twos;
            pos += count * (idx_t)d;
            continue;
        }
        for (idx_t m = start;; m++) {
            idx_t t = m;
            int c = 0;
            for (int p = 0; p < d; p++) {
                if (t % 5 == 2) c++;
                t /= 5;
            }
            if (n > (idx_t)c) {
                n -= c;
                pos += d;
                continue;
            }
            t = m;
            for (int p = 0; p < d; p++) {
                if (t % 5 == 2) {
                    n--;
                    if (n == 0) return (seq_t)(pos + (idx_t)p);
                }
                t /= 5;
            }
        }
    }
}
