/*
 * A100433  Bisection of A005349.
 * https://oeis.org/A100433
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, base
 * Formula:   a(n) = A005349(2*n); computed by a search counting Niven numbers
 *            (numbers divisible by their digit sum)
 * Range:     u8 n <= 38, u16 n <= 4273, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big n <= 6819
 * Validated: full, timeout, 6819 terms through n = 6819 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A100433_digit_sum(seq_t num) {
    seq_t sum = 0;
    while (num > 0) {
        sum += num % 10;
        num /= 10;
    }
    return sum;
}

static seq_t A100433_A005349_a(idx_t n) {
    seq_t count = 0;
    seq_t candidate = 0;

    while (count < (seq_t)n) {
        candidate++;
        seq_t dsum = A100433_digit_sum(candidate);
        if (candidate % dsum == 0) {
            count++;
        }
    }

    return candidate;
}

seq_t a(idx_t n) {
    return A100433_A005349_a(2 * n);
}
