/*
 * A062957  a(n) = C(n^2) - C(n), where C(n) is Chowla's function (A048050).
 * https://oeis.org/A062957
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = sigma(n^2) - sigma(n) - n^2 + n, where sigma(n^2) and
 *            sigma(n) come from the prime factorization of n
 * Range:     u8 n <= 17, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t s1 = 1, s2 = 1;
    idx_t m = n;
    for (idx_t p = 2; p <= m / p; ++p) {
        if (m % p == 0) {
            seq_t t1 = 1, t2 = 1, pw1 = 1, pw2 = 1;
            while (m % p == 0) {
                m /= p;
                pw1 *= (seq_t)p;
                t1 += pw1;          /* 1 + p + ... + p^e */
                pw2 *= (seq_t)p;
                t2 += pw2;
                pw2 *= (seq_t)p;
                t2 += pw2;          /* 1 + p + ... + p^(2e) */
            }
            s1 *= t1;
            s2 *= t2;
        }
    }
    if (m > 1) {
        seq_t p = (seq_t)m;
        s1 *= (p + 1);
        s2 *= (p * p + p + 1);
    }
    seq_t N = (seq_t)n;
    seq_t r = s2 + N;
    r -= s1;
    r -= N * N;
    return r;
}
