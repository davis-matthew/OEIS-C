/*
 * A152193  Triangle read by rows, A034839 * (A027826 * 0^(n-k)).
 * https://oeis.org/A152193
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf, more
 * Formula:   T(n,k) = binomial(n,2k) * A027826(k), k = 0..floor(n/2), read by
 *            rows; A027826(0)=1, A027826(1)=1
 * Range:     u8 n <= 27, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 48 (2026-11-21)
 * Helpers:   binomial, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/binomial.h"

static seq_t  *A027826_cache = NULL;
static idx_t  A027826_last = 0;
static idx_t  A027826_cap  = 0;

static seq_t A027826_a(idx_t n)
{
    if (A027826_cap <= n) {
        idx_t new_cap = A027826_cap == 0 ? 2 : A027826_cap << 1;
        while (new_cap <= n) new_cap <<= 1;
        A027826_cache = mem_resize(seq_t, A027826_cache, new_cap);
        A027826_cap = new_cap;
    }
    if (A027826_last == 0 && A027826_cap >= 2) {
        A027826_cache[0] = (seq_t)1;
        A027826_cache[1] = (seq_t)1;
        A027826_last = 1;
    }
    if (n <= A027826_last)
        return A027826_cache[n];

    for (idx_t m = A027826_last + 1; m <= n; ++m) {
        seq_t sum_pos = 0, sum_neg = 0;
        seq_t bn   = 1;
        int sign = (m % 2 == 0) ? 1 : -1;
        for (idx_t i = 0; i < m; ++i) {
            if (sign > 0)
                sum_pos += bn * A027826_cache[i];
            else
                sum_neg += bn * A027826_cache[i];
            if (i == m - 1)
                break;
            bn = bn * (seq_t)(m - i) / (seq_t)(i + 1);
            sign = -sign;
        }
        if (m % 2 == 0)
            A027826_cache[m] = A027826_cache[m >> 1] + sum_neg - sum_pos;
        else
            A027826_cache[m] = sum_neg - sum_pos;
    }
    A027826_last = n;
    return A027826_cache[n];
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    for (;;) {
        idx_t len = r / 2 + 1;
        if (n < len) break;
        n -= len;
        ++r;
    }
    /* n is now k */
    return binomial(r, 2 * n) * A027826_a(n);
}
