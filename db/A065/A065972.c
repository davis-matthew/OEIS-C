/*
 * A065972  Inverse binomial transform of A064413.
 * https://oeis.org/A065972
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=0..n-1} (-1)^(n-1-k) * binomial(n-1,k) *
 *            A064413(k+1); A064413 (EKG) computed by sieve/greedy simulation
 * Range:     i8 n <= 7, i16 n <= 15, i32 n <= 30, i64 n <= 32, i128 n <= 32,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 32 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "../utils/mem.h"

#define EKG_LIMIT 2000000

static uint32_t *ekg_terms = NULL;   /* 1-based */
static size_t ekg_len = 0;
static size_t ekg_cap = 0;
static bool ekg_used[EKG_LIMIT + 2];
static uint32_t ekg_spf[EKG_LIMIT + 1];
static int ekg_primes[150000];
static size_t ekg_pcnt = 0;

static void ekg_build_sieve(void)
{
    for (int i = 2; i <= EKG_LIMIT; ++i) {
        if (ekg_spf[i] == 0) {
            ekg_spf[i] = (uint32_t)i;
            ekg_primes[ekg_pcnt++] = i;
        }
        for (size_t j = 0; j < ekg_pcnt; ++j) {
            int p = ekg_primes[j];
            int64_t mult = (int64_t)i * p;
            if (mult > EKG_LIMIT) break;
            if ((uint32_t)p > ekg_spf[i]) break;
            ekg_spf[mult] = (uint32_t)p;
        }
    }
}

static void ekg_reserve(size_t n)
{
    if (n <= ekg_cap) return;
    size_t nc = ekg_cap ? ekg_cap * 2 : 64;
    while (nc < n) nc <<= 1;
    uint32_t *p = (uint32_t *)realloc(ekg_terms, nc * sizeof(uint32_t));
    if (p == NULL) exit(1);
    ekg_terms = p;
    ekg_cap = nc;
}

static void ekg_init(void)
{
    if (ekg_len > 0) return;
    ekg_build_sieve();
    ekg_reserve(4);
    ekg_terms[1] = 1;
    ekg_terms[2] = 2;
    ekg_len = 2;
    ekg_used[1] = true;
    ekg_used[2] = true;
}

static void ekg_next(void)
{
    uint32_t prev = ekg_terms[ekg_len];
    uint32_t x = prev;
    uint32_t best = UINT32_MAX;
    while (x > 1) {
        uint32_t p = ekg_spf[x];
        while (x % p == 0) x /= p;
        uint32_t c = p;
        while (c <= EKG_LIMIT && ekg_used[c]) c += p;
        if (c < best) best = c;
    }
    if (best == UINT32_MAX) best = prev + 1;
    ekg_used[best] = true;
    ekg_reserve(ekg_len + 2);
    ekg_terms[++ekg_len] = best;
}

static uint32_t A064413_a(uint64_t n)
{
    ekg_init();
    while (n > ekg_len) ekg_next();
    return ekg_terms[n];
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    idx_t m = n - 1;
    A064413_a((uint64_t)n);   /* ensure all terms 1..n are computed */
    seq_t sum = 0;
    seq_t c = 1;              /* binomial(m, k) */
    for (idx_t k = 0; k <= m; ++k) {
        seq_t t = c * (seq_t)A064413_a((uint64_t)(k + 1));
        if (((m - k) & 1) != 0) sum -= t;
        else sum += t;
        if (k < m) c = c * (seq_t)(m - k) / (seq_t)(k + 1);
    }
    return sum;
}
