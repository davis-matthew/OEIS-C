/*
 * A336852  a(n) = sigma(A003961(n)) - sigma(n).
 * https://oeis.org/A336852
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = sigma(A003961(n)) - sigma(n), computed multiplicatively:
 *            sigma(A003961(n)) = Prod (1+q+...+q^e), q = nextprime(p);
 *            sigma(n) = Prod (1+p+...+p^e)
 * Range:     u8 n <= 31, u16 n <= 1023, u32 n <= 16383, u64 n <= 16383,
 *            u128 n <= 16383, big any n
 * Validated: full, pass, 16383 terms through n = 16383 (2026-11-26)
 * Helpers:   next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/next_prime.h"

seq_t a(idx_t n) {
    seq_t sig_shift = 1;
    seq_t sig = 1;
    uint64_t m = (uint64_t)n;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            uint64_t q = next_prime(p);
            seq_t t1 = 1, pw1 = 1;
            seq_t t2 = 1, pw2 = 1;
            while (m % p == 0) {
                m /= p;
                pw1 *= (seq_t)q;
                t1 += pw1;
                pw2 *= (seq_t)p;
                t2 += pw2;
            }
            sig_shift *= t1;
            sig *= t2;
        }
    }
    if (m > 1) {
        uint64_t q = next_prime(m);
        sig_shift *= ((seq_t)q + 1);
        sig *= ((seq_t)m + 1);
    }
    return sig_shift - sig;
}
