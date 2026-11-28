/*
 * A388978  a(n) = A326128(n) * A389077(n).
 * https://oeis.org/A388978
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (n - A007913(n)) * (A000203(A003961(n)) -
 *            A007913(A003961(n)) - A003961(n))
 * Range:     u8 n <= 15, u16 n <= 95, u32 n <= 6143, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/next_prime.h"

seq_t a(idx_t n) {
    seq_t sigma_m = 1;   /* sigma(A003961(n)) */
    seq_t sq_shift = 1;  /* squarefree part of A003961(n) */
    seq_t m_val = 1;     /* A003961(n) */
    seq_t sq_orig = 1;   /* squarefree part of n */
    uint64_t m = (uint64_t)n;

    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p != 0) continue;
        uint64_t q = next_prime(p);
        int e = 0;
        while (m % p == 0) {
            m /= p;
            e++;
        }
        seq_t term = 1, pw = 1;
        for (int i = 0; i < e; i++) {
            pw *= (seq_t)q;
            term += pw;
        }
        sigma_m *= term;
        m_val *= pw;
        if (e & 1) {
            sq_shift *= (seq_t)q;
            sq_orig *= (seq_t)p;
        }
    }
    if (m > 1) {
        uint64_t q = next_prime(m);
        sigma_m *= ((seq_t)1 + (seq_t)q);
        m_val *= (seq_t)q;
        sq_shift *= (seq_t)q;
        sq_orig *= (seq_t)m;
    }
    seq_t left = (seq_t)n - sq_orig;
    if (left == 0) return 0;
    return left * (sigma_m - sq_shift - m_val);
}
