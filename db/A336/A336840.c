/*
 * A336840  Inverse Möbius transform of A048673.
 * https://oeis.org/A336840
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A000005(n) + A003973(n))/2, where A003973 is
 *            multiplicative with a(p^e) = (q^(e+1)-1)/(q-1), q = nextPrime(p)
 * Range:     u8 n <= 31, u16 n <= 1023, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/next_prime.h"

seq_t a(idx_t n)
{
    seq_t d = 1;
    seq_t s = 1;
    idx_t m = n;
    idx_t p;

    for (p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            idx_t e = 0;
            while (m % p == 0) {
                m /= p;
                e++;
            }
            seq_t q = (seq_t)next_prime((uint64_t)p);
            seq_t g = 1, pw = 1;
            for (idx_t i = 0; i < e; i++) {
                pw = pw * q;
                g = g + pw;
            }
            d = d * (seq_t)(e + 1);
            s = s * g;
        }
    }
    if (m > 1) {
        seq_t q = (seq_t)next_prime((uint64_t)m);
        d = d * 2;
        s = s * (1 + q);
    }
    return (d + s) / 2;
}
