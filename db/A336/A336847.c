/*
 * A336847  a(n) = A003973(n) - A336846(n).
 * https://oeis.org/A336847
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A003973(n) - A336846(n), where A003973(n) =
 *            sigma(A003961(n)) and A336846(n) = gcd(sigma(A003961(n)),
 *            d(n)*A003961(n))
 * Range:     u8 n <= 11, u16 n <= 335, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   gcd, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/next_prime.h"
#include "../utils/gcd.h"

seq_t a(idx_t n) {
    seq_t shifted = 1;
    seq_t sig = 1;
    seq_t divs = 1;
    idx_t m = n;
    for (idx_t p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            seq_t q = (seq_t)next_prime((uint64_t)p);
            seq_t pw = 1, term = 1;
            unsigned e = 0;
            while (m % p == 0) {
                m /= p;
                e++;
                pw *= q;
                term += pw;
                shifted *= q;
            }
            sig *= term;
            divs *= (seq_t)(e + 1);
        }
    }
    if (m > 1) {
        seq_t q = (seq_t)next_prime((uint64_t)m);
        shifted *= q;
        sig *= (1 + q);
        divs *= 2;
    }
    return sig - gcd(sig, divs * shifted);
}
