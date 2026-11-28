/*
 * A031231  (# 1's)-(# 0's) in first n terms of A031219.
 * https://oeis.org/A031231
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = #{k<=n : A031219(k)=1} - #{k<=n : A031219(k)=0}, where
 *            A031219 is the base-5 Champernowne digit sequence
 * Range:     u8 n <= 82, u16 n <= 82, u32 n <= 82, u64 n <= 82, u128 n <= 82,
 *            big any n
 * Validated: partial, pass, 82 terms through n = 82 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A031219_a(idx_t n) {
    unsigned long long k = 1;
    unsigned long long cumulative = 0;
    unsigned long long pow5k_minus1 = 1;

    while (1) {
        unsigned long long num_count = 4ULL * pow5k_minus1;
        unsigned long long digits_in_block = k * num_count;
        if (cumulative + digits_in_block >= n) break;
        cumulative += digits_in_block;
        k++;
        pow5k_minus1 *= 5ULL;
    }

    unsigned long long offset = n - cumulative - 1;
    unsigned long long num_index = offset / k;
    unsigned long long digit_index = offset % k;
    unsigned long long value = pow5k_minus1 + num_index;

    unsigned long long pow_needed = pow5k_minus1;
    for (unsigned long long i = 0; i < digit_index; ++i) {
        pow_needed /= 5ULL;
    }

    unsigned long long digit = (value / pow_needed) % 5ULL;
    return (seq_t)digit;
}

seq_t a(idx_t n) {
    long long bal = 0;
    for (idx_t i = 1; i <= n; ++i) {
        int d = (int)(long long)A031219_a(i);
        if (d == 1) bal++;
        else if (d == 0) bal--;
    }
    return (seq_t)bal;
}
