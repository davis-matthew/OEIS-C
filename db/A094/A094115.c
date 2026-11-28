/*
 * A094115  Partial sums of A093347.
 * https://oeis.org/A094115
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} b(k), where b = A093347: b(1) = 0, b(k) = w
 *            - b(k-w) with w = 3^floor(log_3(k-1)) for k >= 2
 * Range:     u8 n <= 33, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A094115_b = NULL;
static seq_t *A094115_s = NULL;
static size_t A094115_cap = 0;
static size_t A094115_done = 0;

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    if (N == 0) return (seq_t)0;

    if (A094115_b == NULL) {
        A094115_cap = 16;
        A094115_b = mem_new(seq_t, A094115_cap);
        A094115_s = mem_new(seq_t, A094115_cap);
        A094115_b[1] = (seq_t)0;
        A094115_s[1] = (seq_t)0;
        A094115_done = 1;
    }
    if (N >= A094115_cap) {
        size_t nc = A094115_cap * 2;
        while (N >= nc) nc *= 2;
        A094115_b = mem_resize(seq_t, A094115_b, nc);
        A094115_s = mem_resize(seq_t, A094115_s, nc);
        A094115_cap = nc;
    }
    for (size_t i = A094115_done + 1; i <= N; ++i) {
        size_t w = 1;
        while (w * 3 <= i - 1) w *= 3;
        A094115_b[i] = (seq_t)w - A094115_b[i - w];
        A094115_s[i] = A094115_s[i - 1] + A094115_b[i];
    }
    if (N > A094115_done) A094115_done = N;
    return A094115_s[N];
}
