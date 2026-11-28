/*
 * A146764  Primes not in A075255.
 * https://oeis.org/A146764
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th prime p such that p != m - A001414(m) for every m
 *            (A075255(m)=m-sopfr(m)); computed by a sieve, using m <= 2(p+2)
 *            for composite m
 * Range:     u8 n <= 8, u16 n <= 2169, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *A146764_terms = 0;
static size_t A146764_cnt = 0;

static void A146764_build(uint64_t L)
{
    uint64_t M = 2 * L + 4;
    uint32_t *spf = (uint32_t *)calloc(M + 1, sizeof(uint32_t));
    uint32_t *sop = (uint32_t *)calloc(M + 1, sizeof(uint32_t));
    unsigned char *mark = (unsigned char *)calloc(L + 1, 1);
    uint64_t i, j;
    for (i = 2; i <= M; i++) {
        if (spf[i] == 0) {
            for (j = i; j <= M; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    mark[0] = 1;
    if (L >= 1) mark[1] = 1; /* m = 1 gives 1 */
    for (i = 2; i <= M; i++) {
        sop[i] = spf[i] + sop[i / spf[i]];
        uint64_t v = i - sop[i];
        if (v <= L) mark[v] = 1;
    }
    free(A146764_terms);
    A146764_terms = (uint64_t *)malloc((L + 1) * sizeof(uint64_t));
    A146764_cnt = 0;
    for (i = 2; i <= L; i++) {
        if (spf[i] == i && !mark[i])
            A146764_terms[A146764_cnt++] = i;
    }
    free(spf);
    free(sop);
    free(mark);
}

seq_t a(idx_t n)
{
    static uint64_t curL = 0;
    if (curL == 0 || (uint64_t)n > A146764_cnt) {
        uint64_t L = curL ? curL : 4096;
        do {
            L *= 2;
            A146764_build(L);
            curL = L;
        } while ((uint64_t)n > A146764_cnt);
    }
    return (seq_t)A146764_terms[n - 1];
}
