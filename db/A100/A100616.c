/*
 * A100616  Let B(n)(x) be the Bernoulli polynomials as defined in A001898,
 *          with B(n)(1) equal to the usual Bernoulli numbers A027641/A027642.
 *          Sequence gives denominators of B(n)(2).
 * https://oeis.org/A100616
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, frac
 * Formula:   B^(2)(n) = (1-n) B_n - n B_{n-1} (B_1 = -1/2); for n >= 3 one term vanishes and
 *            a(n) = Prod {p prime : (p-1) | m, p not dividing c}, (m, c) = (n, n-1) for even n,
 *            (n-1, n) for odd n (von Staudt-Clausen); a(0..2) = 1, 1, 6
 * Range:     u8 n <= 11, u16 n <= 59, u32 n <= 179, u64 n <= 719,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* den(B_m) = Prod_{(p-1) | m} p is squarefree and coprime to num(B_m), so the
   denominator of c B_m is den(B_m) without the primes dividing c.  Products
   only: exact mod 2^w in fixed widths. */
seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N <= 1) return 1;
    if (N == 2) return 6;
    uint64_t m = (N & 1) ? N - 1 : N, c = (N & 1) ? N : N - 1;
    seq_t r = 1;
    for (uint64_t d = 1; d * d <= m; d++) {
        if (m % d) continue;
        uint64_t ds[2] = {d, m / d};
        for (int t = 0; t < (d * d == m ? 1 : 2); t++) {
            uint64_t p = ds[t] + 1;
            int pr = 1;
            for (uint64_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; }
            if (pr && c % p) r *= (seq_t)p;
        }
    }
    return r;
}
