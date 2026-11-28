/*
 * A031232  a(n)=(# 1's)-(# 2's) in first n terms of A031219.
 * https://oeis.org/A031232
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} ([d(k)=1] - [d(k)=2]), where d(k) is the
 *            k-th digit of A031219 (base-5 Champernowne)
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
    idx_t ones = 0, twos = 0;
    for (idx_t i = 1; i <= n; i++) {
        unsigned long long d = (unsigned long long)A031219_a(i);
        if (d == 1) ones++;
        else if (d == 2) twos++;
    }
    return (seq_t)(ones - twos);
}
