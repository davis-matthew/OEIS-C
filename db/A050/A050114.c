/*
 * A050114  Numbers k such that A050112(k) < A050112(k+1).
 * https://oeis.org/A050114
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that A050112(k) < A050112(k+1); A050112(1)=1,
 *            A050112(n)=floor(A050112(n-1)/4) if positive and not yet in
 *            sequence, else 6*A050112(n-1). Computed by direct scan
 * Range:     u8 n <= 6, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A050112_seq = NULL;
static idx_t A050112_size = 0;
static idx_t A050112_cap = 0;

static void A050112_ensure(idx_t m)
{
    if (A050112_cap < m + 16) {
        idx_t nc = (m + 16) * 2;
        seq_t *nb = mem_resize(seq_t, A050112_seq, nc);
        if (!nb) abort();
        A050112_seq = nb;
        A050112_cap = nc;
    }
    if (A050112_size == 0) {
        A050112_seq[0] = (seq_t)1;
        A050112_size = 1;
    }
    while (A050112_size < m) {
        seq_t prev = A050112_seq[A050112_size - 1];
        seq_t cand = prev / (seq_t)4;
        bool used = false;
        if (cand > (seq_t)0) {
            for (idx_t i = 0; i < A050112_size; ++i) {
                if (A050112_seq[i] == cand) { used = true; break; }
            }
        }
        A050112_seq[A050112_size++] = (used || cand == (seq_t)0) ? prev * (seq_t)6 : cand;
    }
}

static idx_t *res = NULL;
static idx_t res_size = 0;
static idx_t res_cap = 0;
static idx_t next_k = 1;

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (res_size < n) {
        idx_t k = next_k++;
        A050112_ensure(k + 1);
        if (A050112_seq[k - 1] < A050112_seq[k]) {
            if (res_size == res_cap) {
                idx_t nc = res_cap ? res_cap * 2 : 64;
                idx_t *nb = mem_resize(idx_t, res, nc);
                if (!nb) abort();
                res = nb;
                res_cap = nc;
            }
            res[res_size++] = k;
        }
    }
    return (seq_t)res[n - 1];
}
