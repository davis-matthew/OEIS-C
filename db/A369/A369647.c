/*
 * A369647  Nonzero numbers k in A341518 for which A051903(k) attains novel
 *          values.
 * https://oeis.org/A369647
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, hard, more
 * Formula:   search. a(n) is the n-th k >= 1 that is in A341518 (the
 *            primorial-base digits of the arithmetic derivative k' are all 0
 *            or 1) and whose A051903(k) (largest exponent in its prime
 *            factorization) has not appeared for any smaller such k. Phase 1
 *            checks every k up to 4*10^6 using a smallest-prime-fact...
 * Range:     u8 n <= 5, u16 n <= 6, u32 n <= 9, u64 n <= 9, u128 n <= 9,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 9 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

static const uint64_t A369647_pbase[18] =
    {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61};

static uint16_t *A369647_spf = NULL;   /* 0 => prime (for index >= 2) */
static uint64_t A369647_spf_lim = 0;

static uint64_t A369647_terms[64];
static int A369647_nterms = 0;
static uint64_t A369647_mask = 0;      /* bit e set => max exponent e attained */
static uint64_t A369647_B = 0;         /* all k <= B processed */

static void A369647_build_spf(uint64_t lim)
{
    if (lim <= A369647_spf_lim) return;
    free(A369647_spf);
    A369647_spf = (uint16_t *)calloc((size_t)lim + 1, sizeof(uint16_t));
    for (uint64_t i = 2; i * i <= lim; ++i) {
        if (A369647_spf[i] == 0) {
            for (uint64_t j = i * i; j <= lim; j += i)
                if (A369647_spf[j] == 0) A369647_spf[j] = (uint16_t)i;
        }
    }
    A369647_spf_lim = lim;
}

static int A369647_factor(uint64_t m, uint64_t *pr, int *ex)
{
    int c = 0;
    while (m > 1) {
        uint64_t q = A369647_spf[m] ? A369647_spf[m] : m;
        int e = 0;
        while (m % q == 0) { m /= q; ++e; }
        pr[c] = q; ex[c] = e; ++c;
    }
    return c;
}

/* k in A341518 ? */
static bool A369647_valid(uint64_t k, const uint64_t *pr, const int *ex, int c)
{
    uint64_t d = 0;
    for (int i = 0; i < c; ++i) d += (k / pr[i]) * (uint64_t)ex[i];
    int j = 0;
    while (d != 0) {
        uint64_t p = A369647_pbase[j++];
        if (d % p > 1) return false;
        d /= p;
    }
    return true;
}

static int A369647_maxexp(const int *ex, int c)
{
    int m = 0;
    for (int i = 0; i < c; ++i) if (ex[i] > m) m = ex[i];
    return m;
}

static void A369647_record(uint64_t k, int e)
{
    if (A369647_nterms < 64) A369647_terms[A369647_nterms++] = k;
    if (e < 64) A369647_mask |= (uint64_t)1 << e;
}

static bool A369647_seen(int e)
{
    return e < 64 && ((A369647_mask >> e) & 1);
}

static int A369647_cmp(const void *x, const void *y)
{
    const uint64_t *a = (const uint64_t *)x, *b = (const uint64_t *)y;
    return (a[0] > b[0]) - (a[0] < b[0]);
}

static bool A369647_isprime_small(uint64_t p)
{
    if (p < 2) return false;
    for (uint64_t d = 2; d * d <= p; ++d) if (p % d == 0) return false;
    return true;
}

static void A369647_phase1(void)
{
    const uint64_t lim = 4000000ULL;
    A369647_build_spf(lim);
    uint64_t pr[32]; int ex[32];
    for (uint64_t k = 1; k <= lim; ++k) {
        int c = A369647_factor(k, pr, ex);
        int e = A369647_maxexp(ex, c);
        if (A369647_seen(e)) continue;
        if (A369647_valid(k, pr, ex, c)) A369647_record(k, e);
    }
    A369647_B = lim;
}

static void A369647_phase2_round(void)
{
    uint64_t B = A369647_B, N = B * 2;
    int E = 0;
    while (A369647_seen(E)) ++E;
    uint64_t twoE = (uint64_t)1 << E;
    A369647_build_spf(N / twoE + 1);

    size_t cap = 1024, cnt = 0;
    uint64_t *found = (uint64_t *)malloc(cap * 2 * sizeof(uint64_t));
    uint64_t pr[32]; int ex[32];

    for (uint64_t p = 2;; ++p) {
        if (!A369647_isprime_small(p)) continue;
        uint64_t pe = 1; bool over = false;
        for (int i = 0; i < E; ++i) {
            if (pe > N / p) { over = true; break; }
            pe *= p;
        }
        if (over || pe > N) break;
        for (uint64_t m = B / pe + 1; m <= N / pe; ++m) {
            uint64_t k = pe * m;
            int c = A369647_factor(m, pr, ex);
            int i;
            for (i = 0; i < c; ++i) if (pr[i] == p) { ex[i] += E; break; }
            if (i == c) { pr[c] = p; ex[c] = E; ++c; }
            /* dedupe: p must be the smallest prime with exponent >= E */
            uint64_t smallest = 0;
            for (i = 0; i < c; ++i)
                if (ex[i] >= E && (smallest == 0 || pr[i] < smallest)) smallest = pr[i];
            if (smallest != p) continue;
            int e = A369647_maxexp(ex, c);
            if (A369647_seen(e)) continue;
            if (!A369647_valid(k, pr, ex, c)) continue;
            if (cnt == cap) {
                cap *= 2;
                found = (uint64_t *)realloc(found, cap * 2 * sizeof(uint64_t));
            }
            found[2 * cnt] = k; found[2 * cnt + 1] = (uint64_t)e; ++cnt;
        }
    }
    qsort(found, cnt, 2 * sizeof(uint64_t), A369647_cmp);
    for (size_t i = 0; i < cnt; ++i) {
        int e = (int)found[2 * i + 1];
        if (!A369647_seen(e)) A369647_record(found[2 * i], e);
    }
    free(found);
    A369647_B = N;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (A369647_B == 0) A369647_phase1();
    while ((idx_t)A369647_nterms < n) A369647_phase2_round();
    return (seq_t)A369647_terms[n - 1];
}
