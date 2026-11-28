/*
 * A377869  Numbers k such that A276085(k) has no divisors of the form p^p,
 *          where A276085 is fully additive with a(p) = p#/p.
 * https://oeis.org/A377869
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search over k >= 2: keep k if A276085(k) has no divisor p^p. S =
 *            A276085(k) = Sum_{p^e || k} e * (product of primes < p). Since
 *            p^p | S needs p^p <= S < 64 * 4^Q (Q = largest prime factor of
 *            k), only primes p with p*log2(p) <= 2Q+8 are tested. Each is
 *            tested modulo p^J (the largest J <= p with p^...
 * Range:     u8 n <= 173, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   build_primes_upto, factor_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/build_primes_upto.h"
#include "../utils/factor_u64.h"
#include "../utils/mem.h"

static uint64_t *g_pl = NULL;   /* primes up to g_limit */
static size_t g_np = 0;
static uint64_t g_limit = 0;
static size_t g_nchk = 0;       /* number of primes that are tested */
static uint32_t *g_mod = NULL;  /* p^J */
static uint32_t *g_jexp = NULL; /* J */
static uint32_t *g_tab = NULL;  /* g_tab[j*g_np + i] = P(prime_i) mod g_mod[j] */

static unsigned flog2_u64(uint64_t x)
{
    unsigned r = 0;
    while (x > 1) { x >>= 1; ++r; }
    return r;
}

static void g_ensure(uint64_t Q)
{
    if (g_np > 0 && g_limit >= Q) return;
    uint64_t lim = Q;
    if (lim < 2 * g_limit) lim = 2 * g_limit;
    if (lim < 1024) lim = 1024;
    free(g_pl); free(g_mod); free(g_jexp); free(g_tab);
    g_pl = NULL; g_np = 0;
    build_primes_upto((idx_t)lim, &g_pl, &g_np);
    g_limit = lim;
    uint64_t B = 2 * lim + 8;
    g_nchk = 0;
    while (g_nchk < g_np && g_pl[g_nchk] * flog2_u64(g_pl[g_nchk]) <= B) g_nchk++;
    g_mod = (uint32_t *)malloc((g_nchk + 1) * sizeof(uint32_t));
    g_jexp = (uint32_t *)malloc((g_nchk + 1) * sizeof(uint32_t));
    g_tab = (uint32_t *)malloc((g_nchk * g_np + 1) * sizeof(uint32_t));
    for (size_t j = 0; j < g_nchk; ++j) {
        uint64_t p = g_pl[j];
        uint64_t M = p, J = 1;
        while (J < p && M * p < ((uint64_t)1 << 32)) { M *= p; ++J; }
        g_mod[j] = (uint32_t)M;
        g_jexp[j] = (uint32_t)J;
        uint64_t prod = 1 % M;
        uint32_t *row = g_tab + j * g_np;
        for (size_t i = 0; i < g_np; ++i) {
            row[i] = (uint32_t)prod;
            prod = (prod * (g_pl[i] % M)) % M;
        }
    }
}

static size_t g_index(uint64_t p)
{
    size_t lo = 0, hi = g_np;
    while (lo < hi) {
        size_t mid = (lo + hi) >> 1;
        if (g_pl[mid] < p) lo = mid + 1; else hi = mid;
    }
    return lo;
}

/* Exact check: does p^p divide S = Sum e_i * P(q_i)? */
static bool big_check(const uint64_t *f, const uint64_t *e, const size_t *idx,
                      size_t fc, uint64_t Q, uint64_t p)
{
    size_t cap = (size_t)(2 * Q / 32 + 16);
    uint32_t *S = (uint32_t *)calloc(cap, sizeof(uint32_t));
    uint32_t *P = (uint32_t *)calloc(cap, sizeof(uint32_t));
    size_t slen = 1;
    (void)f;
    for (size_t t = 0; t < fc; ++t) {
        size_t plen = 1;
        P[0] = 1;
        for (size_t i = 0; i < idx[t]; ++i) {
            uint64_t carry = 0, m = g_pl[i];
            for (size_t l = 0; l < plen; ++l) {
                uint64_t v = (uint64_t)P[l] * m + carry;
                P[l] = (uint32_t)v; carry = v >> 32;
            }
            if (carry) P[plen++] = (uint32_t)carry;
        }
        {   /* multiply by exponent */
            uint64_t carry = 0, m = e[t];
            for (size_t l = 0; l < plen; ++l) {
                uint64_t v = (uint64_t)P[l] * m + carry;
                P[l] = (uint32_t)v; carry = v >> 32;
            }
            if (carry) P[plen++] = (uint32_t)carry;
        }
        if (plen > slen) slen = plen;
        uint64_t carry = 0;
        for (size_t l = 0; l < slen; ++l) {
            uint64_t v = (uint64_t)S[l] + (l < plen ? P[l] : 0) + carry;
            S[l] = (uint32_t)v; carry = v >> 32;
        }
        if (carry) S[slen++] = (uint32_t)carry;
        for (size_t l = 0; l < plen; ++l) P[l] = 0;
    }
    bool res = true;
    for (uint64_t v = 0; v < p; ++v) {
        uint64_t rem = 0;
        for (size_t l = slen; l-- > 0;) {
            uint64_t cur = (rem << 32) | S[l];
            S[l] = (uint32_t)(cur / p);
            rem = cur % p;
        }
        if (rem != 0) { res = false; break; }
        while (slen > 1 && S[slen - 1] == 0) --slen;
    }
    free(S); free(P);
    return res;
}

/* true if A276085(k) has a divisor p^p (k >= 2) */
static bool has_pp(uint64_t k)
{
    uint64_t f[64], e[64];
    size_t fc = 0;
    factor_u64(k, f, e, &fc);
    uint64_t Q = 0, om = 0;
    for (size_t i = 0; i < fc; ++i) { if (f[i] > Q) Q = f[i]; om += e[i]; }
    g_ensure(Q);
    size_t idx[64];
    for (size_t i = 0; i < fc; ++i) idx[i] = g_index(f[i]);
    uint64_t B = 2 * Q + 8;
    for (size_t j = 0; j < g_nchk; ++j) {
        uint64_t p = g_pl[j];
        if (p * flog2_u64(p) > B) break;
        uint64_t M = g_mod[j];
        const uint32_t *row = g_tab + j * g_np;
        uint64_t r = 0;
        for (size_t i = 0; i < fc; ++i)
            r = (r + (e[i] % M) * row[idx[i]]) % M;
        if (r != 0) continue;
        if ((uint64_t)g_jexp[j] >= p) return true;
        if (big_check(f, e, idx, fc, Q, p)) return true;
    }
    (void)om;
    return false;
}

static seq_t *cache = NULL;
static size_t cache_len = 0, cache_cap = 0;
static uint64_t next_k = 2;

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (cache_len < (size_t)n) {
        if (!has_pp(next_k)) {
            if (cache_len >= cache_cap) {
                cache_cap = cache_cap ? cache_cap * 2 : 64;
                cache = mem_resize(seq_t, cache, cache_cap);
            }
            cache[cache_len++] = (seq_t)next_k;
        }
        ++next_k;
    }
    return cache[(size_t)(n - 1)];
}
