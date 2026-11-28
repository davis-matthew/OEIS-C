/*
 * A174009  Indices of the primes appearing in A174008.
 * https://oeis.org/A174009
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = pi(b) for the n-th b of the form prime(m) + (m==1 ? 0 :
 *            2m), i.e. the n-th prime in A174008, found by sieve
 * Range:     u8 n <= 61, u16 n <= 9129, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static uint32_t *A174009_terms = NULL;
static uint64_t A174009_cnt = 0;

static void A174009_build(uint64_t L)
{
    char *sv = (char *)malloc(L + 1);
    uint32_t *pi = (uint32_t *)malloc((L + 1) * sizeof(uint32_t));
    uint32_t *pr = (uint32_t *)malloc((L + 2) * sizeof(uint32_t));
    uint64_t i, j, np = 0, cap = 0, m;
    if (!sv || !pi || !pr) abort();
    memset(sv, 1, L + 1);
    sv[0] = 0;
    if (L >= 1) sv[1] = 0;
    for (i = 2; i * i <= L; i++)
        if (sv[i])
            for (j = i * i; j <= L; j += i) sv[j] = 0;
    pi[0] = 0;
    for (i = 1; i <= L; i++) {
        pi[i] = pi[i - 1] + (sv[i] ? 1 : 0);
        if (sv[i]) pr[np++] = (uint32_t)i;
    }
    free(A174009_terms);
    A174009_terms = (uint32_t *)malloc((np + 1) * sizeof(uint32_t));
    if (!A174009_terms) abort();
    A174009_cnt = 0;
    (void)cap;
    for (m = 1; m <= np; m++) {
        uint64_t b = (uint64_t)pr[m - 1] + (m == 1 ? 0 : 2 * m);
        if (b > L) break;
        if (sv[b]) A174009_terms[A174009_cnt++] = pi[b];
    }
    free(sv);
    free(pi);
    free(pr);
}

seq_t a(idx_t n)
{
    static uint64_t L = 0;
    if (n < 1) return 0;
    while (A174009_cnt < (uint64_t)n) {
        L = (L == 0) ? 4096 : L * 2;
        A174009_build(L);
    }
    return (seq_t)A174009_terms[n - 1];
}
