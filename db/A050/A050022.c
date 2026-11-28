/*
 * A050022  Numbers k such that A050020(k) < A050020(k+1).
 * https://oeis.org/A050022
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n-th k such that A050020(k) < A050020(k+1); computed by
 *            direct search over A050020 terms (A050020(1)=1,
 *            A050020(n)=floor(A050020(n-1)/2) if positive and unseen, else
 *            10*A050020(n-1))
 * Range:     u8 n <= 7, u16 n <= 16, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A050020_cache = NULL;
static idx_t  A050020_size  = 0;
static idx_t  A050020_cap   = 0;

static seq_t *A050022_ks   = NULL;
static idx_t  A050022_cnt  = 0;
static idx_t  A050022_cap  = 0;
static idx_t  A050022_next = 1;   /* next k to test */

static bool A050020_seen(const seq_t *c, idx_t sz, seq_t val)
{
    for (idx_t i = 0; i < sz; ++i)
        if (c[i] == val)
            return true;
    return false;
}

static void A050020_extend(void)
{
    if (A050020_size >= A050020_cap) {
        idx_t nc = A050020_cap ? A050020_cap * 2 : 16;
        seq_t *p = mem_resize(seq_t, A050020_cache, nc);
        if (!p) abort();
        A050020_cache = p;
        A050020_cap = nc;
    }
    if (A050020_size == 0) {
        A050020_cache[0] = 1;
        A050020_size = 1;
        return;
    }
    seq_t prev = A050020_cache[A050020_size - 1];
    seq_t cand = prev / 2;
    if (cand > 0 && !A050020_seen(A050020_cache, A050020_size, cand))
        A050020_cache[A050020_size] = cand;
    else
        A050020_cache[A050020_size] = prev * (seq_t)10;
    ++A050020_size;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    while (A050022_cnt < n) {
        while (A050020_size < A050022_next + 1)
            A050020_extend();
        idx_t k = A050022_next;
        if (A050020_cache[k - 1] < A050020_cache[k]) {
            if (A050022_cnt >= A050022_cap) {
                idx_t nc = A050022_cap ? A050022_cap * 2 : 16;
                seq_t *p = mem_resize(seq_t, A050022_ks, nc);
                if (!p) abort();
                A050022_ks = p;
                A050022_cap = nc;
            }
            A050022_ks[A050022_cnt++] = (seq_t)k;
        }
        ++A050022_next;
    }
    return A050022_ks[n - 1];
}
