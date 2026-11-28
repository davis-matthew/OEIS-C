/*
 * A245722  Row products of table A244365.
 * https://oeis.org/A245722
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Product of primes p with prime(n) < p <=
 *            floor(prime(n)^(1+1/n)); computed by a sieve
 * Range:     u8 n <= 5, u16 n <= 11, u32 n <= 24, u64 n <= 106, u128 n <= 708,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include "../utils/mem.h"

static uint64_t *A245722_pr = NULL;
static size_t A245722_cnt = 0;
static uint64_t A245722_lim = 0;

static void A245722_ensure(uint64_t need)
{
    uint64_t lim, i, j;
    unsigned char *comp;
    size_t c;
    uint64_t *pr;
    if (need <= A245722_lim && A245722_pr) return;
    lim = A245722_lim < 1024 ? 1024 : A245722_lim;
    while (lim < need) lim *= 2;
    comp = (unsigned char *)calloc((size_t)lim + 1, 1);
    if (!comp) abort();
    for (i = 2; i * i <= lim; i++)
        if (!comp[i])
            for (j = i * i; j <= lim; j += i) comp[j] = 1;
    c = 0;
    for (i = 2; i <= lim; i++) if (!comp[i]) c++;
    pr = (uint64_t *)malloc(c * sizeof(uint64_t));
    if (!pr) abort();
    c = 0;
    for (i = 2; i <= lim; i++) if (!comp[i]) pr[c++] = i;
    free(comp);
    free(A245722_pr);
    A245722_pr = pr;
    A245722_cnt = c;
    A245722_lim = lim;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (A245722_cnt < (size_t)n || A245722_pr == NULL)
        A245722_ensure(A245722_lim * 2 + 1024);

    uint64_t p = A245722_pr[n - 1];
    long double expo = 1.0L + 1.0L / (long double)n;
    long double val = powl((long double)p, expo);
    uint64_t bound = (uint64_t)floorl(val + 1e-12L);
    A245722_ensure(bound);

    seq_t res = (seq_t)1;
    for (size_t i = (size_t)n; i < A245722_cnt && A245722_pr[i] <= bound; i++)
        res *= (seq_t)A245722_pr[i];
    return res;
}
