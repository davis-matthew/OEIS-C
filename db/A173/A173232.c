/*
 * A173232  Numbers k such that k and k+2 are both members of A002822.
 * https://oeis.org/A173232
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search/sieve: a(n) = n-th k such that k and k+2 are both m with
 *            6m-1, 6m+1 twin primes (A002822)
 * Range:     u8 n <= 14, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *a173232_terms = NULL;
static uint64_t a173232_count = 0;
static uint64_t a173232_limit = 0;

static void a173232_build(uint64_t kmax) {
    uint64_t M = kmax + 2;
    uint64_t N = 6 * M + 2;
    unsigned char *comp = (unsigned char *)malloc((size_t)N + 1);
    unsigned char *tw = (unsigned char *)malloc((size_t)M + 1);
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
    tw[0] = 0;
    for (i = 1; i <= M; i++)
        tw[i] = (!comp[6 * i - 1] && !comp[6 * i + 1]) ? 1 : 0;
    for (k = 1; k <= kmax; k++) {
        if (tw[k] && tw[k + 2]) {
            if (cnt == cap) {
                cap *= 2;
                t = (uint64_t *)realloc(t, (size_t)cap * sizeof(uint64_t));
            }
            t[cnt++] = k;
        }
    }
    free(comp);
    free(tw);
    free(a173232_terms);
    a173232_terms = t;
    a173232_count = cnt;
    a173232_limit = kmax;
}

seq_t a(idx_t n) {
    uint64_t lim = a173232_limit ? a173232_limit : 4096;
    while (a173232_count < (uint64_t)n) {
        if (a173232_limit) lim *= 2;
        a173232_build(lim);
    }
    return (seq_t)a173232_terms[n - 1];
}
