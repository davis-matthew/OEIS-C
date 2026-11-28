/*
 * A164923  Those positive integers that do not occur as a sum of any two
 *          distinct terms of sequence A164921.
 * https://oeis.org/A164923
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th positive integer that is not a sum of two distinct
 *            terms of A164921 (search/sieve: generate A164921 up to a bound,
 *            mark pairwise sums, take the complement)
 * Range:     u8 n <= 60, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

static unsigned long long *A164923_comp = NULL;
static size_t A164923_cnt = 0;

static void A164923_build(unsigned long long L)
{
    size_t M = (size_t)(2 * L + 2);
    unsigned int *spf = (unsigned int *)malloc(M * sizeof(unsigned int));
    unsigned char *badp = (unsigned char *)calloc(M, 1);
    unsigned char *issum = (unsigned char *)calloc((size_t)L + 2, 1);
    unsigned long long *t = (unsigned long long *)malloc(sizeof(unsigned long long) * ((size_t)L + 2));
    size_t nt = 0, i, j;
    for (i = 0; i < M; ++i) spf[i] = (unsigned int)i;
    for (i = 2; i * i < M; ++i)
        if (spf[i] == i)
            for (j = i * i; j < M; j += i)
                if (spf[j] == j) spf[j] = (unsigned int)i;
    t[nt++] = 0;
    t[nt++] = 1;
    issum[1] = 1;
    {
        unsigned long long cand = 2;
        while (cand <= L) {
            size_t v = (size_t)cand;
            bool ok = true;
            while (v > 1) {
                unsigned int p = spf[v];
                if (badp[p]) { ok = false; break; }
                while (v % p == 0) v /= p;
            }
            if (ok) {
                for (i = 0; i < nt; ++i) {
                    unsigned long long s = cand + t[i];
                    size_t w = (size_t)s;
                    if (s <= L) issum[s] = 1;
                    while (w > 1) {
                        unsigned int p = spf[w];
                        badp[p] = 1;
                        while (w % p == 0) w /= p;
                    }
                }
                t[nt++] = cand;
            }
            ++cand;
        }
    }
    free(A164923_comp);
    A164923_comp = (unsigned long long *)malloc(sizeof(unsigned long long) * ((size_t)L + 1));
    A164923_cnt = 0;
    for (i = 1; i <= (size_t)L; ++i)
        if (!issum[i]) A164923_comp[A164923_cnt++] = i;
    free(spf); free(badp); free(issum); free(t);
}

seq_t a(idx_t n)
{
    static unsigned long long L = 0;
    if (n == 0) return 0;
    while (A164923_cnt < (size_t)n) {
        L = (L == 0) ? (unsigned long long)(4 * n + 100) : L * 2;
        A164923_build(L);
    }
    return (seq_t)A164923_comp[n - 1];
}
