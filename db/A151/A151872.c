/*
 * A151872  If A151871 is regarded as a triangle then the rows converge to
 *          this sequence.
 * https://oeis.org/A151872
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*A151871(n) + 2*A151871(n+1) (limit of rows of A151871
 *            triangle); A151871: a(0)=1, a(1)=0, a(2)=2, for n=2^i+j,
 *            0<=j<2^i: a(n)=2*a(j)+2*a(j+1), plus 1 if j=2^i-1
 * Range:     u8 n <= 26, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 60 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A151871_cache = NULL;
static bool *A151871_seen = NULL;
static size_t A151871_cap = 0;

static void A151871_ensure(idx_t n) {
    size_t needed = (size_t)n + 1;
    if (needed <= A151871_cap) return;
    size_t new_cap = needed;
    seq_t *c = mem_resize(seq_t, A151871_cache, new_cap);
    bool *s = (bool *)realloc(A151871_seen, new_cap * sizeof(bool));
    if (!c || !s) abort();
    A151871_cache = c;
    A151871_seen = s;
    for (size_t i = A151871_cap; i < new_cap; ++i) A151871_seen[i] = false;
    A151871_cap = new_cap;
}

static seq_t A151871_a(idx_t n) {
    if (n == 0) return (seq_t)1;
    if (n == 1) return (seq_t)0;
    if (n == 2) return (seq_t)2;
    A151871_ensure(n);
    if (A151871_seen[n]) return A151871_cache[n];
    unsigned i = 0;
    idx_t v = n;
    while (v >>= 1) ++i;
    idx_t pow2 = (idx_t)1 << i;
    idx_t j = n - pow2;
    seq_t r = (seq_t)2 * A151871_a(j) + (seq_t)2 * A151871_a(j + 1);
    if (j == pow2 - 1) r += (seq_t)1;
    A151871_ensure(n);
    A151871_cache[n] = r;
    A151871_seen[n] = true;
    return r;
}

seq_t a(idx_t n) {
    return (seq_t)2 * A151871_a(n) + (seq_t)2 * A151871_a(n + 1);
}
