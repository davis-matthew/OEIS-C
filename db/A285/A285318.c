/*
 * A285318  a(n) = A048675(A285317(n)).
 * https://oeis.org/A285318
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A048675(A285317(n)); A285317 is built by a DFS search
 *            over squarefree k = 2^m + r with A019565(k) < k, and A048675 by
 *            factoring k
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 6, u64 n <= 13, u128 n <= 16,
 *            big any n
 * Validated: full, pass, 130 terms through n = 130 (2026-11-26)
 * Helpers:   factor_u64, is_squarefree_u64, pow2, prime_pi
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/is_squarefree_u64.h"
#include "../utils/factor_u64.h"
#include "../utils/pow2.h"
#include "../utils/prime_pi.h"

static const uint64_t A285317_primes[64] = {
    2, 3, 5, 7, 11, 13, 17, 19,
    23, 29, 31, 37, 41, 43, 47, 53,
    59, 61, 67, 71, 73, 79, 83, 89,
    97, 101, 103, 107, 109, 113, 127, 131,
    137, 139, 149, 151, 157, 163, 167, 173,
    179, 181, 191, 193, 197, 199, 211, 223,
    227, 229, 233, 239, 241, 251, 257, 263,
    269, 271, 277, 281, 283, 293, 307, 311
};

static uint64_t *A285317_terms = NULL;
static size_t A285317_cnt = 0, A285317_cap = 0;
static int A285317_next_m = 1;

static int A285317_m;
static uint64_t A285317_P, A285317_top, A285317_lim;

static void A285317_push(uint64_t k)
{
    if (A285317_cnt == A285317_cap) {
        size_t nc = A285317_cap ? A285317_cap * 2 : 1024;
        uint64_t *t = (uint64_t *)realloc(A285317_terms, nc * sizeof(uint64_t));
        if (!t) return;
        A285317_terms = t;
        A285317_cap = nc;
    }
    A285317_terms[A285317_cnt++] = k;
}

static void A285317_record(uint64_t s, uint64_t r)
{
    if (s * A285317_P < A285317_top + r) {
        uint64_t k = A285317_top + r;
        if (is_squarefree_u64(k)) A285317_push(k);
    }
}

static void A285317_dfs(int i, uint64_t s, uint64_t r)
{
    uint64_t maxs = (A285317_lim - 1) / A285317_P;
    for (int j = i; j < A285317_m; ++j) {
        uint64_t p = A285317_primes[j];
        if (s > maxs / p) break;
        uint64_t ns = s * p;
        uint64_t nr = r | ((uint64_t)1 << j);
        A285317_record(ns, nr);
        A285317_dfs(j + 1, ns, nr);
    }
}

static int A285317_cmp(const void *x, const void *y)
{
    uint64_t a1 = *(const uint64_t *)x, b1 = *(const uint64_t *)y;
    return (a1 > b1) - (a1 < b1);
}

static void A285317_level(int m)
{
    size_t start = A285317_cnt;
    A285317_m = m;
    A285317_P = A285317_primes[m];
    A285317_top = (uint64_t)1 << m;
    A285317_lim = (uint64_t)1 << (m + 1);
    A285317_record(1, 0);
    A285317_dfs(0, 1, 0);
    if (A285317_cnt > start)
        qsort(A285317_terms + start, A285317_cnt - start, sizeof(uint64_t),
              A285317_cmp);
}

static uint64_t A285317_get(uint64_t n)
{
    while ((uint64_t)A285317_cnt < n && A285317_next_m <= 62) {
        A285317_level(A285317_next_m);
        ++A285317_next_m;
    }
    if (n == 0 || n > (uint64_t)A285317_cnt) return 0;
    return A285317_terms[n - 1];
}

static inline seq_t A048675_mul_small(seq_t x, unsigned int m)
{
    if (sizeof(seq_t) <= 8) {
        unsigned __int128 res = (unsigned __int128)x * m;
        return (seq_t)res;
    } else {
        return x * m;
    }
}

static seq_t A048675_a(uint64_t n)
{
    if (n <= 1) return 0;

    uint64_t primes[64];
    uint64_t exps[64];
    size_t cnt = 0;
    factor_u64(n, primes, exps, &cnt);

    seq_t sum = 0;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t p = primes[i];
        uint64_t e = exps[i];
        idx_t pi = (idx_t)prime_pi(p);
        seq_t term = pow2(pi - 1);
        if (e > 1) term = A048675_mul_small(term, (unsigned int)e);
        sum += term;
    }
    return sum;
}

seq_t a(idx_t n)
{
    uint64_t k = A285317_get((uint64_t)n);
    return A048675_a(k);
}
