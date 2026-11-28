/*
 * A035109  Numerators in the expansion of the Dirichlet series zeta(s) *
 *          Product((1+p^-s) / (1-p^(1-s))), p > 2.
 * https://oeis.org/A035109
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, mult, changed
 * Formula:   a(n) = Sum_{d|n, d odd} psi(d), psi = A001615; multiplicative
 *            with a(2^e) = 1, a(p^e) = 1 + (p+1)*(1 + p + ... + p^(e-1)) for
 *            odd p
 * Range:     u8 n <= 104, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    seq_t result = 1;
    uint64_t p;

    while ((m & 1) == 0) {
        m >>= 1;
    }
    for (p = 3; p * p <= m; p += 2) {
        if (m % p == 0) {
            seq_t s = 0;
            seq_t pw = 1;
            while (m % p == 0) {
                m /= p;
                s += pw;
                pw *= (seq_t)p;
            }
            result *= (seq_t)1 + ((seq_t)p + 1) * s;
        }
    }
    if (m > 1) {
        result *= (seq_t)1 + ((seq_t)m + 1);
    }
    return result;
}
