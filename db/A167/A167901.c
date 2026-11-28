/*
 * A167901  A075380(A075380(n)).
 * https://oeis.org/A167901
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A075380(A075380(n)); A075380 is the lexicographically
 *            earliest permutation of the positive integers with every
 *            neighbouring sum non-squarefree, built greedily
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *A075380_perm = NULL;
static size_t A075380_perm_size = 0;
static size_t A075380_perm_cap = 0;

static uint8_t *A075380_used = NULL;
static size_t A075380_used_limit = 0;

static uint8_t *A075380_is_sqfree = NULL;
static size_t A075380_sqfree_limit = 0;

static void A075380_grow_perm(void)
{
    if (A075380_perm_cap == 0) A075380_perm_cap = 4;
    else A075380_perm_cap <<= 1;
    A075380_perm = mem_resize(seq_t, A075380_perm, A075380_perm_cap);
}

static void A075380_ensure_used(size_t need)
{
    if (A075380_used_limit >= need) return;
    size_t new_limit = A075380_used_limit ? (A075380_used_limit << 1) : 8;
    if (new_limit < need) new_limit = need;
    A075380_used = (uint8_t *)realloc(A075380_used, (new_limit + 1) * sizeof(uint8_t));
    memset(A075380_used + A075380_used_limit + 1, 0, (new_limit - A075380_used_limit) * sizeof(uint8_t));
    A075380_used_limit = new_limit;
}

static void A075380_build_sqfree(size_t limit)
{
    if (A075380_sqfree_limit >= limit) return;
    uint8_t *new_arr = (uint8_t *)malloc((limit + 1) * sizeof(uint8_t));
    for (size_t i = 0; i <= limit; ++i) new_arr[i] = 1;
    size_t mx = limit;
    uint8_t *comp = (uint8_t *)calloc(mx + 1, sizeof(uint8_t));
    for (size_t i = 2; i * i <= mx; ++i) {
        if (!comp[i]) {
            for (size_t j = i * i; j <= mx; j += i) comp[j] = 1;
        }
    }
    for (size_t p = 2; p * p <= mx; ++p) {
        if (!comp[p]) {
            size_t p2 = p * p;
            for (size_t j = p2; j <= mx; j += p2) new_arr[j] = 0;
        }
    }
    free(comp);
    free(A075380_is_sqfree);
    A075380_is_sqfree = new_arr;
    A075380_sqfree_limit = limit;
}

static void A075380_ensure_sqfree(size_t need)
{
    if (A075380_sqfree_limit >= need) return;
    size_t new_limit = need * 2;
    if (new_limit < 16) new_limit = 16;
    A075380_build_sqfree(new_limit);
}

static seq_t A075380_a(idx_t n)
{
    if (n == 0) return 0;
    while (A075380_perm_size < (size_t)n) {
        size_t cand;
        if (A075380_perm_size == 0) {
            cand = 1;
        } else {
            seq_t prev = A075380_perm[A075380_perm_size - 1];
            cand = 1;
            for (;;) {
                if (cand > A075380_used_limit) A075380_ensure_used(cand);
                if (A075380_used[cand]) { ++cand; continue; }

                seq_t sum = prev + (seq_t)cand;
                size_t sum_usize = (size_t)sum;
                if (sum_usize > A075380_sqfree_limit) A075380_ensure_sqfree(sum_usize);

                if (!A075380_is_sqfree[sum_usize]) break;
                ++cand;
            }
        }
        if (A075380_used_limit < cand) A075380_ensure_used(cand);
        A075380_used[cand] = 1;

        if (A075380_perm_cap == A075380_perm_size) A075380_grow_perm();
        A075380_perm[A075380_perm_size++] = (seq_t)cand;
    }
    return A075380_perm[(size_t)n - 1];
}

seq_t a(idx_t n)
{
    seq_t inner = A075380_a(n);
    idx_t m = (idx_t)(unsigned long long)inner;
    return A075380_a(m);
}
