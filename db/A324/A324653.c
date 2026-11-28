/*
 * A324653  a(n) = A000203(A276086(n)).
 * https://oeis.org/A324653
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = sigma(A276086(n)); with primorial-base digits d_k of n
 *            (radix prime(k+1)), a(n) = Product_k (1 + p_k + ... + p_k^d_k),
 *            p_k = prime(k+1)
 * Range:     u8 n <= 14, u16 n <= 56, u32 n <= 388, u64 n <= 2302,
 *            u128 n <= 2310, big any n
 * Validated: full, pass, 2311 terms through n = 2310 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t result = 1;
    uint64_t m = (uint64_t)n;
    uint64_t p = 2;

    while (m > 0) {
        uint64_t d = m % p;
        m /= p;
        if (d > 0) {
            seq_t term = 1;
            seq_t pw = 1;
            uint64_t i;
            for (i = 0; i < d; i++) {
                pw *= (seq_t)p;
                term += pw;
            }
            result *= term;
        }
        /* next prime by trial division */
        do {
            p += (p == 2) ? 1 : 2;
            uint64_t q;
            int isp = 1;
            for (q = 2; q * q <= p; q++) {
                if (p % q == 0) { isp = 0; break; }
            }
            if (isp) break;
        } while (1);
    }
    return result;
}
