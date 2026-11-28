/*
 * A140554  First differences of A066841.
 * https://oeis.org/A140554
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A066841(n+1) - A066841(n), where A066841(n) =
 *            Product_{d|n} d^(n/d)
 * Range:     i8 n <= 4, i16 n <= 10, i32 n <= 16, i64 n <= 22, i128 n <= 25,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 25 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static inline seq_t A066841_pow(seq_t base, idx_t exp) {
    seq_t result = (seq_t)1;
    while (exp) {
        if (exp & 1) result = result * base;
        base = base * base;
        exp >>= 1;
    }
    return result;
}

static seq_t A066841_a(idx_t n) {
    uint64_t N = (uint64_t)n;
    seq_t result = (seq_t)1;

    for (uint64_t d = 1; d * d <= N; ++d) {
        if (N % d == 0) {
            uint64_t e = N / d;
            seq_t t1 = A066841_pow((seq_t)d, e);
            result = result * t1;
            if (d != e) {
                seq_t t2 = A066841_pow((seq_t)e, d);
                result = result * t2;
            }
        }
    }
    return result;
}

seq_t a(idx_t n) {
    return A066841_a(n + 1) - A066841_a(n);
}
