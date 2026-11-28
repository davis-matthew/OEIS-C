/*
 * A189092  Positions of 0 in A189091; complement of A189093.
 * https://oeis.org/A189092
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A189091(k) = 0 (scan of A189091, which
 *            is defined by: A189091(1)=1; s = floor(k/sqrt5); if k =
 *            floor((s+1)*sqrt5) then A189091(k) = A189091(s+1) else
 *            A189091(k) = 1 - A189091(k-s))
 * Range:     u8 n <= 2, u16 n <= 60, u32 n <= 92, u64 n <= 92, u128 n <= 92,
 *            big any n
 * Validated: partial, pass, 92 terms through n = 92 (2026-11-21)
 * Helpers:   ipow_i32, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include "../utils/ipow_i32.h"
#include "../utils/mem.h"

static inline seq_t A189091_floor_sqrt(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (ipow_i32(hi, 2) <= x)
        hi <<= 1;
    while (lo < hi)
    {
        seq_t mid = (lo + hi) >> 1;
        seq_t mid2 = mid * mid;
        if (mid2 <= x)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo - 1;
}

static seq_t A189091_invalid_val = (seq_t)-1;
static seq_t *A189091_cache = NULL;
static size_t A189091_cache_cap = 0;

static inline seq_t A189091_u_val(idx_t k)
{
    seq_t t = (seq_t)5 * (seq_t)k * (seq_t)k;
    return A189091_floor_sqrt(t);
}

static inline idx_t A189091_floor_n_over_alpha(idx_t n)
{
    seq_t nsq = (seq_t)n * (seq_t)n;
    seq_t div = nsq / (seq_t)5;
    seq_t root = A189091_floor_sqrt(div);
    return (idx_t)root;
}

static void A189091_ensure_cache(idx_t n)
{
    if (n < A189091_cache_cap)
        return;

    size_t new_cap = A189091_cache_cap ? A189091_cache_cap * 2 : 1;
    while (new_cap <= n)
        new_cap *= 2;

    seq_t *tmp = mem_resize(seq_t, A189091_cache, new_cap);
    if (!tmp)
        abort();

    for (size_t i = A189091_cache_cap; i < new_cap; ++i)
        tmp[i] = A189091_invalid_val;

    A189091_cache = tmp;
    A189091_cache_cap = new_cap;
}

static seq_t A189091_rec_a(idx_t n)
{
    if (n == 1)
        return (seq_t)1;

    if (A189091_cache[n] != A189091_invalid_val)
        return A189091_cache[n];

    idx_t s = A189091_floor_n_over_alpha(n);
    idx_t k1 = s + 1;

    seq_t u_val_k1 = A189091_u_val(k1);

    seq_t result;
    if (u_val_k1 == (seq_t)n) {
        result = A189091_rec_a(k1);
    } else {
        result = ((seq_t)1) - A189091_rec_a(n - s);
    }

    A189091_cache[n] = result;
    return result;
}

static seq_t A189091_a(idx_t n)
{
    if (n == 0)
        abort();

    A189091_ensure_cache(n);
    return A189091_rec_a(n);
}

static idx_t *zs_list = NULL;
static size_t zs_cnt = 0;
static size_t zs_cap = 0;
static idx_t zs_next = 1;

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    while (zs_cnt < (size_t)n)
    {
        idx_t m = zs_next++;
        if (A189091_a(m) == (seq_t)0)
        {
            if (zs_cnt == zs_cap)
            {
                size_t nc = zs_cap ? zs_cap * 2 : 64;
                idx_t *t = (idx_t *)realloc(zs_list, nc * sizeof(idx_t));
                if (!t)
                    abort();
                zs_list = t;
                zs_cap = nc;
            }
            zs_list[zs_cnt++] = m;
        }
    }
    return (seq_t)zs_list[n - 1];
}
