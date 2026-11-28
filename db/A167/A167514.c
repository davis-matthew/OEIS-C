/*
 * A167514  Index of prime(n) in A007510 or in A001097.
 * https://oeis.org/A167514
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index of prime(n) in A007510 (isolated primes) if
 *            prime(n) is isolated, else in A001097 (twin primes); computed by
 *            a sieve of Eratosthenes with running counts
 * Range:     u8 n <= 75, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *a167514_res = NULL;
static uint64_t a167514_cnt = 0;
static uint64_t a167514_limit = 0;

static void a167514_build(uint64_t limit) {
    uint64_t sz = limit + 3;
    unsigned char *comp = (unsigned char *)calloc((size_t)sz, 1);
    uint64_t i, j, c = 0, s1 = 0, s2 = 0;
    uint64_t *r;
    if (!comp) return;
    comp[0] = 1;
    comp[1] = 1;
    for (i = 2; i * i < sz; i++)
        if (!comp[i])
            for (j = i * i; j < sz; j += i) comp[j] = 1;
    for (i = 2; i <= limit; i++)
        if (!comp[i]) c++;
    r = (uint64_t *)malloc((size_t)(c + 1) * sizeof(uint64_t));
    if (!r) { free(comp); return; }
    c = 0;
    for (i = 2; i <= limit; i++) {
        if (comp[i]) continue;
        if (!comp[i + 2] || (i >= 2 && !comp[i - 2]))
            r[c++] = ++s2;
        else
            r[c++] = ++s1;
    }
    free(comp);
    free(a167514_res);
    a167514_res = r;
    a167514_cnt = c;
    a167514_limit = limit;
}

seq_t a(idx_t n) {
    if (n < 1) return (seq_t)0;
    uint64_t limit = a167514_limit ? a167514_limit : 1024;
    while ((uint64_t)n > a167514_cnt) {
        if (limit > a167514_limit) {
            a167514_build(limit);
            if (limit > a167514_limit) return (seq_t)0;
        }
        if ((uint64_t)n <= a167514_cnt) break;
        limit *= 2;
    }
    return (seq_t)a167514_res[n - 1];
}
