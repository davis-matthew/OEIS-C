/*
 * A139478  a(n) = A001109(n) in binary.
 * https://oeis.org/A139478
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = A001109(n) written in binary, read as a decimal number;
 *            A001109(n) = 6*A001109(n-1) - A001109(n-2), A001109(0) = 0,
 *            A001109(1) = 1
 * Range:     u8 n <= 2, u16 n <= 2, u32 n <= 4, u64 n <= 8, u128 n <= 12,
 *            big any n
 * Validated: partial, pass, 12 terms through n = 12 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static seq_t A001109_a(idx_t n) {
    if (n == 0) return 0;
    if (n == 1) return 1;
    seq_t prev2 = 0;
    seq_t prev1 = 1;
    seq_t curr = 1;
    for (idx_t i = 2; i <= n; i++) {
        curr = (seq_t)6 * prev1 - prev2;
        prev2 = prev1;
        prev1 = curr;
    }
    return curr;
}

seq_t a(idx_t n) {
    seq_t x = A001109_a(n);
    seq_t result = 0;
    seq_t p = 1;
    while (x > 0) {
        if ((x & 1) != 0) result += p;
        p *= 10;
        x >>= 1;
    }
    return result;
}
