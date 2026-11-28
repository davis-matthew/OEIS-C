/*
 * A074915  Largest x such that the number of nonprimes (i.e., 1 and
 *          composites) in the reduced residue set (RRS(x)) of x equals n, or
 *          0 if there are no such numbers.
 * https://oeis.org/A074915
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = max{x : g(x) = n}, g(x) = phi(x) - (pi(x) - omega(x)) (0 if none)
 * Range:     u8 n <= 17, u16 n <= 6770, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* g(x) = #nonprimes in the reduced residue system of x = phi(x) - #{primes
   <= x not dividing x} = phi(x) - pi(x) + omega(x).
   Bound: for x >= 3, phi(x) > x/(e^gamma lnln x + 2.51/lnln x) (Rosser-
   Schoenfeld) and pi(x) < 1.25506 x/ln x; for 10^5 <= x <= 10^300 this gives
   g(x) >= phi(x) - pi(x) > 0.077 x.  So g(x) = n forces x < max(10^5, 13n),
   and scanning x <= X = max(10^5, 14N) settles every n <= N. */
static uint32_t *ans = NULL;
static uint64_t NC = 0;

static void build(uint64_t N)
{
    uint64_t X = 14 * N < 100000 ? 100000 : 14 * N;
    uint32_t *phi = (uint32_t *)malloc((X + 1) * sizeof(uint32_t));
    unsigned char *om = (unsigned char *)calloc(X + 1, 1);
    for (uint64_t i = 0; i <= X; i++) phi[i] = (uint32_t)i;
    for (uint64_t p = 2; p <= X; p++)
        if (phi[p] == p)
            for (uint64_t j = p; j <= X; j += p) { phi[j] -= phi[j] / (uint32_t)p; om[j]++; }
    free(ans);
    ans = (uint32_t *)calloc(N + 1, sizeof(uint32_t));
    uint64_t pi = 0;
    for (uint64_t x = 1; x <= X; x++) {
        if (x >= 2 && phi[x] == x - 1) pi++;
        int64_t g = (int64_t)phi[x] - (int64_t)pi + om[x];
        if (g >= 1 && (uint64_t)g <= N) ans[g] = (uint32_t)x;   /* x increasing: keeps the max */
    }
    free(phi); free(om);
    NC = N;
}

seq_t a(idx_t n)
{
    if ((uint64_t)n > NC) build(2 * (uint64_t)n > 16384 ? 2 * (uint64_t)n : 16384);
    return (seq_t)ans[n];
}
