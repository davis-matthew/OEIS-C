/*
 * A364574  Dirichlet inverse of A005941.
 * https://oeis.org/A364574
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(1) = 1, a(n) = -Sum_{d|n, d<n} A005941(n/d) * a(d) (Dirichlet
 *            inverse of A005941)
 * Range:     i8 n <= 18, i16 n <= 52, i32 n <= 130, i64 n <= 310,
 *            i128 n <= 718, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static uint32_t *A005941_pi_tab = NULL;
static uint64_t A005941_pi_cap = 0;

static void A005941_ensure_sieve(uint64_t lim) {
    if (lim < A005941_pi_cap) return;
    uint64_t cap = A005941_pi_cap ? A005941_pi_cap : 1024;
    while (cap <= lim) cap *= 2;
    unsigned char *comp = (unsigned char *)calloc(cap, 1);
    uint32_t *tab = (uint32_t *)malloc(cap * sizeof(uint32_t));
    comp[0] = 1;
    if (cap > 1) comp[1] = 1;
    for (uint64_t i = 2; i * i < cap; i++)
        if (!comp[i])
            for (uint64_t j = i * i; j < cap; j += i) comp[j] = 1;
    uint32_t c = 0;
    for (uint64_t i = 0; i < cap; i++) {
        if (!comp[i]) c++;
        tab[i] = c;
    }
    free(comp);
    free(A005941_pi_tab);
    A005941_pi_tab = tab;
    A005941_pi_cap = cap;
}

static seq_t A005941_pow2(uint64_t e) {
    seq_t r = 1;
    for (uint64_t i = 0; i < e; i++) r = r * 2;
    return r;
}

static seq_t A005941_a(idx_t n) {
    A005941_ensure_sieve(n);
    seq_t s = 0;
    uint64_t m = n;
    uint64_t j = 0;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p != 0) continue;
        uint64_t idx = A005941_pi_tab[p];
        while (m % p == 0) {
            m /= p;
            s += A005941_pow2(idx - 1 + j);
            j++;
        }
    }
    if (m > 1) {
        uint64_t idx = A005941_pi_tab[m];
        s += A005941_pow2(idx - 1 + j);
    }
    return s + 1;
}

static seq_t *inv_cache = NULL;
static uint64_t inv_cap = 0;

static void inv_build(uint64_t N) {
    seq_t *f = mem_new(seq_t, N + 1);
    seq_t *r = mem_new(seq_t, N + 1);
    for (uint64_t m = 1; m <= N; m++) f[m] = A005941_a(m);
    r[1] = 1;
    for (uint64_t d = 1; d <= N; d++) {
        if (d > 1) r[d] = -r[d];
        for (uint64_t k = 2; d * k <= N; k++)
            r[d * k] += f[k] * r[d];
    }
    mem_free(f);
    if (inv_cache) mem_free(inv_cache);
    inv_cache = r;
    inv_cap = N;
}

seq_t a(idx_t n) {
    if (n > inv_cap) {
        uint64_t N = 1024;
        if (inv_cap * 2 > N) N = inv_cap * 2;
        if ((uint64_t)n > N) N = n;
        inv_build(N);
    }
    return inv_cache[n];
}
