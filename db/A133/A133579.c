/*
 * A133579  a(0)=a(1)=1; for n > 1, a(n) = 3*a(n-1) if a(n-1) and n are
 *          coprime, otherwise a(n) = a(n-1)/gcd(a(n-1), n).
 * https://oeis.org/A133579
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = a(1) = 1; a(n) = 3 a(n-1) if gcd(a(n-1), n) = 1, else a(n-1)/gcd(a(n-1), n)
 *            (kept as prime exponents)
 * Range:     u8 n <= 22, u16 n <= 49, u32 n <= 106, u64 n <= 223,
 *            u128 n <= 457, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint32_t *E = NULL;
static uint64_t ecap = 0, done = 1;

static void need(uint64_t m)
{
    if (m < ecap) return;
    uint64_t nc = ecap ? ecap : 1024;
    while (nc <= m) nc *= 2;
    E = (uint32_t *)realloc(E, nc * sizeof(uint32_t));
    for (uint64_t i = ecap; i < nc; i++) E[i] = 0;
    ecap = nc;
}

/* products only: exact mod 2^w in fixed widths */
seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N <= 1) return 1;
    if (N < done) { for (uint64_t i = 0; i < ecap; i++) E[i] = 0; done = 1; }
    need(N + 4);
    for (uint64_t i = done + 1; i <= N; i++) {
        uint64_t pr[64], ex[64], m = i;
        int c = 0, coprime = 1;
        for (uint64_t p = 2; p * p <= m; p++)
            if (m % p == 0) { pr[c] = p; ex[c] = 0; while (m % p == 0) { m /= p; ex[c]++; } c++; }
        if (m > 1) { pr[c] = m; ex[c] = 1; c++; }
        for (int k = 0; k < c; k++) if (E[pr[k]]) coprime = 0;
        if (coprime) E[3]++;
        else for (int k = 0; k < c; k++) E[pr[k]] -= (E[pr[k]] < ex[k] ? E[pr[k]] : (uint32_t)ex[k]);
    }
    done = N;
    seq_t v = 1;
    for (uint64_t p = 2; p < ecap; p++) for (uint32_t j = 0; j < E[p]; j++) v *= (seq_t)p;
    return v;
}
