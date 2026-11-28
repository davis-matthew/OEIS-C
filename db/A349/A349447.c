/*
 * A349447  Dirichlet convolution of A003602 (a Kimberling paraphrase) with
 *          A326937 (Dirichlet inverse of A000265).
 * https://oeis.org/A349447
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{d|n} A003602(d) * A326937(n/d), where A003602(d) =
 *            (oddpart(d)+1)/2 and A326937(m) = 0 if m not squarefree, else
 *            (-1)^omega(m) * m / 2^[2|m]
 * Range:     i8 n <= 262, i16 n <= 20000, i32 n <= 20000, i64 n <= 20000,
 *            i128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A003602_a(idx_t n) {
    while ((n & 1) == 0) {
        n >>= 1;
    }
    return (seq_t)((n + 1) >> 1);
}

static seq_t A326937_a(idx_t m) {
    if (m == 1) return (seq_t)1;
    idx_t r = m;
    int w = 0;
    for (idx_t p = 2; p <= r / p; ++p) {
        if (r % p == 0) {
            r /= p;
            if (r % p == 0) return (seq_t)0;
            ++w;
        }
    }
    if (r > 1) ++w;
    idx_t mag = (m % 2 == 0) ? m / 2 : m;
    seq_t v = (seq_t)mag;
    return (w % 2 == 0) ? v : -v;
}

seq_t a(idx_t n) {
    seq_t sum = 0;
    for (idx_t d = 1; d <= n / d; ++d) {
        if (n % d == 0) {
            idx_t e = n / d;
            sum += A003602_a(d) * A326937_a(e);
            if (e != d) {
                sum += A003602_a(e) * A326937_a(d);
            }
        }
    }
    return sum;
}
