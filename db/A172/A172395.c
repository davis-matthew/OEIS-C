/*
 * A172395  G.f. satisfies: A(x) = G(x/A(x)) where o.g.f. G(x) = A(x*G(x)) =
 *          Sum_{n>=0} A000085(n)*x^n.
 * https://oeis.org/A172395
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(2m) = A000699(m) for m >= 0, a(1) = 1, a(2m+1) = 0 for m >= 1,
 *            where A000699(k) = (k-1)*Sum_{i=1..k-1} A000699(i)*A000699(k-i)
 *            for k > 1, A000699(0) = A000699(1) = 1
 * Range:     u8 n <= 11, u16 n <= 15, u32 n <= 21, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 35 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t A000699_a(idx_t n) {
    static seq_t *cache = NULL;
    static idx_t cache_cap = 0;
    static idx_t cache_len = 0;

    if (n == 0 || n == 1) return 1;

    if (cache == NULL) {
        cache_cap = 16;
        cache = mem_new(seq_t, cache_cap);
        cache[0] = 1;
        cache[1] = 1;
        cache_len = 2;
    }

    while (cache_len <= n) {
        if (cache_len >= cache_cap) {
            idx_t new_cap = cache_cap * 2;
            seq_t *new_cache = mem_new(seq_t, new_cap);
            idx_t j;
            for (j = 0; j < cache_len; j++)
                new_cache[j] = cache[j];
            mem_free(cache);
            cache = new_cache;
            cache_cap = new_cap;
        }

        idx_t k = cache_len;
        seq_t sum = 0;
        for (idx_t i = 1; i < k; i++) {
            sum = sum + cache[i] * cache[k - i];
        }
        cache[k] = ((seq_t)(k - 1)) * sum;
        cache_len++;
    }

    return cache[n];
}

seq_t a(idx_t n)
{
    if (n == 1) return (seq_t)1;
    if (n & 1) return (seq_t)0;
    return A000699_a(n / 2);
}
