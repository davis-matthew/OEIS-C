/*
 * A189720  Positions of 1 in A189718; complement of A189719.
 * https://oeis.org/A189720
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k+1 where k is the n-th integer >= 0 with an odd number
 *            of nonzero ternary digits (A189718(k)=1); computed by a linear
 *            scan
 * Range:     u8 n <= 79, u16 n <= 79, u32 n <= 79, u64 n <= 79, u128 n <= 79,
 *            big any n
 * Validated: partial, pass, 79 terms through n = 79 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned A189720_par(idx_t k) {
    unsigned r = 0;
    while (k > 0) {
        if (k % 3) r ^= 1;
        k /= 3;
    }
    return r;
}

seq_t a(idx_t n) {
    idx_t k = 0, cnt = 0;
    while (cnt < n) {
        k++;
        if (A189720_par(k)) cnt++;
    }
    return (seq_t)k + 1;
}
