/*
 * A081469  a(n) = A081468(n)/n.
 * https://oeis.org/A081469
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k + k*(k+1)/(2*n), where k is the least k>=1 with n |
 *            k*(k+1)/2 (found by search); equals A081468(n)/n
 * Range:     u8 n <= 15, u16 n <= 62, u32 n <= 62, u64 n <= 62, u128 n <= 62,
 *            big any n
 * Validated: partial, pass, 62 terms through n = 62 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    seq_t nn = (seq_t)n;
    seq_t mod = 0;
    seq_t k = 0;
    for (;;) {
        ++k;
        mod = (mod + k) % nn;
        if (mod == 0) break;
    }
    seq_t t = k * (k + 1) / 2;
    return k + t / nn;
}
