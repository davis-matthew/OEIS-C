/*
 * A294337  Number of ways to write 2^n as a finite power-tower a^(b^(c^...))
 *          of positive integers greater than one.
 * https://oeis.org/A294337
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d|n} A294336(d); A294336(1) = 1, A294336(i) = 1 +
 *            Sum_{d|g, d>1} A294336(d) with g = gcd of the prime exponents of i
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* A294336 table (towers for the exponent) grown by doubling; spf sieve alongside */
static uint64_t *T = NULL;
static uint32_t *spf = NULL;
static uint64_t L = 0;

static uint64_t gcd64(uint64_t x, uint64_t y) { while (y) { uint64_t t = x % y; x = y; y = t; } return x; }

static void build(uint64_t NL)
{
    free(T); free(spf);
    spf = (uint32_t *)calloc(NL + 1, sizeof(uint32_t));
    T = (uint64_t *)calloc(NL + 1, sizeof(uint64_t));
    for (uint64_t i = 2; i <= NL; i++)
        if (!spf[i]) for (uint64_t j = i; j <= NL; j += i) if (!spf[j]) spf[j] = (uint32_t)i;
    T[1] = 1;
    for (uint64_t i = 2; i <= NL; i++) {
        uint64_t t = i, g = 0;
        while (t > 1) {
            uint64_t p = spf[t], e = 0;
            while (t % p == 0) { t /= p; e++; }
            g = gcd64(g, e);
        }
        uint64_t v = 1;
        for (uint64_t d = 2; d <= g; d++) if (g % d == 0) v += T[d];   /* g < i */
        T[i] = v;
    }
    L = NL;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, s = 0;
    if (N > L) build(N < 2 * L ? 2 * L : N);
    for (uint64_t d = 1; d * d <= N; d++)
        if (N % d == 0) { s += T[d]; if (d * d != N) s += T[N / d]; }
    return (seq_t)s;
}
