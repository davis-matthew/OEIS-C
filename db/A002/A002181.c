/*
 * A002181  Least number k such that phi(k) = m, where m runs through the
 *          values (A002202) taken by phi.
 * https://oeis.org/A002181
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = min{k : phi(k) = m_n}, m_n the n-th totient value (A002202)
 * Range:     u8 n <= 63, u16 n <= 7380, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* If phi(k) = m then k/phi(k) = Prod_{p|k} p/(p-1) <= Prod_{p<=29} p/(p-1) < 6.4
   for every k < 2*3*5*...*31 (about 2e11), so all preimages of m <= X lie in
   k <= 7X.  Sieve phi up to 7X, keep the least preimage of each m <= X, and
   double X until it holds n totient values. */
static uint64_t *res = NULL;   /* res[i] = a(i+1) */
static uint64_t rcnt = 0, rX = 0;

static void build(uint64_t X)
{
    uint64_t K = 7 * X;
    uint32_t *phi = (uint32_t *)malloc((K + 1) * sizeof(uint32_t));
    uint32_t *mn = (uint32_t *)calloc(X + 1, sizeof(uint32_t));
    for (uint64_t i = 0; i <= K; i++) phi[i] = (uint32_t)i;
    for (uint64_t p = 2; p <= K; p++)
        if (phi[p] == p)
            for (uint64_t j = p; j <= K; j += p) phi[j] -= phi[j] / (uint32_t)p;
    for (uint64_t k = 1; k <= K; k++)
        if (phi[k] <= X && mn[phi[k]] == 0) mn[phi[k]] = (uint32_t)k;
    free(res);
    rcnt = 0;
    for (uint64_t m = 1; m <= X; m++) if (mn[m]) rcnt++;
    res = (uint64_t *)malloc((rcnt + 1) * sizeof(uint64_t));
    rcnt = 0;
    for (uint64_t m = 1; m <= X; m++) if (mn[m]) res[rcnt++] = mn[m];
    free(phi);
    free(mn);
    rX = X;
}

seq_t a(idx_t n)
{
    uint64_t X = rX ? rX : 1024;
    while (rcnt < (uint64_t)n) { if (rX) X = 2 * rX; build(X); }
    return (seq_t)res[n - 1];
}
