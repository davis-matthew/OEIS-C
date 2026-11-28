/*
 * A340084  a(n) = gcd(n-1, A336466(n)); Odd part of A340081(n).
 * https://oeis.org/A340084
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd(n-1, A336466(n)), A336466 fully multiplicative with
 *            A336466(p) = odd part of p-1
 * Range:     u8 n <= 522, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int fac64(uint64_t n, uint64_t *P, uint64_t *E)
{
    int k = 0;
    uint64_t p;
    for (p = 2; p * p <= n; p++)
        if (n % p == 0) { P[k] = p; E[k] = 0; while (n % p == 0) { n /= p; E[k]++; } k++; }
    if (n > 1) { P[k] = n; E[k] = 1; k++; }
    return k;
}

/* the gcd is taken step by step mod n-1, so A336466(n) is never formed in
   full (the old code was wrong from a(343) = 9 on) */
seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n, P[64], E[64], g, r = 1;
    int np, i;
    if (m < 1) return (seq_t)0;
    if (m == 1) return (seq_t)1;             /* gcd(0, A336466(1)) = 1 */
    g = m - 1;
    np = fac64(m, P, E);
    for (i = 0; i < np; i++) {
        uint64_t o = P[i] - 1, j;
        while (o && o % 2 == 0) o /= 2;
        for (j = 0; j < E[i]; j++) r = (uint64_t)((unsigned __int128)r * (o % g) % g);
    }
    {   /* gcd(n-1, A336466(n)) = gcd(n-1, A336466(n) mod (n-1)) */
        uint64_t a1 = g, b1 = r;
        while (b1) { uint64_t t = a1 % b1; a1 = b1; b1 = t; }
        return (seq_t)a1;
    }
}
