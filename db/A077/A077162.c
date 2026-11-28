/*
 * A077162  Sum of terms in n-th rows of triangle in A077159.
 * https://oeis.org/A077162
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = sum of row n of the triangle A077159 (row n = the n
 *            smallest unused numbers coprime to n, with row 1 = {2});
 *            computed by direct construction with a used-number bitmap
 * Range:     u8 n <= 7, u16 n <= 41, u32 n <= 41, u64 n <= 41, u128 n <= 41,
 *            big any n
 * Validated: partial, pass, 41 terms through n = 41 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static unsigned char *A077162_used = NULL;
static size_t A077162_used_cap = 0;
static seq_t *A077162_sums = NULL;   /* A077162_sums[r-1] = row sum r */
static size_t A077162_cap = 0;
static size_t A077162_rows = 0;
static uint64_t A077162_low = 1;     /* smallest possibly-unused number */

static uint64_t A077162_gcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static void A077162_ensure_used(size_t n)
{
    if (A077162_used_cap > n) return;
    size_t nc = A077162_used_cap ? A077162_used_cap : 1024;
    while (nc <= n) nc <<= 1;
    unsigned char *t = (unsigned char *)realloc(A077162_used, nc);
    if (!t) abort();
    for (size_t i = A077162_used_cap; i < nc; ++i) t[i] = 0;
    A077162_used = t;
    A077162_used_cap = nc;
}

static void A077162_push(seq_t v)
{
    if (A077162_rows >= A077162_cap) {
        size_t nc = A077162_cap ? A077162_cap * 2 : 64;
        seq_t *t = mem_new(seq_t, nc);
        for (size_t i = 0; i < A077162_rows; ++i) t[i] = A077162_sums[i];
        if (A077162_sums) mem_free(A077162_sums);
        A077162_sums = t;
        A077162_cap = nc;
    }
    A077162_sums[A077162_rows++] = v;
}

static void A077162_generate(size_t n)
{
    if (A077162_rows == 0) {
        A077162_ensure_used(2);
        A077162_used[2] = 1;
        A077162_push((seq_t)2);
    }
    while (A077162_rows < n) {
        uint64_t r = (uint64_t)A077162_rows + 1;
        uint64_t placed = 0;
        seq_t sum = 0;
        while (A077162_low < A077162_used_cap && A077162_used[A077162_low]) ++A077162_low;
        uint64_t cand = A077162_low;
        while (placed < r) {
            A077162_ensure_used((size_t)cand);
            if (!A077162_used[cand] && A077162_gcd(cand, r) == 1) {
                A077162_used[cand] = 1;
                sum += (seq_t)cand;
                ++placed;
            }
            ++cand;
        }
        A077162_push(sum);
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    A077162_generate((size_t)n);
    return A077162_sums[(size_t)(n - 1)];
}
