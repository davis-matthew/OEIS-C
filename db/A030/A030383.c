/*
 * A030383  (# 1's)-(# 0's) in first n terms of A030373.
 * https://oeis.org/A030383
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (number of 1's) - (number of 0's) among the first n
 *            digits of A030373 (base-4 Champernowne digits); computed by
 *            direct scan
 * Range:     u8 n <= 75, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A030383_digit(idx_t n) {
    idx_t remaining = n;
    idx_t pow4 = 1;
    int d = 1;
    while (1) {
        idx_t count_numbers = 3 * pow4;
        idx_t digits_block = count_numbers * (idx_t)d;
        if (remaining <= digits_block) {
            idx_t number_index = (remaining - 1) / (idx_t)d;
            idx_t digit_index = (remaining - 1) % (idx_t)d;
            idx_t number = pow4 + number_index;
            idx_t pw = 1;
            int e = d - 1 - (int)digit_index;
            for (int i = 0; i < e; ++i) pw *= 4;
            idx_t digit = (number / pw) % 4;
            return (seq_t)digit;
        }
        remaining -= digits_block;
        ++d;
        pow4 *= 4;
    }
}

seq_t a(idx_t n) {
    idx_t ones = 0, zeros = 0;
    for (idx_t i = 1; i <= n; ++i) {
        idx_t dg = (idx_t)A030383_digit(i);
        if (dg == 1) ones++;
        else if (dg == 0) zeros++;
    }
    return (seq_t)(ones - zeros);
}
