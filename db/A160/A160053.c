/*
 * A160053  Duplicate of A140612.
 * https://oeis.org/A160053
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = n-th integer k >= 0 such that both k and k+1 are sums of
 *            two squares (search with trial division, memoized)
 * Range:     i8 n <= 22, i16 n <= 23, i32 n <= 23, i64 n <= 23, i128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static bool A160053_sum2sq(seq_t x)
{
    seq_t t = x;
    if (t <= 1) return true;
    seq_t d;
    for (d = 2; d <= t / d; ++d) {
        if (t % d == 0) {
            int e = 0;
            while (t % d == 0) { t /= d; ++e; }
            if ((d % 4) == 3 && (e & 1)) return false;
        }
    }
    if (t > 1 && (t % 4) == 3) return false;
    return true;
}

static seq_t *A160053_cache = NULL;
static size_t A160053_len = 0;
static size_t A160053_cap = 0;
static seq_t A160053_next = 0;
static bool A160053_prev = true;      /* is_sum2sq(A160053_next) */

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while (A160053_len < (size_t)n) {
        seq_t k = A160053_next;
        bool cur = A160053_prev;
        bool nxt = A160053_sum2sq(k + 1);
        if (cur && nxt) {
            if (A160053_len == A160053_cap) {
                size_t nc = A160053_cap ? A160053_cap * 2 : 32;
                seq_t *tmp = mem_resize(seq_t, A160053_cache, nc);
                if (!tmp) exit(1);
                A160053_cache = tmp;
                A160053_cap = nc;
            }
            A160053_cache[A160053_len++] = k;
        }
        A160053_next = k + 1;
        A160053_prev = nxt;
    }
    return A160053_cache[n - 1];
}
