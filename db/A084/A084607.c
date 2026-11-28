/*
 * A084607  Duplicate of A006139.
 * https://oeis.org/A084607
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = Sum_{k=0..floor(n/2)} C(n,2k)*C(2k,k)*2^(n-k);
 *            equivalently n*a(n) = 2*(2*n-1)*a(n-1) + 4*(n-1)*a(n-2), a(0) =
 *            1, a(1) = 2 (duplicate of A006139)
 * Range:     i8 n <= 3, i16 n <= 6, i32 n <= 12, i64 n <= 12, i128 n <= 12,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 12 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t A006139_a(idx_t n) {
    static seq_t *cache = NULL;
    static idx_t cache_len = 0;
    static idx_t computed = 0;

    if (n >= cache_len) {
        idx_t new_len = cache_len ? cache_len : 128;
        seq_t *p;
        idx_t i;
        while (new_len <= n) new_len *= 2;
        p = mem_new(seq_t, (size_t)new_len);
        if (p == NULL) return 0;
        for (i = 0; i < computed; i++) p[i] = cache[i];
        if (cache != NULL) mem_free(cache);
        cache = p;
        cache_len = new_len;
    }
    if (computed == 0) {
        cache[0] = 1;
        cache[1] = 2;
        computed = 2;
    }
    while (computed <= n) {
        idx_t i = computed;
        seq_t num = (seq_t)(4 * i - 2) * cache[i - 1] + (seq_t)(4 * i - 4) * cache[i - 2];
        cache[i] = num / (seq_t)i;
        computed++;
    }
    return cache[n];
}

seq_t a(idx_t n) {
    return A006139_a(n);
}
