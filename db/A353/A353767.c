/*
 * A353767  a(n) = phi(sigma(A003961(n))), where A003961 is fully
 *          multiplicative with a(p) = nextprime(p).
 * https://oeis.org/A353767
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = phi(sigma(A003961(n))); sigma(A003961(n)) = Product_{p^e
 *            || n} (q^(e+1)-1)/(q-1), q = nextprime(p)
 * Range:     u8 n <= 31, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   next_prime, totient_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/next_prime.h"
#include "../utils/totient_seq.h"

static seq_t A353767_sigma_shifted(idx_t n) {
    seq_t result = 1;
    idx_t m = n;
    for (idx_t p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            idx_t e = 0;
            while (m % p == 0) {
                m /= p;
                e++;
            }
            seq_t q = (seq_t)next_prime((uint64_t)p);
            seq_t sum = 1, pw = 1;
            for (idx_t i = 0; i < e; i++) {
                pw = pw * q;
                sum = sum + pw;
            }
            result = result * sum;
        }
    }
    if (m > 1) {
        seq_t q = (seq_t)next_prime((uint64_t)m);
        result = result * (1 + q);
    }
    return result;
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    seq_t s = A353767_sigma_shifted(n);
    return totient_seq(s);
}
