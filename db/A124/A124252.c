/*
 * A124252  10 times A007623.
 * https://oeis.org/A124252
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 10*A007623(n), where A007623(n) writes n in factorial
 *            base (n = Sum_{i>=1} d_i*i!, 0 <= d_i <= i) and reads the digits
 *            d_k...d_1 as a decimal number
 * Range:     u8 n <= 5, u16 n <= 40, u32 n <= 40, u64 n <= 40, u128 n <= 40,
 *            big any n
 * Validated: partial, pass, 41 terms through n = 40 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A007623_a(idx_t n) {
    if (n == 0) return 0;

    seq_t result = 0;
    idx_t quotient = n;
    idx_t i = 2;

    idx_t digits[64];
    idx_t num_digits = 0;

    while (quotient > 0) {
        digits[num_digits] = quotient % i;
        quotient = quotient / i;
        num_digits++;
        i++;
    }

    for (idx_t j = num_digits; j > 0; j--) {
        result = result * 10 + (seq_t)digits[j - 1];
    }

    return result;
}

seq_t a(idx_t n) {
    return A007623_a(n) * 10;
}
