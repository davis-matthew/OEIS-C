/*
 * A361468  a(n) = A249670(A003961(n)).
 * https://oeis.org/A361468
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A249670(A003961(n)); with m = A003961(n), a(n) =
 *            (sigma(m)/g)*(m/g), g = gcd(m, sigma(m)); m and sigma(m) built
 *            multiplicatively from the factorization of n
 * Range:     u8 n <= 7, u16 n <= 31, u32 n <= 1023, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   gcd, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/gcd.h"
#include "../utils/next_prime.h"

seq_t a(idx_t n)
{
    seq_t m = (seq_t)1;
    seq_t s = (seq_t)1;
    uint64_t r = (uint64_t)n;

    for (uint64_t p = 2; p * p <= r; p++) {
        if (r % p == 0) {
            uint64_t q = next_prime(p);
            seq_t qp = (seq_t)1;
            seq_t sg = (seq_t)1;
            while (r % p == 0) {
                r /= p;
                qp *= (seq_t)q;
                sg += qp;
            }
            m *= qp;
            s *= sg;
        }
    }
    if (r > 1) {
        uint64_t q = next_prime(r);
        m *= (seq_t)q;
        s *= (seq_t)q + (seq_t)1;
    }

    seq_t g = gcd(m, s);
    return (s / g) * (m / g);
}
