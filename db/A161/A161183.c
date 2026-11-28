/*
 * A161183  Terms which occur at least twice in A161182.
 * https://oeis.org/A161183
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th smallest value v occurring at least twice in
 *            A161182, where A161182(m) = (2m-1) - (pi(m^2) - pi((m-1)^2));
 *            computed by a segmented sieve, counting values < N (all later m
 *            have A161182(m) >= m-1, so those counts are final)
 * Range:     u8 n <= 19, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *g_terms = NULL;
static size_t g_cnt = 0;

static void A161183_build(uint64_t N) {
    uint32_t *cnt = (uint32_t *)calloc((size_t)N + 1, sizeof(uint32_t));
    unsigned char *comp = (unsigned char *)calloc((size_t)N + 2, 1);
    uint64_t *pr = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)N + 2));
    unsigned char *seg = (unsigned char *)malloc((size_t)(2 * N + 2));
    size_t np = 0;
    uint64_t i, j, m;
    for (i = 2; i <= N; i++) {
        if (!comp[i]) {
            pr[np++] = i;
            for (j = i * i; j <= N; j += i) comp[j] = 1;
        }
    }
    for (m = 1; m <= N; m++) {
        uint64_t lo = (m - 1) * (m - 1) + 1, hi = m * m;
        size_t len = (size_t)(hi - lo + 1), k;
        uint64_t primes = 0, x;
        memset(seg, 0, len);
        for (k = 0; k < np && pr[k] <= m; k++) {
            uint64_t p = pr[k];
            uint64_t s = ((lo + p - 1) / p) * p;
            if (s < p * p) s = p * p;
            for (x = s; x <= hi; x += p) seg[x - lo] = 1;
        }
        for (x = lo; x <= hi; x++)
            if (x >= 2 && !seg[x - lo]) primes++;
        {
            uint64_t v = (2 * m - 1) - primes;
            if (v <= N) cnt[v]++;
        }
    }
    free(g_terms);
    g_terms = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)N + 1));
    g_cnt = 0;
    for (i = 0; i < N; i++)
        if (cnt[i] >= 2) g_terms[g_cnt++] = i;
    free(cnt); free(comp); free(pr); free(seg);
}

seq_t a(idx_t n) {
    static uint64_t N = 0;
    if (n == 0) return 0;
    if (N == 0) { N = 256; A161183_build(N); }
    while ((uint64_t)n > g_cnt && N < ((uint64_t)1 << 24)) {
        N *= 2;
        A161183_build(N);
    }
    if ((uint64_t)n > g_cnt) return 0;
    return (seq_t)g_terms[n - 1];
}
