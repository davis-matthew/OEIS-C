/*
 * A103504  Integers that do not appear in A103502.
 * https://oeis.org/A103504
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search -- A103502(m) = floor(Sum_{p prime <= m} frac(m/p)) is
 *            computed incrementally for m = 1, 2, ... using f(m) = f(m-1) +
 *            Sum_{p prime <= m-1} 1/p - (omega(m) - [m prime]) in 96-bit
 *            fixed point with a segmented sieve for omega(m). A value v is
 *            reported as missing once every m in the last eight...
 * Range:     u8 n <= 1, u16 n <= 40, u32 n <= 3804, u64 n <= 3804,
 *            u128 n <= 3804, big any n
 * Validated: full, pass, 3804 terms through n = 3804 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef __int128 A103504_i128;

#define A103504_S 65536u

static uint32_t *A103504_pr = NULL;
static size_t A103504_npr = 0;

static uint8_t *A103504_hit = NULL;
static size_t A103504_hitcap = 0;

static uint64_t *A103504_cmin = NULL;
static size_t A103504_ncm = 0, A103504_cmcap = 0;

static uint64_t *A103504_miss = NULL;
static size_t A103504_nmiss = 0, A103504_misscap = 0;
static uint64_t A103504_scanned = 0; /* values < this already classified */

static A103504_i128 A103504_F = 0, A103504_P = 0;

static uint64_t A103504_prod[A103504_S];
static uint8_t A103504_cnt[A103504_S];
static uint8_t A103504_comp[A103504_S];

static void A103504_init_primes(void)
{
    uint32_t lim = 65536, i, j;
    uint8_t *c = (uint8_t *)calloc(lim + 1, 1);
    A103504_pr = (uint32_t *)malloc(7000 * sizeof(uint32_t));
    for (i = 2; i <= lim; i++) {
        if (!c[i]) {
            A103504_pr[A103504_npr++] = i;
            for (j = i * i; j <= lim; j += i) c[j] = 1;
        }
    }
    free(c);
}

static void A103504_mark(uint64_t v)
{
    if (v >= A103504_hitcap) {
        size_t nc = A103504_hitcap ? A103504_hitcap : 65536;
        while (nc <= v) nc *= 2;
        A103504_hit = (uint8_t *)realloc(A103504_hit, nc);
        memset(A103504_hit + A103504_hitcap, 0, nc - A103504_hitcap);
        A103504_hitcap = nc;
    }
    A103504_hit[v] = 1;
}

static void A103504_segment(void)
{
    uint64_t k = A103504_ncm;
    uint64_t L = k * A103504_S, hi = L + A103504_S - 1;
    const A103504_i128 SC = (A103504_i128)1 << 96;
    size_t t;
    uint64_t m, mn = UINT64_MAX;

    for (t = 0; t < A103504_S; t++) {
        A103504_prod[t] = 1;
        A103504_cnt[t] = 0;
        A103504_comp[t] = 0;
    }
    for (t = 0; t < A103504_npr; t++) {
        uint64_t p = A103504_pr[t];
        uint64_t j, pk;
        if (p * p > hi) break;
        j = ((L + p - 1) / p) * p;
        if (j < p) j = p;
        if (j == p) {
            A103504_cnt[j - L]++;
            A103504_prod[j - L] *= p;
            j += p;
        }
        for (; j <= hi; j += p) {
            size_t id = (size_t)(j - L);
            A103504_cnt[id]++;
            A103504_prod[id] *= p;
            A103504_comp[id] = 1;
        }
        pk = p * p;
        while (pk <= hi) {
            j = ((L + pk - 1) / pk) * pk;
            if (j < pk) j = pk;
            for (; j <= hi; j += pk) A103504_prod[j - L] *= p;
            if (pk > hi / p) break;
            pk *= p;
        }
    }

    if (L <= 1) {
        A103504_mark(0); /* f(1) = 0 */
        mn = 0;
    }
    for (m = (L < 2 ? 2 : L); m <= hi; m++) {
        size_t id = (size_t)(m - L);
        int om = A103504_cnt[id] + (A103504_prod[id] < m ? 1 : 0);
        int isp = A103504_comp[id] ? 0 : 1;
        uint64_t v;
        A103504_F += A103504_P - (A103504_i128)(om - isp) * SC;
        if (isp) A103504_P += SC / (A103504_i128)m;
        v = A103504_F < 0 ? 0 : (uint64_t)(A103504_F >> 96);
        A103504_mark(v);
        if (v < mn) mn = v;
    }

    if (A103504_ncm == A103504_cmcap) {
        A103504_cmcap = A103504_cmcap ? A103504_cmcap * 2 : 1024;
        A103504_cmin = (uint64_t *)realloc(A103504_cmin, A103504_cmcap * sizeof(uint64_t));
    }
    A103504_cmin[A103504_ncm++] = mn;

    /* certify values below the minimum over the last eighth of the range */
    {
        uint64_t cur = hi;
        uint64_t lo = cur - cur / 8;
        uint64_t j0 = (lo + A103504_S - 1) / A103504_S;
        uint64_t j, T = UINT64_MAX, v;
        if (j0 > k) j0 = k;
        for (j = j0; j <= k; j++)
            if (A103504_cmin[j] < T) T = A103504_cmin[j];
        for (v = A103504_scanned; v < T; v++) {
            if (v >= A103504_hitcap || !A103504_hit[v]) {
                if (A103504_nmiss == A103504_misscap) {
                    A103504_misscap = A103504_misscap ? A103504_misscap * 2 : 1024;
                    A103504_miss = (uint64_t *)realloc(A103504_miss,
                                       A103504_misscap * sizeof(uint64_t));
                }
                A103504_miss[A103504_nmiss++] = v;
            }
        }
        if (T > A103504_scanned) A103504_scanned = T;
    }
}

seq_t a(idx_t n)
{
    if (A103504_pr == NULL) A103504_init_primes();
    while ((uint64_t)A103504_nmiss < (uint64_t)n)
        A103504_segment();
    return (seq_t)A103504_miss[n - 1];
}
