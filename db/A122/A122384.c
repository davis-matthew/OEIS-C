/*
 * A122384  Numbers appearing in A122072 at least three times.
 * https://oeis.org/A122384
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime p such that floor(q/10) - floor(p/10) >= 3,
 *            where q is the next prime after p (p is A122072(m) for at least
 *            3 values of m); found by sieve
 * Range:     u8 none, u16 n <= 400, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *A122384_terms = NULL;
static size_t A122384_cnt = 0;

static void A122384_build(uint64_t limit)
{
    unsigned char *comp = (unsigned char *)calloc((size_t)(limit + 1), 1);
    if (!comp) return;
    for (uint64_t i = 2; i * i <= limit; ++i)
        if (!comp[i])
            for (uint64_t j = i * i; j <= limit; j += i) comp[j] = 1;
    size_t cap = 1024, cnt = 0;
    uint64_t *arr = (uint64_t *)malloc(cap * sizeof(uint64_t));
    if (!arr) { free(comp); return; }
    uint64_t p = 0;
    for (uint64_t q = 2; q <= limit; ++q) {
        if (comp[q]) continue;
        if (p && q / 10 - p / 10 >= 3) {
            if (cnt == cap) {
                cap *= 2;
                uint64_t *t = (uint64_t *)realloc(arr, cap * sizeof(uint64_t));
                if (!t) { free(arr); free(comp); return; }
                arr = t;
            }
            arr[cnt++] = p;
        }
        p = q;
    }
    free(comp);
    free(A122384_terms);
    A122384_terms = arr;
    A122384_cnt = cnt;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    uint64_t limit = 4096;
    if (A122384_cnt < (size_t)n) {
        for (;;) {
            A122384_build(limit);
            if (A122384_cnt >= (size_t)n || !A122384_terms) break;
            limit *= 2;
        }
    }
    if (A122384_cnt < (size_t)n) return (seq_t)0;
    return (seq_t)A122384_terms[n - 1];
}
