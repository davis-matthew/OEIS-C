/*
 * A038995  Number of sublattices of index n in generic 8-dimensional lattice.
 * https://oeis.org/A038995
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, mult
 * Formula:   multiplicative with a(p^e) = [e+7, 7]_p (Gaussian binomial)
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 21, u64 n <= 455,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* a(p^e) = Prod_{k=1..D-1} (p^(e+k) - 1)/(p^k - 1) = Gaussian binomial [e+D-1, D-1]_p,
   built by the q-Pascal rule (additions and multiplications only, so exact
   mod 2^w in fixed widths); a is multiplicative.  D = 8. */
static seq_t gauss(uint64_t p, uint64_t N, uint64_t K)    /* [N, K]_p */
{
    seq_t T[200], qp[200];
    qp[0] = 1;
    for (uint64_t i = 1; i <= N; i++) qp[i] = qp[i - 1] * (seq_t)p;
    T[0] = 1;
    for (uint64_t i = 1; i <= N; i++) {
        T[i] = 1;
        for (uint64_t j = i - 1; j >= 1; j--) T[j] = T[j - 1] + qp[j] * T[j];
    }
    return T[K];
}

seq_t a(idx_t n)
{
    const uint64_t D = 8;
    uint64_t m = (uint64_t)n;
    seq_t r = 1;
    for (uint64_t p = 2; m > 1; p++) {
        if (p * p > m) p = m;
        if (m % p) continue;
        uint64_t e = 0;
        while (m % p == 0) { m /= p; e++; }
        r *= gauss(p, e + D - 1, D - 1);          /* e <= 63, so N < 200 */
    }
    return r;
}
