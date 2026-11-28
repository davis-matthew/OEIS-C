/*
 * A267087  a(n) = ceiling(A007504(n)/n) + floor(A007504(n)/n).
 * https://oeis.org/A267087
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = ceiling(A007504(n)/n) + floor(A007504(n)/n), A007504(n) =
 *            Sum_{k=1..n} prime(k) (sieve of Eratosthenes)
 * Range:     u8 n <= 13, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static uint64_t *A267087_pr = NULL;
static uint64_t A267087_cnt = 0;
static uint64_t A267087_lim = 0;

static void A267087_sieve(uint64_t limit) {
    unsigned char *comp = (unsigned char *)malloc((size_t)(limit + 1));
    uint64_t i, j, c = 0;
    memset(comp, 0, (size_t)(limit + 1));
    for (i = 2; i * i <= limit; i++)
        if (!comp[i])
            for (j = i * i; j <= limit; j += i) comp[j] = 1;
    for (i = 2; i <= limit; i++) if (!comp[i]) c++;
    free(A267087_pr);
    A267087_pr = (uint64_t *)malloc((size_t)(c ? c : 1) * sizeof(uint64_t));
    c = 0;
    for (i = 2; i <= limit; i++) if (!comp[i]) A267087_pr[c++] = i;
    free(comp);
    A267087_cnt = c;
    A267087_lim = limit;
}

seq_t a(idx_t n) {
    seq_t s = 0, q, r;
    uint64_t k;
    if (n == 0) return 0;
    while (A267087_cnt < (uint64_t)n)
        A267087_sieve(A267087_lim ? A267087_lim * 2 : 1024);
    for (k = 0; k < (uint64_t)n; k++) s += (seq_t)A267087_pr[k];
    q = s / (seq_t)n;
    r = s % (seq_t)n;
    if (r == 0) return q + q;
    return q + q + 1;
}
