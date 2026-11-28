/*
 * A123644  Where record values occur in A062039.
 * https://oeis.org/A123644
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index of the n-th strict record value of A062039, where
 *            A062039(0)=1; A062039(k+1) = A062039(k)-k if A062039(k)>k, else
 *            A062039(k)+A062039(A062039(k)). Computed by iterating A062039
 *            and recording the indices of new maxima
 * Range:     u8 n <= 21, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 52 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *r_vals = NULL;
static idx_t r_len = 0, r_cap = 0;
static idx_t *r_rec = NULL;
static idx_t r_nrec = 0, r_reccap = 0;
static seq_t r_max;

static void r_push_val(seq_t v)
{
    if (r_len >= r_cap) {
        idx_t nc = r_cap ? r_cap * 2 : 1024;
        seq_t *t = mem_resize(seq_t, r_vals, (size_t)nc);
        if (!t) exit(EXIT_FAILURE);
        r_vals = t;
        r_cap = nc;
    }
    r_vals[r_len++] = v;
}

static void r_push_rec(idx_t i)
{
    if (r_nrec >= r_reccap) {
        idx_t nc = r_reccap ? r_reccap * 2 : 64;
        idx_t *t = mem_resize(idx_t, r_rec, (size_t)nc);
        if (!t) exit(EXIT_FAILURE);
        r_rec = t;
        r_reccap = nc;
    }
    r_rec[r_nrec++] = i;
}

seq_t a(idx_t n)
{
    if (r_len == 0) {
        r_push_val((seq_t)1);
        r_max = (seq_t)1;
        r_push_rec(0);
    }
    while (r_nrec <= n) {
        idx_t pi = r_len - 1;
        seq_t prev = r_vals[pi];
        seq_t cur;
        if (prev > (seq_t)pi)
            cur = prev - (seq_t)pi;
        else
            cur = prev + r_vals[(idx_t)prev];
        idx_t i = r_len;
        r_push_val(cur);
        if (cur > r_max) {
            r_max = cur;
            r_push_rec(i);
        }
    }
    return (seq_t)r_rec[n];
}
