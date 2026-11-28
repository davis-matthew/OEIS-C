/*
 * A340148  a(n) = Product_{distinct primes p dividing n} gcd(q-1,
 *          A003961(n)-1), where q = A151800(p), the next prime larger than p.
 * https://oeis.org/A340148
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Product_{p | n, p prime} gcd(nextprime(p)-1,
 *            A003961(n)-1)
 * Range:     u8 n <= 55, u16 n <= 1791, u32 n <= 8191, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8191 terms through n = 8191 (2026-11-26)
 * Helpers:   is_prime_u64, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"
#include "../utils/next_prime.h"

seq_t a(idx_t n) {
    uint64_t N = (uint64_t)n;
    uint64_t ps[64];
    uint64_t qs[64];
    int cnt = 0;
    seq_t m = 1; /* A003961(n) */
    uint64_t t = N;
    for (uint64_t p = 2; p * p <= t; p++) {
        if (t % p == 0) {
            uint64_t q = next_prime(p);
            while (t % p == 0) {
                t /= p;
                m *= (seq_t)q;
            }
            ps[cnt] = p;
            qs[cnt] = q;
            cnt++;
        }
    }
    if (t > 1) {
        uint64_t q = next_prime(t);
        m *= (seq_t)q;
        ps[cnt] = t;
        qs[cnt] = q;
        cnt++;
    }
    seq_t res = 1;
    seq_t m1 = m - 1;
    for (int i = 0; i < cnt; i++) {
        uint64_t d = qs[i] - 1;
        uint64_t r = (uint64_t)(m1 % (seq_t)d);
        uint64_t x = d, y = r;
        while (y != 0) {
            uint64_t tmp = x % y;
            x = y;
            y = tmp;
        }
        res *= (seq_t)x;
    }
    return res;
}
