/*
 * A341519  Number of prime factors (with multiplicity) shared by A003961(n)
 *          and A003973(n): a(n) = bigomega(gcd(A003961(n),
 *          sigma(A003961(n)))).
 * https://oeis.org/A341519
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = bigomega(gcd(A003961(n), sigma(A003961(n))))
 * Range:     u8 n <= 31, u16 n <= 1023, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   gcd, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/next_prime.h"
#include "../utils/gcd.h"

seq_t a(idx_t n) {
    seq_t m = 1;   /* A003961(n) */
    seq_t s = 1;   /* sigma(A003961(n)) */
    uint64_t t = (uint64_t)n;
    for (uint64_t p = 2; p * p <= t; p++) {
        if (t % p == 0) {
            seq_t q = (seq_t)next_prime(p);
            seq_t power = 1, sum = 1;
            while (t % p == 0) {
                t /= p;
                power = power * q;
                sum = sum + power;
            }
            m = m * power;
            s = s * sum;
        }
    }
    if (t > 1) {
        seq_t q = (seq_t)next_prime(t);
        m = m * q;
        s = s * (q + 1);
    }
    seq_t g = gcd(m, s);
    seq_t count = 0;
    for (seq_t p = 2; p <= g / p; p++) {
        while (g % p == 0) {
            g /= p;
            count++;
        }
    }
    if (g > 1) count++;
    return count;
}
