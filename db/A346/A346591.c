/*
 * A346591  Composite numbers k such that A006577(k) sets a new record.
 * https://oeis.org/A346591
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th composite k such that A006577(k) > A006577(j) for
 *            all composite j < k; computed by a search with memoized Collatz
 *            step counts
 * Range:     u8 n <= 11, u16 n <= 29, u32 n <= 42, u64 n <= 42, u128 n <= 42,
 *            big any n
 * Validated: partial, pass, 42 terms through n = 42 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint16_t *A346591_st = 0;
static uint64_t A346591_cap = 0;
static uint64_t A346591_k = 1;
static uint64_t *A346591_terms = 0;
static uint64_t A346591_cnt = 0, A346591_tcap = 0;
static long A346591_best = -1;

static bool A346591_composite(uint64_t k)
{
    if (k < 4) return false;
    for (uint64_t d = 2; d * d <= k; d++)
        if (k % d == 0) return true;
    return false;
}

seq_t a(idx_t n)
{
    if (!A346591_st) {
        A346591_cap = 1 << 16;
        A346591_st = (uint16_t *)calloc(A346591_cap, sizeof(uint16_t));
        A346591_tcap = 64;
        A346591_terms = (uint64_t *)malloc(A346591_tcap * sizeof(uint64_t));
    }
    while (A346591_cnt < (uint64_t)n) {
        uint64_t k = ++A346591_k;
        if (k >= A346591_cap) {
            uint64_t nc = A346591_cap * 2;
            A346591_st = (uint16_t *)realloc(A346591_st, nc * sizeof(uint16_t));
            for (uint64_t i = A346591_cap; i < nc; i++) A346591_st[i] = 0;
            A346591_cap = nc;
        }
        uint64_t x = k;
        unsigned s = 0;
        while (x >= k) {
            if ((x & 1) == 0) x >>= 1;
            else x = 3 * x + 1;
            s++;
        }
        s += A346591_st[x];
        A346591_st[k] = (uint16_t)s;
        if ((long)s > A346591_best && A346591_composite(k)) {
            A346591_best = (long)s;
            if (A346591_cnt >= A346591_tcap) {
                A346591_tcap *= 2;
                A346591_terms = (uint64_t *)realloc(A346591_terms, A346591_tcap * sizeof(uint64_t));
            }
            A346591_terms[A346591_cnt++] = k;
        }
    }
    return (seq_t)A346591_terms[n - 1];
}
