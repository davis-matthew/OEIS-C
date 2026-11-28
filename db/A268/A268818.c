/*
 * A268818  Permutation of nonnegative integers: a(n) = A268718(A268718(n)).
 * https://oeis.org/A268818
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A268718(A268718(n)), with A268718(0)=0 and A268718(n) = 1
 *            + A003188(A006068(n)-1) for n >= 1
 * Range:     u8 n <= 253, u16 n <= 8191, u32 n <= 8191, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8192 terms through n = 8191 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A268818_binary_to_gray(seq_t b) {
    return b ^ (b >> 1);
}

static seq_t A268818_gray_to_binary(seq_t g) {
    seq_t b = g;
    for (seq_t shift = g >> 1; shift; shift >>= 1) {
        b ^= shift;
    }
    return b;
}

static seq_t A268818_f(seq_t n) {
    if (n == 0) return 0;
    seq_t bin_index = A268818_gray_to_binary(n);
    return A268818_binary_to_gray(bin_index - 1) + 1;
}

seq_t a(idx_t n) {
    seq_t x = (seq_t)n;
    return A268818_f(A268818_f(x));
}
