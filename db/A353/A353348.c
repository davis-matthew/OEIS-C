/*
 * A353348  Dirichlet inverse of A353350, where A353350 is the characteristic
 *          function for numbers k such that A048675(k) is a multiple of 3.
 * https://oeis.org/A353348
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(1) = 1; a(n) = -Sum_{d|n, d<n} A353350(n/d) * a(d), where
 *            A353350(k) = 1 iff A048675(k) == 0 (mod 3); computed over the
 *            divisors of n
 * Range:     i8 n <= 65537, i16 n <= 65537, i32 n <= 65537, i64 n <= 65537,
 *            i128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   factor_u64, mem, prime_pi_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/prime_pi_u64.h"
#include "../utils/mem.h"

typedef struct { uint64_t val; int v; } A353348_div;

static int A353348_cmp(const void *x, const void *y)
{
    uint64_t p = ((const A353348_div *)x)->val;
    uint64_t q = ((const A353348_div *)y)->val;
    return (p > q) - (p < q);
}

seq_t a(idx_t n)
{
    uint64_t primes[64];
    uint64_t exps[64];
    size_t cnt = 0;
    size_t i, j, D = 1, k;
    A353348_div *dv;
    seq_t *av;
    seq_t res;

    if (n <= 1) return (seq_t)1;
    factor_u64((uint64_t)n, primes, exps, &cnt);
    for (i = 0; i < cnt; ++i) D *= (size_t)(exps[i] + 1);

    dv = (A353348_div *)malloc(D * sizeof(A353348_div));
    dv[0].val = 1; dv[0].v = 0;
    {
        size_t cur = 1;
        for (i = 0; i < cnt; ++i) {
            uint64_t pi = prime_pi_u64(primes[i]);
            int w = ((pi - 1) & 1) ? 2 : 1;
            size_t base = cur;
            uint64_t pw = 1;
            for (k = 1; k <= exps[i]; ++k) {
                pw *= primes[i];
                for (j = 0; j < base; ++j) {
                    dv[cur].val = dv[j].val * pw;
                    dv[cur].v = (int)((dv[j].v + (int)(k % 3) * w) % 3);
                    cur++;
                }
            }
        }
    }
    qsort(dv, D, sizeof(A353348_div), A353348_cmp);

    av = mem_new(seq_t, D);
    av[0] = 1;
    for (i = 1; i < D; ++i) {
        seq_t s = 0;
        for (j = 0; j < i; ++j) {
            if (dv[i].val % dv[j].val) continue;
            {
                uint64_t q = dv[i].val / dv[j].val;
                size_t lo = 0, hi = i;
                while (lo < hi) {
                    size_t mid = (lo + hi) / 2;
                    if (dv[mid].val < q) lo = mid + 1; else hi = mid;
                }
                if (dv[lo].v == 0) s += av[j];
            }
        }
        av[i] = -s;
    }
    res = av[D - 1];
    mem_free(av);
    free(dv);
    return res;
}
