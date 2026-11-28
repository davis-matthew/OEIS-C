/*
 * A164294  Primes prime(k) such that all integers in
 *          [(prime(k-1)+1)/2,(prime(k)-1)/2] are composite, excluding those
 *          primes in A080359.
 * https://oeis.org/A164294
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A164333 \ A080359; computed by a sieve with prime counts,
 *            doubling the limit until n terms are found
 * Range:     u8 n <= 4, u16 n <= 739, u32 n <= 1106, u64 n <= 1106,
 *            u128 n <= 1106, big any n
 * Validated: full, pass, 1106 terms through n = 1106 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *t_terms = NULL;
static size_t t_cnt = 0;

static void t_build(uint64_t L)
{
    uint64_t i, j;
    unsigned char *comp = (unsigned char *)calloc((size_t)L + 2, 1);
    uint32_t *pi = (uint32_t *)malloc(((size_t)L + 2) * sizeof(uint32_t));
    uint64_t *first;
    uint64_t *out;
    size_t cnt = 0;
    uint64_t prev = 2;
    if (!comp || !pi) { free(comp); free(pi); return; }
    comp[0] = comp[1] = 1;
    for (i = 2; i * i <= L; i++)
        if (!comp[i])
            for (j = i * i; j <= L; j += i)
                comp[j] = 1;
    pi[0] = 0;
    for (i = 1; i <= L; i++)
        pi[i] = pi[i - 1] + (comp[i] ? 0 : 1);
    first = (uint64_t *)calloc((size_t)pi[L] + 2, sizeof(uint64_t));
    out = (uint64_t *)malloc(((size_t)pi[L] + 2) * sizeof(uint64_t));
    if (!first || !out) { free(comp); free(pi); free(first); free(out); return; }
    for (i = 1; i <= L; i++) {
        uint32_t d = pi[i] - pi[i / 2];
        if (first[d] == 0)
            first[d] = i;
    }
    for (i = 3; i <= L; i++) {
        if (comp[i]) continue;
        if (i >= 5) {
            uint64_t lo = (prev + 1) / 2, hi = (i - 1) / 2;
            bool noprime = (pi[hi] - pi[lo - 1]) == 0;
            uint32_t d = pi[i] - pi[i / 2];
            if (noprime && first[d] != i)
                out[cnt++] = i;
        }
        prev = i;
    }
    free(comp); free(pi); free(first);
    free(t_terms);
    t_terms = out;
    t_cnt = cnt;
}

seq_t a(idx_t n)
{
    static uint64_t limit = 0;
    if (n == 0) return 0;
    while (t_cnt < (size_t)n) {
        limit = limit ? limit * 2 : (1u << 16);
        t_build(limit);
        if (limit > ((uint64_t)1 << 34)) break;
    }
    if (t_cnt < (size_t)n) return 0;
    return (seq_t)t_terms[n - 1];
}
