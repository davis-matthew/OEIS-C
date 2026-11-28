/*
 * A099063  Binomial transform of A000960.
 * https://oeis.org/A099063
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} binomial(n,k)*A000960(k+1), where A000960(m)
 *            starts at m^2 and rounds down successively to (strictly lower)
 *            multiples of m-1, m-2, ..., 1
 * Range:     u8 n <= 4, u16 n <= 10, u32 n <= 24, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 29 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A000960_a(idx_t n) {
    seq_t result = (seq_t)n * (seq_t)n;
    for (seq_t divisor = (seq_t)n - 1; divisor > 0; divisor--) {
        seq_t quotient = result / divisor;
        if (result % divisor == 0) {
            quotient--;
        }
        result = quotient * divisor;
    }
    return result;
}

seq_t a(idx_t n) {
    seq_t total = 0;
    seq_t c = 1; /* C(n,k) */
    for (idx_t k = 0; k <= n; k++) {
        total += c * A000960_a(k + 1);
        if (k < n) {
            c = c * (seq_t)(n - k) / (seq_t)(k + 1);
        }
    }
    return total;
}
