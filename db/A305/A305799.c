/*
 * A305799  Dirichlet convolution of A078899 with itself.
 * https://oeis.org/A305799
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d|n} A078899(d)*A078899(n/d), where A078899(k) = #{j
 *            <= k : gpf(j) = gpf(k)}, gpf(1)=1 (sieve + divisor sum)
 * Range:     u8 n <= 215, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/mem.h"

static uint32_t *A078899_cache = NULL;
static size_t A078899_cap = 0;

static void A078899_ensure(size_t limit)
{
    if (limit <= A078899_cap) return;
    size_t lim = limit;
    if (lim < 2 * A078899_cap) lim = 2 * A078899_cap;
    free(A078899_cache);
    uint32_t *gpf = (uint32_t *)calloc(lim + 1, sizeof(uint32_t));
    uint32_t *cnt = (uint32_t *)calloc(lim + 1, sizeof(uint32_t));
    A078899_cache = (uint32_t *)calloc(lim + 1, sizeof(uint32_t));
    if (!gpf || !cnt || !A078899_cache) exit(EXIT_FAILURE);
    for (size_t p = 2; p <= lim; ++p) {
        if (gpf[p] == 0) {
            for (size_t m = p; m <= lim; m += p) gpf[m] = (uint32_t)p;
        }
    }
    gpf[1] = 1;
    for (size_t i = 1; i <= lim; ++i) {
        ++cnt[gpf[i]];
        A078899_cache[i] = cnt[gpf[i]];
    }
    free(gpf);
    free(cnt);
    A078899_cap = lim;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    size_t N = (size_t)n;
    A078899_ensure(N);
    seq_t s = 0;
    for (size_t d = 1; d <= N; ++d) {
        if (N % d == 0) {
            s += (seq_t)A078899_cache[d] * (seq_t)A078899_cache[N / d];
        }
    }
    return s;
}
