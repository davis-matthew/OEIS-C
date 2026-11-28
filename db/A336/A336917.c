/*
 * A336917  Number of iterations of x -> A252463(x) needed before the result
 *          is deficient, when starting from x=n.
 * https://oeis.org/A336917
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of steps x -> A252463(x) from x = n until sigma(x) <
 *            2x; A252463(2m) = m, A252463(odd x) = x with each prime replaced
 *            by the previous prime (A064989)
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-22)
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

static uint64_t A336917_prevp(uint64_t p)
{
    uint64_t q, r;
    for (q = p - 1; ; q--) {
        for (r = 2; r * r <= q && q % r; r++) ;
        if (r * r > q) return q;
    }
}

/* (The old code was wrong from a(1575) = 3 on.) */
seq_t a(idx_t n)
{
    uint64_t x = (uint64_t)n, k = 0;
    if (x < 1) return (seq_t)0;
    for (;;) {
        uint64_t P[64], E[64];
        int np = fac64(x, P, E), i;
        unsigned __int128 s = 1;
        for (i = 0; i < np; i++) {               /* sigma(x) */
            unsigned __int128 t = 1, q = 1;
            uint64_t j;
            for (j = 0; j < E[i]; j++) { q *= P[i]; t += q; }
            s *= t;
        }
        if (s < (unsigned __int128)2 * x) return (seq_t)k;
        if (x % 2 == 0) x /= 2;
        else {
            uint64_t y = 1;
            for (i = 0; i < np; i++) { uint64_t j; for (j = 0; j < E[i]; j++) y *= A336917_prevp(P[i]); }
            x = y;
        }
        k++;
    }
}
