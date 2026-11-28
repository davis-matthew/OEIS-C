/*
 * A035225  Coefficients in expansion of Dirichlet series Product_p
 *          (1-(Kronecker(m,p)+1)*p^(-s) + Kronecker(m,p)*p^(-2s))^(-1) for m
 *          = 43.
 * https://oeis.org/A035225
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, mult
 * Formula:   a(n) = sum_{d|n} Kronecker(43, d); multiplicative with a(p^e) =
 *            e+1, 1, or (1+(-1)^e)/2 as chi(p) = Kronecker(43, p) is 1, 0, -1;
 *            chi(p) by Euler's criterion (p odd) or the mod-8 rule (p = 2)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* The old code read (p/43) from a residue table without the reciprocity sign (-1)^((p-1)/2 * 21), wrong for p = 3 (mod 4): (43/83) = -1. */
static int kron_p(int64_t m, uint64_t p)     /* Kronecker (m / p), p prime */
{
    uint64_t a, r = 1, e;
    if (p == 2) {
        int64_t t = ((m % 8) + 8) % 8;
        if (t % 2 == 0) return 0;
        return (t == 1 || t == 7) ? 1 : -1;
    }
    a = (uint64_t)(((m % (int64_t)p) + (int64_t)p) % (int64_t)p);
    if (a == 0) return 0;
    for (e = (p - 1) / 2; e; e >>= 1) {       /* Euler's criterion */
        if (e & 1) r = (uint64_t)((unsigned __int128)r * a % p);
        a = (uint64_t)((unsigned __int128)a * a % p);
    }
    return r == 1 ? 1 : -1;
}

/* a(p^e) = sum_{i=0..e} chi(p)^i */
static seq_t pp(int chi, uint64_t e)
{
    if (chi == 1) return (seq_t)(e + 1);
    if (chi == 0) return (seq_t)1;
    return (seq_t)((e % 2 == 0) ? 1 : 0);
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n, p;
    seq_t r = 1;
    if (n < 1) return (seq_t)0;
    for (p = 2; p * p <= m; p += (p == 2 ? 1 : 2)) {
        uint64_t e = 0;
        while (m % p == 0) { m /= p; e++; }
        if (e) r *= pp(kron_p(43, p), e);
    }
    if (m > 1) r *= pp(kron_p(43, m), 1);
    return r;
}
