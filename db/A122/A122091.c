/*
 * A122091  Numbers appearing in A122072 at least twice.
 * https://oeis.org/A122091
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search/sieve -- a(n) is the n-th prime p whose next prime q has
 *            at least two multiples of 10 in (p,q), i.e. floor((q-1)/10) -
 *            floor(p/10) >= 2
 * Range:     u8 n <= 1, u16 n <= 1465, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t *A122091_terms = NULL;
static size_t A122091_cnt = 0;
static uint64_t A122091_limit = 0;

static void A122091_build(uint64_t L)
{
    unsigned char *comp = (unsigned char *)calloc((size_t)(L + 1), 1);
    if (!comp) return;
    for (uint64_t i = 2; i * i <= L; ++i)
        if (!comp[i])
            for (uint64_t m = i * i; m <= L; m += i) comp[m] = 1;

    size_t cap = 1024, cnt = 0;
    uint64_t *arr = (uint64_t *)malloc(cap * sizeof(uint64_t));
    if (!arr) { free(comp); return; }

    uint64_t prev = 0;
    for (uint64_t i = 2; i <= L; ++i) {
        if (comp[i]) continue;
        if (prev && (i - 1) / 10 >= prev / 10 + 2) {
            if (cnt == cap) {
                cap *= 2;
                uint64_t *t = (uint64_t *)realloc(arr, cap * sizeof(uint64_t));
                if (!t) { free(arr); free(comp); return; }
                arr = t;
            }
            arr[cnt++] = prev;
        }
        prev = i;
    }
    free(comp);
    free(A122091_terms);
    A122091_terms = arr;
    A122091_cnt = cnt;
    A122091_limit = L;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    uint64_t L = A122091_limit ? A122091_limit : 4096;
    while (A122091_cnt < (size_t)n) {
        if (A122091_limit) L = A122091_limit * 2;
        size_t before = A122091_cnt;
        A122091_build(L);
        if (A122091_limit != L && A122091_cnt == before) return (seq_t)0;
    }
    return (seq_t)A122091_terms[n - 1];
}
