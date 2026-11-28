/*
 * A356551  a(n) = A005132(n+2) - A005132(n).
 * https://oeis.org/A356551
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A005132(n+2) - A005132(n), where A005132 is Recaman's
 *            sequence: R(0)=0, R(k)=R(k-1)-k if nonnegative and not already
 *            present, else R(k-1)+k
 * Range:     i8 n <= 63, i16 n <= 68, i32 n <= 68, i64 n <= 68, i128 n <= 68,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 68 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A005132_a(idx_t n) {
    static seq_t *cache = NULL;
    static idx_t cache_len = 0;

    if (n < cache_len) {
        return cache[n];
    }

    if (cache == NULL) {
        cache = mem_new(seq_t, (n + 1));
        cache[0] = 0;
        cache_len = 1;
    } else {
        cache = mem_resize(seq_t, cache, (n + 1));
    }

    for (idx_t i = cache_len; i <= n; i++) {
        seq_t prev = cache[i - 1];
        seq_t i_seq = (seq_t)i;

        if (prev >= i_seq) {
            seq_t candidate = prev - i_seq;

            bool found = false;
            for (idx_t j = 0; j < i; j++) {
                if (cache[j] == candidate) {
                    found = true;
                    break;
                }
            }
            cache[i] = found ? (prev + i_seq) : candidate;
        } else {
            cache[i] = prev + i_seq;
        }
    }

    cache_len = n + 1;
    return cache[n];
}

seq_t a(idx_t n) {
    return A005132_a(n + 2) - A005132_a(n);
}
