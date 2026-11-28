/*
 * A111342  BINOMIAL transform of A090351.
 * https://oeis.org/A111342
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} binomial(n,k)*A090351(k); G.f.
 *            A(x/(1-x))/(1-x), A = g.f. of A090351
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 10, u64 n <= 16, u128 n <= 27,
 *            big any n
 * Validated: full, pass, 391 terms through n = 390 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/mem.h"

static void A090351_ensure_capacity(seq_t **arr, size_t *cap, size_t needed)
{
    if (*cap < needed) {
        size_t new_cap = (*cap) ? (*cap) * 2 : 4;
        while (new_cap < needed) new_cap <<= 1;
        seq_t *tmp = mem_resize(seq_t, *arr, new_cap);
        if (!tmp) abort();
        if (new_cap > *cap)
            mem_set(tmp + *cap, 0, (new_cap - *cap) * sizeof(seq_t));
        *arr = tmp;
        *cap = new_cap;
    }
}

static seq_t A090351_a(idx_t n)
{
    static seq_t *a_seq      = NULL;
    static seq_t *conv2      = NULL;
    static size_t a_cap      = 0;
    static size_t conv2_cap  = 0;
    static seq_t cum_d       = 0;
    static size_t next_needed = 1;

    if (a_seq == NULL) {
        a_cap = 4;
        a_seq = mem_new(seq_t, a_cap);
        if (!a_seq) abort();
        mem_set(a_seq, 0, a_cap * sizeof(seq_t));

        conv2_cap = 4;
        conv2 = mem_new(seq_t, conv2_cap);
        if (!conv2) abort();
        mem_set(conv2, 0, conv2_cap * sizeof(seq_t));

        a_seq[0] = (seq_t)1;
        conv2[0] = (seq_t)1;
        cum_d = (seq_t)1;
        next_needed = 1;
    }

    while (next_needed <= (size_t)n) {
        idx_t k = (idx_t)next_needed;

        A090351_ensure_capacity(&a_seq,   &a_cap,   k + 1);
        A090351_ensure_capacity(&conv2,  &conv2_cap, 2 * k + 1);

        seq_t old_conv2_k = conv2[k];

        seq_t Q = (seq_t)0;
        seq_t binom = (seq_t)1;
        for (idx_t i = 1; i < k; ++i) {
            Q += conv2[i] * binom;
            binom = binom * (seq_t)(k - i) / (seq_t)i;
        }

        seq_t S = (seq_t)0;
        for (idx_t p = 0; p < k; ++p) {
            S += a_seq[p] * conv2[k - p];
        }

        seq_t a_k = old_conv2_k + Q + cum_d - S;
        a_seq[k] = a_k;

        conv2[k] = old_conv2_k + ((seq_t)2) * a_k;

        for (idx_t i = 1; i < k; ++i) {
            seq_t prod = a_k * a_seq[i];
            conv2[k + i] += prod + prod;
        }

        conv2[2 * k] += a_k * a_k;

        seq_t d_k = conv2[k] + Q;
        cum_d += d_k;

        ++next_needed;
    }

    return a_seq[(size_t)n];
}

seq_t a(idx_t n)
{
    size_t m = (size_t)n;
    seq_t *row = mem_new(seq_t, m + 1);
    if (!row) abort();
    row[0] = (seq_t)1;
    /* build Pascal row n additively (no overflow beyond true values) */
    for (size_t i = 1; i <= m; ++i) {
        row[i] = (seq_t)1;
        for (size_t j = i - 1; j >= 1; --j) {
            row[j] = row[j] + row[j - 1];
        }
    }
    seq_t sum = (seq_t)0;
    for (size_t k = 0; k <= m; ++k) {
        sum += row[k] * A090351_a((idx_t)k);
    }
    mem_free(row);
    return sum;
}
