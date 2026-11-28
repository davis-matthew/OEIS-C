/*
 * A050013  a(n) = position of n in A050012.
 * https://oeis.org/A050013
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of n in A050012, where A050012(1) = 1 and
 *            A050012(k) = floor(A050012(k-1)/2) if that is positive and not
 *            yet seen, else 7*A050012(k-1); computed by simulation
 * Range:     u8 none, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/mem.h"

#define A050013_HB 4096

static seq_t *A050013_terms = NULL;
static size_t *A050013_next = NULL;
static size_t A050013_head[A050013_HB];
static size_t A050013_len = 0;
static size_t A050013_cap = 0;

static size_t A050013_hash(seq_t v)
{
    return (size_t)(long long)(v % (seq_t)A050013_HB);
}

static void A050013_push(seq_t v)
{
    if (A050013_len == A050013_cap) {
        size_t nc = A050013_cap ? A050013_cap * 2 : 1024;
        seq_t *t = mem_resize(seq_t, A050013_terms, nc);
        size_t *nx = (size_t *)realloc(A050013_next, nc * sizeof(size_t));
        if (!t || !nx) abort();
        A050013_terms = t;
        A050013_next = nx;
        A050013_cap = nc;
    }
    size_t h = A050013_hash(v);
    A050013_terms[A050013_len] = v;
    A050013_next[A050013_len] = A050013_head[h];
    A050013_head[h] = A050013_len + 1;
    A050013_len++;
}

static bool A050013_seen(seq_t v)
{
    size_t i = A050013_head[A050013_hash(v)];
    while (i) {
        if (A050013_terms[i - 1] == v) return true;
        i = A050013_next[i - 1];
    }
    return false;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    seq_t target = (seq_t)n;

    if (A050013_len == 0) A050013_push((seq_t)1);

    /* look among already generated terms */
    size_t i = A050013_head[A050013_hash(target)];
    while (i) {
        if (A050013_terms[i - 1] == target) return (seq_t)(i);
        i = A050013_next[i - 1];
    }

    for (;;) {
        seq_t prev = A050013_terms[A050013_len - 1];
        seq_t cand = prev / (seq_t)2;
        seq_t nv;
        if (cand > (seq_t)0 && !A050013_seen(cand))
            nv = cand;
        else
            nv = prev * (seq_t)7;
        A050013_push(nv);
        if (nv == target) return (seq_t)A050013_len;
    }
}
