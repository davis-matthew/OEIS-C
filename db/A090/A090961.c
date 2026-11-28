/*
 * A090961  Cube root of the n-th partial sum of A090960.
 * https://oeis.org/A090961
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (Sum_{r=1..n} A090960(r))^(1/3); computed by search: the
 *            root r_k is the least r > r_{k-1} with r^3 == r_{k-1}^3 (mod k),
 *            r_1 = 1
 * Range:     u8 n <= 28, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A090961_cube_mod(seq_t x, seq_t mod)
{
    seq_t xm = x % mod;
    seq_t xm2 = (xm * xm) % mod;
    return (xm2 * xm) % mod;
}

static seq_t *A090961_cache = NULL;
static size_t A090961_cap = 0;
static size_t A090961_len = 0;

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (A090961_cache == NULL) {
        A090961_cap = 16;
        A090961_cache = mem_new(seq_t, A090961_cap);
        if (!A090961_cache) abort();
        A090961_cache[0] = (seq_t)1;
        A090961_len = 1;
    }
    if ((size_t)n <= A090961_len) return A090961_cache[n - 1];

    if ((size_t)n > A090961_cap) {
        size_t newcap = A090961_cap;
        while (newcap < (size_t)n) newcap <<= 1;
        seq_t *tmp = mem_resize(seq_t, A090961_cache, newcap);
        if (!tmp) abort();
        A090961_cache = tmp;
        A090961_cap = newcap;
    }

    for (size_t i = A090961_len; i < (size_t)n; ++i) {
        seq_t k = (seq_t)(i + 1);
        seq_t cur = A090961_cache[i - 1];
        seq_t target = A090961_cube_mod(cur, k);
        seq_t r = cur + 1;
        while (A090961_cube_mod(r, k) != target) ++r;
        A090961_cache[i] = r;
    }
    A090961_len = (size_t)n;
    return A090961_cache[n - 1];
}
