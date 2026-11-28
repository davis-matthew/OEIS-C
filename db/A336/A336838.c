/*
 * A336838  Numerator of the arithmetic mean of the divisors of A003961(n).
 * https://oeis.org/A336838
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = numerator(sigma(A003961(n)) / d(n)) = A003973(n) /
 *            gcd(A003973(n), A000005(n))
 * Range:     u8 n <= 31, u16 n <= 1023, u32 n <= 16383, u64 n <= 16383,
 *            u128 n <= 16383, big any n
 * Validated: full, pass, 16383 terms through n = 16383 (2026-11-26)
 * Helpers:   gcd, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/next_prime.h"
#include "../utils/gcd.h"

seq_t a(idx_t n) {
    seq_t sigma = 1;
    seq_t tau = 1;
    uint64_t m = (uint64_t)n;
    uint64_t p;
    if (m == 0) return 0;
    for (p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            unsigned e = 0;
            seq_t q, power, sum;
            unsigned i;
            while (m % p == 0) {
                m /= p;
                e++;
            }
            q = (seq_t)next_prime(p);
            power = 1;
            sum = 1;
            for (i = 0; i < e; i++) {
                power = power * q;
                sum = sum + power;
            }
            sigma = sigma * sum;
            tau = tau * (seq_t)(e + 1);
        }
    }
    if (m > 1) {
        sigma = sigma * (1 + (seq_t)next_prime(m));
        tau = tau * 2;
    }
    seq_t g = gcd(sigma, tau);
    return sigma / g;
}
