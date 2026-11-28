/*
 * A319687  a(n) = A318509(n) - A002487(n).
 * https://oeis.org/A319687
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, look
 * Formula:   a(n) = A318509(n) - A002487(n), where A002487 is Stern's
 *            diatomic series and A318509 is completely multiplicative with
 *            A318509(p) = A002487(p)
 * Range:     i8 n <= 2034, i16 n <= 65537, i32 n <= 65537, i64 n <= 65537,
 *            i128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A002487_stern(uint64_t n) {
    seq_t x = 1, y = 0;
    while (n > 0) {
        if (n & 1) y += x;
        else x += y;
        n >>= 1;
    }
    return y;
}

static seq_t A318509_a(uint64_t n) {
    seq_t result = 1;
    uint64_t m = n;
    while (m > 0 && (m & 1) == 0) {
        result *= A002487_stern(2);
        m >>= 1;
    }
    for (uint64_t p = 3; p <= m / p; p += 2) {
        if (m % p == 0) {
            seq_t s = A002487_stern(p);
            while (m % p == 0) {
                result *= s;
                m /= p;
            }
        }
    }
    if (m > 1) result *= A002487_stern(m);
    return result;
}

seq_t a(idx_t n) {
    return A318509_a((uint64_t)n) - A002487_stern((uint64_t)n);
}
