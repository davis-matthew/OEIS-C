/*
 * A361469  a(n) = bigomega(A249670(A003961(n))).
 * https://oeis.org/A361469
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = bigomega(A249670(A003961(n))); with m = A003961(n), s =
 *            sigma(m), g = gcd(m,s): a(n) = Omega(s/g) + Omega(m/g)
 * Range:     u8 n <= 16384, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/next_prime.h"

static uint64_t A361469_gcd(uint64_t x, uint64_t y)
{
    while (y) {
        uint64_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

static uint64_t A361469_omega(uint64_t x)
{
    uint64_t c = 0;
    while (x % 2 == 0) {
        c++;
        x /= 2;
    }
    for (uint64_t p = 3; p <= x / p; p += 2) {
        while (x % p == 0) {
            c++;
            x /= p;
        }
    }
    if (x > 1) c++;
    return c;
}

seq_t a(idx_t n)
{
    uint64_t r = (uint64_t)n;
    uint64_t m = 1, s = 1;
    uint64_t p = 2;
    while (p <= r / p) {
        if (r % p == 0) {
            uint64_t q = next_prime(p);
            uint64_t pw = 1, sum = 1;
            while (r % p == 0) {
                r /= p;
                pw *= q;
                sum += pw;
            }
            m *= pw;
            s *= sum;
        }
        p += (p == 2) ? 1 : 2;
    }
    if (r > 1) {
        uint64_t q = next_prime(r);
        m *= q;
        s *= (q + 1);
    }
    uint64_t g = A361469_gcd(m, s);
    return (seq_t)(A361469_omega(s / g) + A361469_omega(m / g));
}
