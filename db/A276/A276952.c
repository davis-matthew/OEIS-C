/*
 * A276952  Partial sums of A276950.
 * https://oeis.org/A276952
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(0) = 0; a(n) = a(n-1) + A276950(n), where A276950(n) = 1 iff n
 *            has a maximal digit in factorial base (digit at position k equal
 *            to k); computed by a cumulative count
 * Range:     u8 n <= 326, u16 n <= 5040, u32 n <= 5040, u64 n <= 5040,
 *            u128 n <= 5040, big any n
 * Validated: full, pass, 5041 terms through n = 5040 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static bool A276952_has_max_digit(idx_t n)
{
    idx_t k = 1;
    while (n > 0) {
        idx_t d = n % (k + 1);
        if (d == k) return true;
        n /= (k + 1);
        k++;
    }
    return false;
}

static seq_t *A276952_cache = NULL;
static idx_t A276952_cnt = 0;
static idx_t A276952_cap = 0;

seq_t a(idx_t n)
{
    if (!A276952_cache) {
        A276952_cap = 1024;
        A276952_cache = mem_new(seq_t, (size_t)A276952_cap);
        A276952_cache[0] = 0;
        A276952_cnt = 1;
    }
    if (n >= A276952_cnt) {
        if (n >= A276952_cap) {
            idx_t nc = A276952_cap;
            while (nc <= n) nc *= 2;
            A276952_cache = mem_resize(seq_t, A276952_cache, (size_t)nc);
            A276952_cap = nc;
        }
        for (idx_t i = A276952_cnt; i <= n; i++) {
            seq_t v = A276952_cache[i - 1];
            if (A276952_has_max_digit(i)) v = v + 1;
            A276952_cache[i] = v;
        }
        A276952_cnt = n + 1;
    }
    return A276952_cache[n];
}
