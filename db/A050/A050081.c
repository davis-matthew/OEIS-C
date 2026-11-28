/*
 * A050081  a(n)=position of n in A050080.
 * https://oeis.org/A050081
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of n in A050080, where A050080 has a(1)=1,
 *            a(2)=4, a(k) = floor(a(k-1)/3) if that is nonzero and not an
 *            earlier term, else 4*a(k-1). Computed by generating A050080 with
 *            a hash set until n appears
 * Range:     u8 n <= 10, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

#define A050081_P 1000003

static seq_t *A050081_terms = NULL;   /* 1-indexed */
static idx_t A050081_len = 0;
static idx_t A050081_cap = 0;
static idx_t *A050081_tab = NULL;     /* stores index, 0 = empty */

static idx_t A050081_slot(seq_t x)
{
    return (idx_t)(long long)(x % (seq_t)A050081_P);
}

/* returns index of x in terms, or 0 if absent */
static idx_t A050081_find(seq_t x)
{
    idx_t h = A050081_slot(x);
    while (A050081_tab[h] != 0) {
        if (A050081_terms[A050081_tab[h]] == x) return A050081_tab[h];
        h++;
        if (h >= (idx_t)A050081_P) h = 0;
    }
    return 0;
}

static void A050081_push(seq_t x)
{
    if (A050081_len + 1 >= A050081_cap) {
        idx_t nc = A050081_cap ? A050081_cap * 2 : 1024;
        seq_t *t = mem_new(seq_t, nc + 1);
        for (idx_t i = 1; i <= A050081_len; ++i) t[i] = A050081_terms[i];
        if (A050081_terms) mem_free(A050081_terms);
        A050081_terms = t;
        A050081_cap = nc;
    }
    A050081_len++;
    A050081_terms[A050081_len] = x;
    idx_t h = A050081_slot(x);
    while (A050081_tab[h] != 0) {
        h++;
        if (h >= (idx_t)A050081_P) h = 0;
    }
    A050081_tab[h] = A050081_len;
}

seq_t a(idx_t n)
{
    if (A050081_tab == NULL) {
        A050081_tab = mem_new(idx_t, (size_t)A050081_P);
        A050081_push((seq_t)1);
        A050081_push((seq_t)4);
    }
    for (;;) {
        idx_t p = A050081_find((seq_t)n);
        if (p != 0) return (seq_t)p;
        seq_t prev = A050081_terms[A050081_len];
        seq_t cand = prev / (seq_t)3;
        if (cand == 0 || A050081_find(cand) != 0)
            A050081_push(prev * (seq_t)4);
        else
            A050081_push(cand);
    }
}
