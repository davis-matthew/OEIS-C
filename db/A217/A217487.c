/*
 * A217487  Partial sums of the squares of the numbers in sequence A080253.
 * https://oeis.org/A217487
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} c(k)^2, where c(n) = A080253(n), c(0) = 1,
 *            c(n) = 1 + Sum_{r=1..n} 2^r * binomial(n,r) * c(n-r)
 * Range:     u8 n <= 1, u16 n <= 3, u32 n <= 5, u64 n <= 8, u128 n <= 13,
 *            big any n
 * Validated: partial, pass, 14 terms through n = 13 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A080253_cache = NULL;
static size_t A080253_alloc = 0;
static idx_t  A080253_done = 0;

static void A080253_ensure(idx_t n_needed)
{
    if (A080253_alloc >= (size_t)n_needed)
        return;
    size_t new_size = (A080253_alloc > (size_t)n_needed / 2) ?
                      A080253_alloc * 2 : (size_t)n_needed;
    seq_t *p = mem_resize(seq_t, A080253_cache, new_size);
    if (!p)
        abort();
    A080253_cache = p;
    A080253_alloc = new_size;
}

static seq_t A080253_a(idx_t n)
{
    if (n == 0) {
        if (A080253_done == 0) {
            A080253_ensure(1);
            A080253_cache[0] = (seq_t)1;
            A080253_done = 1;
        }
        return A080253_cache[0];
    }
    if (n < A080253_done)
        return A080253_cache[n];

    idx_t start = A080253_done;
    A080253_ensure(n + 1);

    for (idx_t idx = start; idx <= n; ++idx) {
        seq_t value = (seq_t)1;
        seq_t pow2r = (seq_t)2;
        seq_t comb = (seq_t)idx;
        for (idx_t r = 1; r <= idx; ++r) {
            seq_t term = pow2r * comb * A080253_cache[idx - r];
            value += term;
            if (r < idx) {
                comb = comb * (seq_t)(idx - r) / (seq_t)(r + 1);
                pow2r <<= 1;
            }
        }
        A080253_cache[idx] = value;
    }
    A080253_done = n + 1;
    return A080253_cache[n];
}

seq_t a(idx_t n)
{
    seq_t s = (seq_t)0;
    for (idx_t k = 0; k <= n; ++k) {
        seq_t c = A080253_a(k);
        s += c * c;
    }
    return s;
}
