/*
 * A161223  Lengths of successive runs in A116909.
 * https://oeis.org/A161223
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = length of the n-th run of equal consecutive terms in
 *            A116909 (computed by generating A116909 from its seed with
 *            curling numbers and counting runs)
 * Range:     u8 n <= 280, u16 n <= 280, u32 n <= 280, u64 n <= 280,
 *            u128 n <= 280, big any n
 * Validated: full, pass, 280 terms through n = 280 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A161223_t = NULL;
static size_t A161223_len = 0, A161223_cap = 0;
static seq_t *A161223_r = NULL;
static size_t A161223_rlen = 0, A161223_rcap = 0;
static size_t A161223_cur = 0;
static int A161223_init = 0;

static void A161223_push_run(size_t v)
{
    if (A161223_rlen >= A161223_rcap) {
        size_t nc = A161223_rcap ? A161223_rcap * 2 : 64;
        A161223_r = mem_resize(seq_t, A161223_r, nc);
        A161223_rcap = nc;
    }
    A161223_r[A161223_rlen++] = (seq_t)v;
}

static void A161223_append(seq_t v)
{
    if (A161223_len >= A161223_cap) {
        size_t nc = A161223_cap ? A161223_cap * 2 : 128;
        A161223_t = mem_resize(seq_t, A161223_t, nc);
        A161223_cap = nc;
    }
    if (A161223_len > 0 && A161223_t[A161223_len - 1] == v) {
        A161223_cur++;
    } else {
        if (A161223_len > 0) A161223_push_run(A161223_cur);
        A161223_cur = 1;
    }
    A161223_t[A161223_len++] = v;
}

static size_t A161223_curling(void)
{
    size_t len = A161223_len;
    size_t best = 1;
    for (size_t d = 1; d <= len; ++d) {
        size_t pos = len, k = 0;
        while (pos >= 2 * d) {
            size_t i1 = pos - 2 * d, i2 = pos - d;
            int same = 1;
            for (size_t j = 0; j < d; ++j) {
                if (!(A161223_t[i1 + j] == A161223_t[i2 + j])) { same = 0; break; }
            }
            if (!same) break;
            ++k;
            pos -= d;
        }
        if (k + 1 > best) best = k + 1;
    }
    return best;
}

seq_t a(idx_t n)
{
    if (!A161223_init) {
        static const int seed[] = {2,3,2,2,3,2,2,3,2,3,2,2,2,3,2,3,2,2,3,2,2,3,2};
        for (size_t i = 0; i < sizeof(seed) / sizeof(seed[0]); ++i)
            A161223_append((seq_t)seed[i]);
        A161223_init = 1;
    }
    if (n == 0) return (seq_t)0;
    size_t want = (size_t)n;
    while (A161223_rlen < want) {
        size_t c = A161223_curling();
        A161223_append((seq_t)c);
    }
    return A161223_r[want - 1];
}
