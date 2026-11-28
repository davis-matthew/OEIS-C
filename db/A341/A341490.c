/*
 * A341490  Numbers k such that A088177(k) = 1.
 * https://oeis.org/A341490
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search -- generate A088177 (a(1)=a(2)=1, then each term is the
 *            smallest positive integer whose product with the previous term
 *            has not appeared yet) and list the indices k where A088177(k) =
 *            1
 * Range:     u8 n <= 10, u16 n <= 109, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

/* Bitset of products already used (A088178 values) */
static uint64_t *A341490_used = NULL;
static size_t A341490_used_words = 0;

/* For each value v: smallest c not yet ruled out (v*c may still be unused) */
static uint64_t *A341490_ptr = NULL;
static size_t A341490_ptr_cap = 0;

static uint64_t *A341490_ones = NULL;
static size_t A341490_ones_n = 0;
static size_t A341490_ones_cap = 0;

static uint64_t A341490_len = 0;   /* number of A088177 terms generated */
static uint64_t A341490_prev = 1;  /* last A088177 term */

static void A341490_ensure_used(uint64_t p)
{
    size_t w = (size_t)(p >> 6);
    if (w < A341490_used_words) return;
    size_t nw = A341490_used_words ? A341490_used_words : 1024;
    while (nw <= w) nw <<= 1;
    uint64_t *q = (uint64_t *)realloc(A341490_used, nw * sizeof(uint64_t));
    if (!q) abort();
    memset(q + A341490_used_words, 0, (nw - A341490_used_words) * sizeof(uint64_t));
    A341490_used = q;
    A341490_used_words = nw;
}

static bool A341490_is_used(uint64_t p)
{
    size_t w = (size_t)(p >> 6);
    if (w >= A341490_used_words) return false;
    return (A341490_used[w] >> (p & 63)) & 1u;
}

static void A341490_mark(uint64_t p)
{
    A341490_ensure_used(p);
    A341490_used[p >> 6] |= (uint64_t)1 << (p & 63);
}

static void A341490_ensure_ptr(uint64_t v)
{
    if (v < A341490_ptr_cap) return;
    size_t nc = A341490_ptr_cap ? A341490_ptr_cap : 1024;
    while (nc <= v) nc <<= 1;
    uint64_t *q = (uint64_t *)realloc(A341490_ptr, nc * sizeof(uint64_t));
    if (!q) abort();
    for (size_t i = A341490_ptr_cap; i < nc; ++i) q[i] = 1;
    A341490_ptr = q;
    A341490_ptr_cap = nc;
}

static void A341490_add_one(uint64_t pos)
{
    if (A341490_ones_n == A341490_ones_cap) {
        size_t nc = A341490_ones_cap ? A341490_ones_cap * 2 : 64;
        uint64_t *q = (uint64_t *)realloc(A341490_ones, nc * sizeof(uint64_t));
        if (!q) abort();
        A341490_ones = q;
        A341490_ones_cap = nc;
    }
    A341490_ones[A341490_ones_n++] = pos;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;

    if (A341490_len == 0) {
        A341490_ensure_ptr(1);
        A341490_mark(1);          /* product a(1)*a(2) = 1 */
        A341490_len = 2;
        A341490_prev = 1;
        A341490_add_one(1);
        A341490_add_one(2);
    }

    while (A341490_ones_n < (size_t)n) {
        uint64_t v = A341490_prev;
        A341490_ensure_ptr(v);
        uint64_t c = A341490_ptr[v];
        while (A341490_is_used(v * c)) ++c;
        A341490_ptr[v] = c;
        A341490_mark(v * c);
        ++A341490_len;
        A341490_prev = c;
        A341490_ensure_ptr(c);
        if (c == 1) A341490_add_one(A341490_len);
    }

    return (seq_t)A341490_ones[n - 1];
}
