/*
 * A120444  First differences of A004125.
 * https://oeis.org/A120444
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, easy, changed
 * Formula:   a(n) = A005408(n) - A000203(n+1) = 2*n + 1 - sigma(n+1)
 * Range:     i8 n <= 129, i16 n <= 10000, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A000203_sigma(uint64_t m)
{
    seq_t result = 1;
    uint64_t p;

    for (p = 2; p * p <= m; p += (p == 2 ? 1 : 2)) {
        if (m % p == 0) {
            seq_t term = 1;
            seq_t pw = 1;
            while (m % p == 0) {
                m /= p;
                pw *= (seq_t)p;
                term += pw;
            }
            result *= term;
        }
    }
    if (m > 1) {
        result *= ((seq_t)m + 1);
    }
    return result;
}

seq_t a(idx_t n) {
    return (seq_t)n * 2 + 1 - A000203_sigma((uint64_t)n + 1);
}
