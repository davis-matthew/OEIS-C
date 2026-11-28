/*
 * A184594  Where A184593, the difference between 5n and A101306(n), becomes a
 *          new record in either direction.
 * https://oeis.org/A184594
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn, base
 * Formula:   a(k) = the k-th index n >= 1 at which D(n) = 5n - A101306(n) =
 *            5n - Sum_{i=1..n} (prime(i) mod 10) exceeds every earlier D
 *            (starting max 0) or falls below every earlier D (starting min
 *            0); computed by incremental prime enumeration
 * Range:     u8 n <= 14, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static idx_t *A184594_rec = NULL;
static size_t A184594_rec_len = 0, A184594_rec_cap = 0;

static uint32_t *A184594_pr = NULL;
static size_t A184594_pr_len = 0, A184594_pr_cap = 0;

static uint64_t A184594_cand = 2;
static idx_t A184594_cnt = 0;
static int64_t A184594_cum = 0, A184594_mx = 0, A184594_mn = 0;

static bool A184594_isprime(uint64_t c)
{
    for (size_t i = 0; i < A184594_pr_len; i++) {
        uint64_t p = A184594_pr[i];
        if (p * p > c) return true;
        if (c % p == 0) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (A184594_rec_len < n) {
        uint64_t c = A184594_cand++;
        if (!A184594_isprime(c)) continue;
        if (A184594_pr_len == A184594_pr_cap) {
            A184594_pr_cap = A184594_pr_cap ? A184594_pr_cap * 2 : 64;
            A184594_pr = (uint32_t *)realloc(A184594_pr, A184594_pr_cap * sizeof(uint32_t));
            if (!A184594_pr) abort();
        }
        A184594_pr[A184594_pr_len++] = (uint32_t)c;
        A184594_cnt++;
        A184594_cum += (int64_t)(c % 10);
        int64_t d = 5 * (int64_t)A184594_cnt - A184594_cum;
        if (d > A184594_mx || d < A184594_mn) {
            if (d > A184594_mx) A184594_mx = d;
            if (d < A184594_mn) A184594_mn = d;
            if (A184594_rec_len == A184594_rec_cap) {
                A184594_rec_cap = A184594_rec_cap ? A184594_rec_cap * 2 : 64;
                A184594_rec = (idx_t *)realloc(A184594_rec, A184594_rec_cap * sizeof(idx_t));
                if (!A184594_rec) abort();
            }
            A184594_rec[A184594_rec_len++] = A184594_cnt;
        }
    }
    return (seq_t)A184594_rec[n - 1];
}
