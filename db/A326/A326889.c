/*
 * A326889  a(1) = 1; thereafter a(n) = a(n-1) / phi(n) if phi(n) divides
 *          a(n-1), otherwise a(n) = a(n-1) * phi(n), where phi is the Euler
 *          phi-function A000010.
 * https://oeis.org/A326889
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1; a(n) = a(n-1)/phi(n) if phi(n) | a(n-1), else a(n-1) phi(n) (prime exponents)
 * Range:     u8 n <= 10, u16 n <= 23, u32 n <= 87, u64 n <= 179,
 *            u128 n <= 330, big any n
 * Validated: full, pass, 2500 terms through n = 2500 (2026-11-26)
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

static uint64_t phi(uint64_t m) { uint64_t r = m; for (uint64_t p = 2; p * p <= m; p++) if (m % p == 0) { while (m % p == 0) m /= p; r -= r / p; } if (m > 1) r -= r / m; return r; }

/* products only: exact mod 2^w in fixed widths */
seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N < done) { for (uint64_t i = 0; i < ecap; i++) E[i] = 0; done = 1; }
    need(N + 2);
    for (; done < N; done++) {
        uint64_t m = phi(done + 1), pr[64], ex[64];
        int c = 0, divides = 1;
        for (uint64_t p = 2; p * p <= m; p++)
            if (m % p == 0) { pr[c] = p; ex[c] = 0; while (m % p == 0) { m /= p; ex[c]++; } c++; }
        if (m > 1) { pr[c] = m; ex[c] = 1; c++; }
        for (int k = 0; k < c; k++) if (E[pr[k]] < ex[k]) divides = 0;
        for (int k = 0; k < c; k++) E[pr[k]] = divides ? E[pr[k]] - (uint32_t)ex[k] : E[pr[k]] + (uint32_t)ex[k];
    }
    seq_t v = 1;
    for (uint64_t p = 2; p < ecap; p++) for (uint32_t j = 0; j < E[p]; j++) v *= (seq_t)p;
    return v;
}
