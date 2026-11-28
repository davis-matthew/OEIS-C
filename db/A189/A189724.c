/*
 * A189724  Positions of 0 in A189723; complement of A189725.
 * https://oeis.org/A189724
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 3*n - 2 + A189723(n), where A189723 is the fixed point of
 *            0->011, 1->101 (each 3-block holds exactly one 0)
 * Range:     u8 n <= 75, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A189723_bit(idx_t n) {
    if (n <= 1) return 0;
    switch (n % 3) {
        case 0: return 1;
        case 1: return A189723_bit((n + 2) / 3);
        default: return 1 - A189723_bit((n + 1) / 3);
    }
}

seq_t a(idx_t n) {
    return (seq_t)n * 3 - 2 + (seq_t)A189723_bit(n);
}
