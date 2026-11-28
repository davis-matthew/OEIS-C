/*
 * A152808  Column 3 of triangle A152798; a(n) = A152798(n+3,3).
 * https://oeis.org/A152808
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A152798(n+3,3), where T(n,k) = Sum_{j=0..k}
 *            C(k,j)*T(n-1,j+k) for n>k>0, T(n,0)=T(n,n)=1
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 16, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A152808_calc(idx_t n)
{
    idx_t N = n + 3;
    size_t W = (size_t)N + 1;

    /* Pascal triangle (wraps harmlessly in fixed-width seq_t) */
    seq_t *C = mem_new(seq_t, W * W);
    for (size_t i = 0; i < W; ++i) {
        C[i * W] = 1;
        for (size_t j = 1; j <= i; ++j) {
            seq_t v = C[(i - 1) * W + (j - 1)];
            if (j <= i - 1) v += C[(i - 1) * W + j];
            C[i * W + j] = v;
        }
    }

    seq_t *prev = mem_new(seq_t, W + 1);
    seq_t *cur  = mem_new(seq_t, W + 1);
    prev[0] = 1;

    for (idx_t r = 1; r <= N; ++r) {
        idx_t cap = r;
        if (N - r < 40) {
            idx_t c2 = ((idx_t)3) << (N - r);
            if (c2 < cap) cap = c2;
        }
        idx_t w = cap;
        for (idx_t k = 0; k <= w; ++k) cur[k] = 0;
        cur[0] = 1;
        if (r <= w) cur[r] = 1;
        idx_t kmax = (w < r - 1) ? w : (r - 1);
        for (idx_t k = 1; k <= kmax; ++k) {
            seq_t sum = 0;
            for (idx_t j = 0; j <= k; ++j) {
                idx_t m = j + k;
                if (m > r - 1) break;
                sum += C[(size_t)k * W + (size_t)j] * prev[m];
            }
            cur[k] = sum;
        }
        seq_t *t = prev; prev = cur; cur = t;
    }

    seq_t res = prev[3];
    mem_free(C);
    mem_free(prev);
    mem_free(cur);
    return res;
}

seq_t a(idx_t n)
{
    return A152808_calc(n);
}
