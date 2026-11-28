/*
 * A240833  Sequence U(n) arising from analysis of structure of A046702.
 * https://oeis.org/A240833
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A046702(n - A046702(n-1)), n >= 2, where A046702(n) =
 *            A046702(n-A046702(n-1)) + A046702(n-1-A046702(n-2)) +
 *            A046702(n-2-A046702(n-3)), A046702(1) = A046702(2) = A046702(3)
 *            = 1
 * Range:     u8 n <= 92, u16 n <= 92, u32 n <= 92, u64 n <= 92, u128 n <= 92,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 92 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t A046702_a(idx_t n)
{
    static seq_t *cache = NULL;
    static size_t cap = 0;
    static idx_t last = 0;

    if (cap <= (size_t)n) {
        size_t new_cap = (size_t)n + 1;
        seq_t *tmp = mem_resize(seq_t, cache, new_cap);
        if (!tmp) {
            abort();
        }
        if (new_cap > cap) {
            mem_set(tmp + cap, 0, (new_cap - cap) * sizeof(seq_t));
        }
        cache = tmp;
        cap = new_cap;
    }

    for (idx_t i = last + 1; i <= n; ++i) {
        if (i <= 3) {
            cache[i] = 1;
        } else {
            idx_t d1 = (idx_t)cache[i - 1];
            idx_t d2 = (idx_t)cache[i - 2];
            idx_t d3 = (idx_t)cache[i - 3];
            idx_t idx1 = (d1 >= i) ? 1 : i - d1;
            idx_t idx2 = (d2 >= i - 1) ? 1 : (i - 1) - d2;
            idx_t idx3 = (d3 >= i - 2) ? 1 : (i - 2) - d3;
            cache[i] = cache[idx1] + cache[idx2] + cache[idx3];
        }
    }
    if (n > last) last = n;
    return cache[n];
}

seq_t a(idx_t n)
{
    idx_t d = (idx_t)A046702_a(n - 1);
    idx_t idx = (d >= n) ? 1 : n - d;
    return A046702_a(idx);
}
