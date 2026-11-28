/*
 * A331282  If A061395(n) < A001222(n), then a(n) = 1, otherwise a(n) = 0.
 * https://oeis.org/A331282
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 if pi(gpf(n)) < bigomega(n), else 0 (a(1) = 0)
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* pi table and spf table grown by doubling */
static uint32_t *spf = NULL, *pi = NULL;
static uint64_t L = 0;

static void build(uint64_t NL)
{
    free(spf); free(pi);
    spf = (uint32_t *)calloc(NL + 1, sizeof(uint32_t));
    pi = (uint32_t *)calloc(NL + 1, sizeof(uint32_t));
    uint32_t c = 0;
    for (uint64_t i = 2; i <= NL; i++) {
        if (!spf[i]) { c++; for (uint64_t j = i; j <= NL; j += i) if (!spf[j]) spf[j] = (uint32_t)i; }
        pi[i] = c;
    }
    L = NL;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n, big = 0, gpf = 1;
    if (m > L) build(m < 2 * L ? 2 * L : m);
    if (m == 1) return 0;
    while (m > 1) { uint64_t p = spf[m]; m /= p; big++; if (p > gpf) gpf = p; }
    return (seq_t)(pi[gpf] < big ? 1 : 0);
}
