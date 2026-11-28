/*
 * A336551  a(n) = A003557(n) - 1.
 * https://oeis.org/A336551
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A003557(n) - 1, where A003557(n) = n / rad(n) = Product
 *            p^(e-1) for n = Product p^e
 * Range:     u8 n <= 255, u16 n <= 65535, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A003557_a(idx_t n) {
    seq_t result = 1;
    seq_t temp = (seq_t)n;

    for (seq_t p = 2; p * p <= temp; p++) {
        seq_t exp = 0;
        while (temp % p == 0) {
            temp /= p;
            exp++;
        }
        for (seq_t i = 1; i < exp; i++) {
            result *= p;
        }
    }

    return result;
}

seq_t a(idx_t n) {
    return A003557_a(n) - 1;
}
