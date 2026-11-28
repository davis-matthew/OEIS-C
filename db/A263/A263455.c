/*
 * A263455  Values k in A084697.
 * https://oeis.org/A263455
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A084697(n+1) - A084697(n))/n; the chain A084697 is built
 *            by searching: A084697(1) = 2, A084697(m+1) = smallest prime
 *            A084697(m) + k*m, k >= 1
 * Range:     u8 n <= 1000, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/is_prime.h"

static uint64_t *A263455_k = NULL;   /* A263455_k[m] = k at step m */
static idx_t A263455_cnt = 0;        /* number of steps computed */
static uint64_t A263455_cur = 2;     /* A084697(A263455_cnt + 1) */
static size_t A263455_cap = 0;

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    if ((size_t)n >= A263455_cap) {
        size_t nc = A263455_cap ? A263455_cap : 16;
        while (nc <= (size_t)n)
            nc <<= 1;
        uint64_t *t = (uint64_t *)realloc(A263455_k, nc * sizeof(uint64_t));
        if (!t)
            exit(1);
        A263455_k = t;
        A263455_cap = nc;
    }
    while (A263455_cnt < n) {
        idx_t m = A263455_cnt + 1;
        uint64_t cand = A263455_cur + (uint64_t)m;
        uint64_t k = 1;
        while (!is_prime((idx_t)cand)) {
            cand += (uint64_t)m;
            ++k;
        }
        A263455_cur = cand;
        A263455_k[m] = k;
        A263455_cnt = m;
    }
    return (seq_t)A263455_k[n];
}
