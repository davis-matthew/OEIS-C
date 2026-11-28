/*
 * A256864  Primes not occurring in A084721.
 * https://oeis.org/A256864
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime not of the form k + m_k, where m_k is the
 *            smallest unused m with m+k prime (A083569); computed by greedy
 *            search, doubling the prime bound until n such primes are found
 * Range:     u8 n <= 25, u16 n <= 43, u32 n <= 43, u64 n <= 43, u128 n <= 43,
 *            big any n
 * Validated: partial, pass, 43 terms through n = 43 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "../utils/is_prime_u64.h"

static uint64_t *A256864_miss = NULL;
static size_t A256864_cnt = 0;
static uint64_t A256864_P = 0;

static void A256864_build(uint64_t P)
{
    size_t cap = (size_t)(3 * P + 64);
    unsigned char *used = (unsigned char *)calloc(cap, 1);
    unsigned char *isin = (unsigned char *)calloc((size_t)P + 1, 1);
    uint64_t first = 1;
    uint64_t k, p;
    size_t c = 0;
    uint64_t *arr;
    if (!used || !isin) { free(used); free(isin); return; }
    for (k = 1; k < P; k++) {
        uint64_t m = first;
        for (;;) {
            if (m + 2 >= cap) {
                size_t nc = cap * 2;
                unsigned char *t = (unsigned char *)realloc(used, nc);
                if (!t) { free(used); free(isin); return; }
                memset(t + cap, 0, nc - cap);
                used = t;
                cap = nc;
            }
            if (!used[m] && is_prime_u64(m + k)) break;
            m++;
        }
        used[m] = 1;
        while (used[first]) first++;
        if (m + k <= P) isin[m + k] = 1;
    }
    arr = (uint64_t *)malloc(((size_t)P + 1) * sizeof(uint64_t));
    if (!arr) { free(used); free(isin); return; }
    for (p = 2; p <= P; p++)
        if (!isin[p] && is_prime_u64(p)) arr[c++] = p;
    free(used);
    free(isin);
    free(A256864_miss);
    A256864_miss = arr;
    A256864_cnt = c;
    A256864_P = P;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (A256864_P == 0) A256864_build(256);
    while ((idx_t)A256864_cnt < n) {
        uint64_t before = A256864_P;
        A256864_build(A256864_P * 2);
        if (A256864_P == before) return (seq_t)0;
    }
    return (seq_t)A256864_miss[n - 1];
}
