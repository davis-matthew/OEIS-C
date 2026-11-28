/*
 * A322320  a(n) = gcd(A003557(n), A173557(n)).
 * https://oeis.org/A322320
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd(A003557(n), A173557(n)), A003557(n) = n/rad(n),
 *            A173557(n) = Product_{p|n} (p-1)
 * Range:     u8 n <= 1250, u16 n <= 20000, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A322320_gcd(seq_t x, seq_t y) {
    while (y != 0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n) {
    seq_t x = 1; /* n / rad(n) */
    seq_t y = 1; /* product of (p-1) over distinct primes p | n */
    uint64_t m = (uint64_t)n;

    for (uint64_t p = 2; p <= m / p; ++p) {
        if (m % p == 0) {
            y *= (seq_t)(p - 1);
            m /= p;
            while (m % p == 0) {
                m /= p;
                x *= (seq_t)p;
            }
        }
    }
    if (m > 1) {
        y *= (seq_t)(m - 1);
    }
    return A322320_gcd(x, y);
}
