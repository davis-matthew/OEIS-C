/*
 * A137662  Self-inverse permutation of the natural numbers, induced by
 *          A137661.
 * https://oeis.org/A137662
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = self-inverse permutation swapping, within each class of
 *            indices m with A137661(m) = A137661(n) (listed increasing),
 *            consecutive pairs (the first index fixed if the class has odd
 *            size); A137661(1) = 1, A137661(n+1) = (A137661(n) prime ?
 *            #primes : #nonprimes) among terms so far
 * Range:     u8 n <= 89, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime_u64.h"

static uint64_t *A137661_vals = NULL;
static size_t A137661_cap = 0;
static size_t A137661_sz = 0;
static uint64_t A137661_P = 0, A137661_N = 0;

static void A137661_push(uint64_t v)
{
    if (A137661_sz >= A137661_cap) {
        size_t nc = A137661_cap ? A137661_cap * 2 : 1024;
        uint64_t *t = (uint64_t *)realloc(A137661_vals, nc * sizeof(uint64_t));
        if (!t) abort();
        A137661_vals = t;
        A137661_cap = nc;
    }
    A137661_vals[A137661_sz++] = v;
    if (is_prime_u64(v)) A137661_P++; else A137661_N++;
}

static void A137661_extend_one(void)
{
    if (A137661_sz == 0) { A137661_push(1); return; }
    uint64_t prev = A137661_vals[A137661_sz - 1];
    uint64_t v = is_prime_u64(prev) ? A137661_P : A137661_N;
    A137661_push(v);
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A137661_sz < (size_t)n) A137661_extend_one();
    uint64_t v = A137661_vals[n - 1];
    while (A137661_P <= v || A137661_N <= v) A137661_extend_one();

    size_t k = 0, r = 0;
    for (size_t i = 0; i < A137661_sz; i++) {
        if (A137661_vals[i] == v) {
            if (i == (size_t)(n - 1)) r = k;
            k++;
        }
    }
    size_t t;
    if (k & 1) {
        if (r == 0) return (seq_t)n;
        t = ((r - 1) ^ 1) + 1;
    } else {
        t = r ^ 1;
    }
    size_t c = 0;
    for (size_t i = 0; i < A137661_sz; i++) {
        if (A137661_vals[i] == v) {
            if (c == t) return (seq_t)(i + 1);
            c++;
        }
    }
    return (seq_t)n;
}
