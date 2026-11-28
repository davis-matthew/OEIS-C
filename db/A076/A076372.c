/*
 * A076372  Numbers arising once in A076370, the "Primorial-Cut-Sequence",
 *          i.e., subscripts k where A076371(k) = 1.
 * https://oeis.org/A076372
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A076371(m) = 1, where A076371(m) = g(m)
 *            - g(m-1), g(0) = 0, g(m) = #{k >= 0 : prime#(k) < prime#(m)^2};
 *            computed by a sieve with cumulative logs and a two-pointer scan
 * Range:     u8 n <= 51, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <math.h>
#include <stddef.h>

static double *A076372_L = NULL;      /* L[k] = log(primorial(k)) */
static size_t A076372_cnt = 0;
static size_t A076372_limit = 0;

static size_t *A076372_terms = NULL;
static size_t A076372_nt = 0, A076372_cap = 0;
static size_t A076372_m = 0;          /* last m processed */
static size_t A076372_p = 0;          /* g(A076372_m) */

static void A076372_rebuild(size_t limit)
{
    char *s = (char *)malloc(limit + 1);
    if (!s) exit(EXIT_FAILURE);
    for (size_t i = 0; i <= limit; ++i) s[i] = 1;
    s[0] = 0;
    if (limit >= 1) s[1] = 0;
    for (size_t i = 2; i * i <= limit; ++i)
        if (s[i])
            for (size_t j = i * i; j <= limit; j += i) s[j] = 0;
    size_t c = 0;
    for (size_t i = 2; i <= limit; ++i) if (s[i]) ++c;
    double *nl = (double *)realloc(A076372_L, (c + 1) * sizeof(double));
    if (!nl) exit(EXIT_FAILURE);
    A076372_L = nl;
    nl[0] = 0.0;
    size_t k = 0;
    for (size_t i = 2; i <= limit; ++i)
        if (s[i]) { nl[k + 1] = nl[k] + log((double)i); ++k; }
    A076372_cnt = c + 1;
    A076372_limit = limit;
    free(s);
}

static void A076372_extend(void)
{
    size_t m = A076372_m + 1;
    if (A076372_limit == 0) A076372_rebuild(1024);
    for (;;) {
        if (A076372_cnt > m && A076372_L[A076372_cnt - 1] > 2.0 * A076372_L[m]) break;
        A076372_rebuild(A076372_limit * 2);
    }
    double target = 2.0 * A076372_L[m];
    size_t p = A076372_p;
    while (A076372_L[p] <= target) ++p;
    if (p - A076372_p == 1) {
        if (A076372_nt == A076372_cap) {
            size_t nc = A076372_cap ? A076372_cap * 2 : 256;
            size_t *t = (size_t *)realloc(A076372_terms, nc * sizeof(size_t));
            if (!t) exit(EXIT_FAILURE);
            A076372_terms = t;
            A076372_cap = nc;
        }
        A076372_terms[A076372_nt++] = m;
    }
    A076372_p = p;
    A076372_m = m;
}

seq_t a(idx_t n)
{
    size_t idx = (size_t)n;
    while (A076372_nt < idx) A076372_extend();
    return (seq_t)A076372_terms[idx - 1];
}
