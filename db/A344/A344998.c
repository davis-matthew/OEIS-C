/*
 * A344998  a(n) = A342001(n) * A344753(n).
 * https://oeis.org/A344998
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A342001(n) * A344753(n), where A342001(n) = Sum_{p^v||n}
 *            v*rad(n)/p and A344753(n) = sigma(n) + psi(n) - 2n
 * Range:     u8 n <= 17, u16 n <= 203, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)0;

    uint64_t m = (uint64_t)n;
    seq_t sig = 1, psi = 1, rad = 1;
    seq_t radsum = 0; /* sum of v / p, scaled later */
    /* we compute sum v*rad/p after rad is known; store primes/exponents */
    uint64_t pr[64];
    unsigned ex[64];
    int cnt = 0;

    for (uint64_t p = 2; p <= m / p; ++p) {
        if (m % p == 0) {
            unsigned e = 0;
            seq_t term = 1, pw = 1, pe1 = 1;
            while (m % p == 0) {
                m /= p;
                ++e;
                if (e > 1) pe1 = pe1 * (seq_t)p;
                pw = pw * (seq_t)p;
                term = term + pw;
            }
            sig = sig * term;
            psi = psi * pe1 * ((seq_t)p + 1);
            rad = rad * (seq_t)p;
            pr[cnt] = p; ex[cnt] = e; ++cnt;
        }
    }
    if (m > 1) {
        sig = sig * ((seq_t)m + 1);
        psi = psi * ((seq_t)m + 1);
        rad = rad * (seq_t)m;
        pr[cnt] = m; ex[cnt] = 1; ++cnt;
    }

    for (int i = 0; i < cnt; ++i)
        radsum = radsum + (seq_t)ex[i] * (rad / (seq_t)pr[i]);

    seq_t b = sig + psi - (seq_t)2 * (seq_t)n;
    return radsum * b;
}
