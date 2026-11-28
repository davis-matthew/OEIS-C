/*
 * A368403  Starts of runs of 3 consecutive integers in A268375.
 * https://oeis.org/A368403
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   sieve search; a(n) = n-th k such that k, k+1 and k+2 are all in
 *            A268375 (numbers whose prime exponents have pairwise disjoint
 *            binary representations, i.e. A001222(k) = A267116(k)). Runs may
 *            overlap
 * Range:     u8 n <= 21, u16 n <= 135, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

#define A368403_SEG 65536

static uint8_t  A368403_orv[A368403_SEG];   /* OR of exponents, bit 7 = bad */
static uint64_t A368403_prod[A368403_SEG];  /* product of sieved prime powers */

static uint32_t *A368403_pr = NULL;   /* odd primes up to A368403_prlim */
static size_t    A368403_npr = 0;
static uint64_t  A368403_prlim = 0;
static uint64_t *A368403_nm = NULL;   /* next multiplier m (p*m >= segment start) */
static uint32_t *A368403_rm = NULL;   /* m mod p */
static size_t    A368403_nact = 0;    /* number of active primes (prefix) */

static uint64_t  A368403_L = 1;       /* start of next segment */
static bool      A368403_g1 = false;  /* goodness of L-2 */
static bool      A368403_g2 = false;  /* goodness of L-1 */

static uint64_t *A368403_cache = NULL;
static size_t    A368403_len = 0, A368403_cap = 0;

static void A368403_build_primes(uint64_t lim)
{
    uint8_t *comp = (uint8_t *)calloc((size_t)lim + 1, 1);
    if (!comp) abort();
    size_t cnt = 0;
    for (uint64_t i = 3; i <= lim; i += 2) {
        if (!comp[i]) {
            ++cnt;
            for (uint64_t j = i * i; j <= lim; j += 2 * i) comp[j] = 1;
        }
    }
    uint32_t *np = (uint32_t *)malloc((cnt ? cnt : 1) * sizeof(uint32_t));
    if (!np) abort();
    size_t pos = 0;
    for (uint64_t i = 3; i <= lim; i += 2)
        if (!comp[i]) np[pos++] = (uint32_t)i;
    free(comp);

    uint64_t *nnm = (uint64_t *)realloc(A368403_nm, (cnt ? cnt : 1) * sizeof(uint64_t));
    if (!nnm) abort();
    A368403_nm = nnm;
    uint32_t *nrm = (uint32_t *)realloc(A368403_rm, (cnt ? cnt : 1) * sizeof(uint32_t));
    if (!nrm) abort();
    A368403_rm = nrm;

    free(A368403_pr);
    A368403_pr = np;
    A368403_npr = cnt;
    A368403_prlim = lim;
}

static void A368403_append(uint64_t v)
{
    if (A368403_len == A368403_cap) {
        size_t nc = A368403_cap ? A368403_cap * 2 : 1024;
        uint64_t *tmp = (uint64_t *)realloc(A368403_cache, nc * sizeof(uint64_t));
        if (!tmp) abort();
        A368403_cache = tmp;
        A368403_cap = nc;
    }
    A368403_cache[A368403_len++] = v;
}

static void A368403_segment(void)
{
    uint64_t L = A368403_L;
    uint64_t E = L + A368403_SEG;

    if (A368403_prlim == 0) A368403_build_primes(65536);
    while (A368403_prlim * A368403_prlim < E)
        A368403_build_primes(A368403_prlim * 2);

    /* activate primes with p*p < E (their squares are all >= L) */
    while (A368403_nact < A368403_npr) {
        uint64_t p = A368403_pr[A368403_nact];
        if (p * p >= E) break;
        uint64_t m = (L + p - 1) / p;
        A368403_nm[A368403_nact] = m;
        A368403_rm[A368403_nact] = (uint32_t)(m % p);
        ++A368403_nact;
    }

    /* factor 2 directly */
    for (size_t i = 0; i < A368403_SEG; ++i) {
        uint64_t v = L + i;
        unsigned e = 0;
        while (!(v & 1)) { v >>= 1; ++e; }
        A368403_orv[i] = (uint8_t)e;
        A368403_prod[i] = (uint64_t)1 << e;
    }

    /* odd primes */
    for (size_t k = 0; k < A368403_nact; ++k) {
        uint32_t p = A368403_pr[k];
        uint64_t m = A368403_nm[k];
        uint32_t r = A368403_rm[k];
        uint64_t v = m * p;
        for (; v < E; v += p, ++m) {
            size_t i = (size_t)(v - L);
            unsigned e = 1;
            uint64_t pe = p;
            if (r == 0) {
                uint64_t q = m / p;
                e = 2;
                pe = (uint64_t)p * p;
                while (q % p == 0) { q /= p; ++e; pe *= p; }
            }
            uint8_t o = A368403_orv[i];
            if (o & e) o |= 0x80;
            A368403_orv[i] = (uint8_t)(o | e);
            A368403_prod[i] *= pe;
            if (++r == p) r = 0;
        }
        A368403_nm[k] = m;
        A368403_rm[k] = r;
    }

    /* evaluate and detect runs of 3 */
    bool g1 = A368403_g1, g2 = A368403_g2;
    for (size_t i = 0; i < A368403_SEG; ++i) {
        uint64_t v = L + i;
        uint8_t o = A368403_orv[i];
        /* leftover cofactor (if any) is a single prime with exponent 1 */
        bool g = !(o & 0x80) && (A368403_prod[i] == v || !(o & 1));
        if (g1 && g2 && g) A368403_append(v - 2);
        g1 = g2;
        g2 = g;
    }
    A368403_g1 = g1;
    A368403_g2 = g2;
    A368403_L = E;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (A368403_len < (size_t)n)
        A368403_segment();
    return (seq_t)A368403_cache[n - 1];
}
