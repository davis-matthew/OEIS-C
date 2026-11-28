/*
 * A382327  Numbers with a record ratio of proper factorizations to prime
 *          factors (counted with multiplicity).
 * https://oeis.org/A382327
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k (increasing) where A028422(k)/A001222(k) exceeds
 *            its value at all smaller k; computed by sieve (factorization
 *            counts via coin-change DP, bigomega via prime-power sieve),
 *            doubling the limit as needed
 * Range:     u8 n <= 12, u16 n <= 37, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 44 terms through n = 44 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#define A382327_MAXT 4096
static uint64_t A382327_terms[A382327_MAXT];
static size_t A382327_cnt = 0;
static uint64_t A382327_limit = 0;

static void A382327_build(uint64_t N)
{
    uint32_t *g = (uint32_t *)malloc((N + 1) * sizeof(uint32_t));
    uint8_t *om = (uint8_t *)calloc(N + 1, 1);
    if (!g || !om) { free(g); free(om); return; }
    for (uint64_t i = 0; i <= N; i++) g[i] = 0;
    g[1] = 1;
    for (uint64_t d = 2; d <= N; d++)
        for (uint64_t m = d; m <= N; m += d)
            g[m] += g[m / d];
    for (uint64_t p = 2; p <= N; p++) {
        if (om[p] != 0) continue;
        for (uint64_t q = p; q <= N; ) {
            for (uint64_t m = q; m <= N; m += q) om[m]++;
            if (q > N / p) break;
            q *= p;
        }
    }
    A382327_cnt = 0;
    uint64_t bn = 0, bd = 1;
    for (uint64_t k = 2; k <= N; k++) {
        uint64_t num = (uint64_t)g[k] - 1;
        uint64_t den = om[k];
        if (num * bd > bn * den) {
            bn = num; bd = den;
            if (A382327_cnt < A382327_MAXT) A382327_terms[A382327_cnt++] = k;
        }
    }
    A382327_limit = N;
    free(g);
    free(om);
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (A382327_limit == 0) A382327_build(1u << 16);
    while ((uint64_t)n > A382327_cnt && A382327_limit < (1ULL << 31)) {
        uint64_t prev = A382327_limit;
        A382327_build(prev * 2);
        if (A382327_limit == prev) break;
    }
    if ((uint64_t)n > A382327_cnt) return 0;
    return (seq_t)A382327_terms[n - 1];
}
