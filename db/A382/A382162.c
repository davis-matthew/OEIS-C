/*
 * A382162  Number of pairs (i,j), 1 <= i < j <= n such that A019444(i) <
 *          A019444(j).
 * https://oeis.org/A382162
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = a(n-1) + #{ i < n : A019444(i) < A019444(n) }, a(1) = 0
 *            (direct pair counting)
 * Range:     u8 n <= 25, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

static size_t A019444_max_computed = 0;
static seq_t *A019444_a_vals      = NULL;
static size_t A019444_a_cap       = 0;
static seq_t A019444_current_s;

static bool *A019444_used_vals     = NULL;
static size_t A019444_used_cap     = 0;

static void A019444_ensure_a_cap(idx_t n)
{
    size_t new_cap = (size_t)n + 1;
    if (new_cap > A019444_a_cap) {
        seq_t *tmp = mem_resize(seq_t, A019444_a_vals, new_cap);
        if (!tmp) abort();
        A019444_a_vals = tmp;
        A019444_a_cap  = new_cap;
    }
}

static void A019444_ensure_used_cap(size_t min_idx)
{
    if (min_idx < A019444_used_cap) return;
    size_t old = A019444_used_cap;
    size_t new_cap = (A019444_used_cap == 0) ? 8 : A019444_used_cap;
    while (new_cap <= min_idx) new_cap <<= 1;
    bool *tmp = (bool*)realloc(A019444_used_vals, new_cap * sizeof(bool));
    if (!tmp) abort();
    for (size_t i = old; i < new_cap; ++i) tmp[i] = false;
    A019444_used_vals = tmp;
    A019444_used_cap  = new_cap;
}

static seq_t A019444_a(idx_t n)
{
    if (n == 0) abort();

    if (A019444_max_computed == 0) {
        A019444_ensure_a_cap(1);
        A019444_ensure_used_cap(1);
        A019444_a_vals[1] = (seq_t)1;
        A019444_used_vals[(size_t)1] = true;
        A019444_current_s = (seq_t)1;
        A019444_max_computed = 1;
    }

    if ((size_t)n <= A019444_max_computed) return A019444_a_vals[(size_t)n];

    for (idx_t cur = A019444_max_computed; cur < n; ++cur) {
        idx_t next = cur + 1;
        A019444_ensure_a_cap(next);

        size_t cs_idx = (size_t)A019444_current_s;
        if (cs_idx >= A019444_used_cap) A019444_ensure_used_cap(cs_idx);

        seq_t cand;
        if (A019444_used_vals[cs_idx]) {
            cand = A019444_current_s + (seq_t)next;
            A019444_current_s = A019444_current_s + (seq_t)1;
        } else {
            cand = A019444_current_s;
        }

        size_t cand_idx = (size_t)cand;
        if (cand_idx >= A019444_used_cap) A019444_ensure_used_cap(cand_idx);

        A019444_a_vals[next]      = cand;
        A019444_used_vals[cand_idx] = true;
    }

    A019444_max_computed = (size_t)n;
    return A019444_a_vals[(size_t)n];
}

static size_t cum_done = 0;
static size_t cum_cap = 0;
static seq_t *cum = NULL;

seq_t a(idx_t n)
{
    if (n == 0) abort();
    (void)A019444_a(n);  /* ensure terms exist */
    if (cum_done == 0) {
        cum_cap = 2;
        cum = mem_resize(seq_t, cum, cum_cap);
        if (!cum) abort();
        cum[1] = (seq_t)0;
        cum_done = 1;
    }
    if ((size_t)n <= cum_done) return cum[(size_t)n];
    if ((size_t)n + 1 > cum_cap) {
        size_t nc = (size_t)n + 1;
        seq_t *t = mem_resize(seq_t, cum, nc);
        if (!t) abort();
        cum = t;
        cum_cap = nc;
    }
    for (size_t k = cum_done + 1; k <= (size_t)n; ++k) {
        seq_t v = A019444_a_vals[k];
        size_t c = 0;
        for (size_t i = 1; i < k; ++i)
            if (A019444_a_vals[i] < v) ++c;
        cum[k] = cum[k - 1] + (seq_t)c;
    }
    cum_done = (size_t)n;
    return cum[(size_t)n];
}
