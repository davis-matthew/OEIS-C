/*
 * A100432  Bisection of A005349.
 * https://oeis.org/A100432
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, base
 * Formula:   a(n) = A005349(2*n-1), where A005349 = Niven numbers (divisible
 *            by their digit sum); computed by direct search
 * Range:     u8 n <= 38, u16 n <= 4274, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big n <= 6848
 * Validated: full, timeout, 6848 terms through n = 6848 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A005349_digit_sum(seq_t num) {
    seq_t sum = 0;
    while (num > 0) {
        sum += num % 10;
        num /= 10;
    }
    return sum;
}

static seq_t A005349_a(idx_t n) {
    seq_t count = 0;
    seq_t candidate = 0;
    while (count < (seq_t)n) {
        candidate++;
        seq_t dsum = A005349_digit_sum(candidate);
        if (candidate % dsum == 0) {
            count++;
        }
    }
    return candidate;
}

seq_t a(idx_t n) {
    return A005349_a(2 * n - 1);
}
