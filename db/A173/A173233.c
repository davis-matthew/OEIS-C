/*
 * A173233  Numbers k such that k and k+3 are in A002822.
 * https://oeis.org/A173233
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search/sieve: a(n) = n-th k such that k and k+3 are both in
 *            A002822 (6m-1, 6m+1 twin primes for m = k, k+3)
 * Range:     u8 n <= 8, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *A173233_terms = NULL;
static uint64_t A173233_count = 0;
static uint64_t A173233_limit = 0;

static void A173233_build(uint64_t mmax) {
    uint64_t N = 6 * mmax + 2;
    unsigned char *comp = (unsigned char *)malloc((size_t)N + 1);
    uint64_t i, j, k;
    uint64_t cnt = 0, cap = 1024;
    uint64_t *t = (uint64_t *)malloc((size_t)cap * sizeof(uint64_t));
    memset(comp, 0, (size_t)N + 1);
    comp[0] = 1;
    comp[1] = 1;
    for (i = 2; i * i <= N; i++)
        if (!comp[i])
            for (j = i * i; j <= N; j += i)
                comp[j] = 1;
    for (k = 1; k + 3 <= mmax; k++) {
        if (!comp[6 * k - 1] && !comp[6 * k + 1] &&
            !comp[6 * (k + 3) - 1] && !comp[6 * (k + 3) + 1]) {
            if (cnt == cap) {
                cap *= 2;
                t = (uint64_t *)realloc(t, (size_t)cap * sizeof(uint64_t));
            }
            t[cnt++] = k;
        }
    }
    free(comp);
    free(A173233_terms);
    A173233_terms = t;
    A173233_count = cnt;
    A173233_limit = mmax;
}

seq_t a(idx_t n) {
    uint64_t lim = A173233_limit ? A173233_limit : 4096;
    while (A173233_count < (uint64_t)n) {
        if (A173233_limit) lim *= 2;
        A173233_build(lim);
    }
    return (seq_t)A173233_terms[n - 1];
}
