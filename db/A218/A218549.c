/*
 * A218549  Record values in A213726.
 * https://oeis.org/A218549
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A213726(A218548(n)); computed by scanning A213726
 *            (beanstalk leaf counts, memoized) and recording each strict new
 *            maximum
 * Range:     u8 n <= 18, u16 n <= 18, u32 n <= 18, u64 n <= 18, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 18 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

#define A218549_MAX_DEPTH 1000
#define A218549_MAX_T 64

static seq_t *A218549_cache = NULL;
static unsigned char *A218549_state = NULL;
static size_t A218549_cap = 0;

static void A218549_extend(size_t size) {
    if (size <= A218549_cap) return;
    size_t new_cap = A218549_cap ? A218549_cap : 1;
    while (new_cap < size) new_cap <<= 1;
    A218549_cache = mem_resize(seq_t, A218549_cache, new_cap);
    A218549_state = (unsigned char*)realloc(A218549_state, new_cap * sizeof(unsigned char));
    for (size_t i = A218549_cap; i < new_cap; ++i) {
        A218549_state[i] = 0;
        A218549_cache[i] = 0;
    }
    A218549_cap = new_cap;
}

static seq_t A218549_val(idx_t n, int depth) {
    if (n >= (idx_t)A218549_cap) A218549_extend((size_t)(n + 1));
    if (A218549_state[n] == 2) return A218549_cache[n];
    if (depth > A218549_MAX_DEPTH) {
        A218549_cache[n] = 0;
        A218549_state[n] = 2;
        return 0;
    }
    A218549_state[n] = 1;
    seq_t sum = 0;
    bool inf = false;
    int cc = 0;
    for (int t = 1; t <= A218549_MAX_T; ++t) {
        idx_t child = n + (idx_t)t;
        if (__builtin_popcountll((unsigned long long)child) != t) continue;
        seq_t v = A218549_val(child, depth + 1);
        if (v == 0) { inf = true; break; }
        sum += v;
        cc++;
    }
    seq_t r;
    if (inf) r = 0;
    else if (cc == 0) r = 1;
    else r = sum;
    A218549_cache[n] = r;
    A218549_state[n] = 2;
    return r;
}

static seq_t *A218549_recs = NULL;
static size_t A218549_nrecs = 0, A218549_reccap = 0;
static idx_t A218549_scan = 0;
static bool A218549_have = false;
static seq_t A218549_best = 0;

seq_t a(idx_t n) {
    if (n < 1) return 0;
    while (A218549_nrecs < (size_t)n) {
        seq_t v = A218549_val(A218549_scan, 0);
        if (!A218549_have || v > A218549_best) {
            A218549_have = true;
            A218549_best = v;
            if (A218549_nrecs >= A218549_reccap) {
                A218549_reccap = A218549_reccap ? A218549_reccap * 2 : 64;
                A218549_recs = mem_resize(seq_t, A218549_recs, A218549_reccap);
            }
            A218549_recs[A218549_nrecs++] = v;
        }
        A218549_scan++;
    }
    return A218549_recs[n - 1];
}
