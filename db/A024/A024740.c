/*
 * A024740  s(n+3)/4, where s is A024739.
 * https://oeis.org/A024740
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A024739(n+3)/4, where A024739(k) =
 *            Sum_{i=1..floor((k+1)/4)} A024739(2*i-1)*A024739(k-2*i+1),
 *            A024739(1)=A024739(3)=2, A024739(2)=1
 * Range:     u8 n <= 6, u16 n <= 12, u32 n <= 23, u64 n <= 30, u128 n <= 30,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 30 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A024740_s(idx_t n)
{
    static seq_t *cache = NULL;
    static idx_t allocated = 0;
    static idx_t max_computed = 0;

    if (n >= allocated) {
        idx_t new_cap = (n + 1) * 2;
        seq_t *tmp = mem_new(seq_t, new_cap);
        if (!tmp) return (seq_t)0;
        if (cache) {
            for (idx_t i = 0; i < allocated; ++i) tmp[i] = cache[i];
            mem_free(cache);
        }
        cache = tmp;
        allocated = new_cap;
    }

    for (idx_t k = max_computed + 1; k <= n; ++k) {
        if (k == 1 || k == 3) {
            cache[k] = (seq_t)2;
        } else if (k == 2) {
            cache[k] = (seq_t)1;
        } else {
            seq_t sum = 0;
            idx_t limit = (k + 1) / 4;
            for (idx_t i = 1; i <= limit; ++i) {
                sum += cache[2 * i - 1] * cache[k - 2 * i + 1];
            }
            cache[k] = sum;
        }
    }
    if (n > max_computed) max_computed = n;
    return cache[n];
}

seq_t a(idx_t n)
{
    return A024740_s(n + 3) / 4;
}
