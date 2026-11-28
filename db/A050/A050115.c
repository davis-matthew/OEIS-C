/*
 * A050115  Numbers k such that A050112(k) > A050112(k+1).
 * https://oeis.org/A050115
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that A050112(k) > A050112(k+1); A050112(1)=1,
 *            A050112(m) = floor(A050112(m-1)/4) if positive and unused, else
 *            6*A050112(m-1); found by direct generation and scan
 * Range:     u8 n <= 4, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A050115_t = NULL;
static idx_t A050115_tsize = 0, A050115_tcap = 0;
static idx_t *A050115_ks = NULL;
static idx_t A050115_ksize = 0, A050115_kcap = 0;

static void A050115_push_term(seq_t v)
{
    if (A050115_tsize == A050115_tcap) {
        idx_t nc = A050115_tcap ? A050115_tcap * 2 : 64;
        seq_t *nb = mem_resize(seq_t, A050115_t, nc);
        if (!nb) abort();
        A050115_t = nb;
        A050115_tcap = nc;
    }
    A050115_t[A050115_tsize++] = v;
}

static void A050115_push_k(idx_t k)
{
    if (A050115_ksize == A050115_kcap) {
        idx_t nc = A050115_kcap ? A050115_kcap * 2 : 64;
        idx_t *nb = mem_resize(idx_t, A050115_ks, nc);
        if (!nb) abort();
        A050115_ks = nb;
        A050115_kcap = nc;
    }
    A050115_ks[A050115_ksize++] = k;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (A050115_tsize == 0) A050115_push_term((seq_t)1);
    while (A050115_ksize < n) {
        seq_t prev = A050115_t[A050115_tsize - 1];
        seq_t cand = prev / (seq_t)4;
        bool used = false;
        if (cand > (seq_t)0) {
            for (idx_t i = 0; i < A050115_tsize; ++i) {
                if (A050115_t[i] == cand) { used = true; break; }
            }
        }
        seq_t next = (used || cand == (seq_t)0) ? prev * (seq_t)6 : cand;
        A050115_push_term(next);
        if (prev > next) A050115_push_k(A050115_tsize - 1);
    }
    return (seq_t)A050115_ks[n - 1];
}
