/*
 * A194078  Inverse permutation of A194077; every positive integer occurs
 *          exactly once.
 * https://oeis.org/A194078
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th smallest value among the first 78
 *            terms of A194077 (its first 12 antidiagonals), i.e. the inverse
 *            permutation as the OEIS computes it from that truncated array
 *            (Ordering of the flattened array). A194077(k): T(i,j) by
 *            antidiagonals, row i of the natural interspersion of...
 * Range:     u8 n <= 56, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

static idx_t A194077_start(idx_t i)
{
    if (i <= 1) return 1;
    idx_t s = 2;
    for (idx_t k = 3; k <= i; ++k)
        s += (k - 1) * (k - 1) + 1;
    return s;
}

static idx_t A194077_row_value(idx_t i, idx_t j)
{
    idx_t v = A194077_start(i);
    if (j <= 1) return v;
    idx_t diff = (i >= 2) ? i : 2;
    idx_t rem = diff;
    idx_t steps = j - 1;
    while (steps > 0) {
        idx_t use = (steps < rem) ? steps : rem;
        v += diff * use;
        steps -= use;
        rem -= use;
        if (rem == 0) {
            ++diff;
            rem = diff;
        }
    }
    return v;
}

static idx_t A194077_a(idx_t n)
{
    idx_t t = 1;
    while (t * (t + 1) / 2 < n) ++t;
    idx_t i = n - t * (t - 1) / 2;
    idx_t j = t - i + 1;
    return A194077_row_value(i, j);
}

#define TRUNC_TERMS 78

seq_t a(idx_t n)
{
    static idx_t vals[TRUNC_TERMS + 1];
    static bool ready = false;
    if (n == 0) return (seq_t)0;

    if (!ready) {
        for (idx_t k = 1; k <= TRUNC_TERMS; ++k)
            vals[k] = A194077_a(k);
        ready = true;
    }

    if (n <= TRUNC_TERMS) {
        for (idx_t k = 1; k <= TRUNC_TERMS; ++k) {
            idx_t rank = 1;
            for (idx_t m = 1; m <= TRUNC_TERMS; ++m)
                if (vals[m] < vals[k]) ++rank;
            if (rank == n) return (seq_t)k;
        }
        return (seq_t)0;
    }

    /* beyond the truncated array: true inverse by search */
    for (idx_t k = 1;; ++k)
        if (A194077_a(k) == n)
            return (seq_t)k;
}
