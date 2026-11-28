/*
 * A189725  Positions of 1 in A189723; complement of A189724.
 * https://oeis.org/A189725
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   with k = floor((n-1)/2), a(n) = 3*k+3 if n is even; if n is odd,
 *            a(n) = 3*k+1 when A189723(k+1) = 1 and 3*k+2 otherwise. Each
 *            block of 3 terms of A189723 holds exactly two 1's
 * Range:     u8 n <= 84, u16 n <= 84, u32 n <= 84, u64 n <= 84, u128 n <= 84,
 *            big any n
 * Validated: partial, pass, 84 terms through n = 84 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A189723_a(idx_t n) {
    if (n <= 1) return 0;
    switch (n % 3) {
        case 0: return 1;
        case 1: return A189723_a((n + 2) / 3);
        default: return 1 - A189723_a((n + 1) / 3);
    }
}

seq_t a(idx_t n) {
    idx_t k = (n - 1) / 2;
    idx_t r = n - 2 * k;
    if (r == 2) return (seq_t)(3 * k + 3);
    if (A189723_a(k + 1) == 1) return (seq_t)(3 * k + 1);
    return (seq_t)(3 * k + 2);
}
