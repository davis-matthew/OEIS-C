/*
 * A081400  a(n) = d(n) - bigomega(n) - A005361(n).
 * https://oeis.org/A081400
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A000005(n) - A001222(n) - A005361(n), i.e. d(n) -
 *            bigomega(n) - (product of exponents in prime factorization of n)
 * Range:     i8 n <= 10000, i16 n <= 10000, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A081400_a(idx_t n) {
    seq_t d = 1;
    seq_t omega = 0;
    seq_t prod = 1;
    idx_t m = n;
    idx_t p;

    for (p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            unsigned e = 0;
            while (m % p == 0) {
                m /= p;
                e++;
            }
            d *= (seq_t)(e + 1);
            omega += (seq_t)e;
            prod *= (seq_t)e;
        }
    }
    if (m > 1) {
        d *= 2;
        omega += 1;
    }
    return d - omega - prod;
}

seq_t a(idx_t n) {
    return A081400_a(n);
}
