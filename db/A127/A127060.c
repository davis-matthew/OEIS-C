/*
 * A127060  Row sums of triangle A127058.
 * https://oeis.org/A127060
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} A127058(n,k), where T(n,k) =
 *            Sum_{j=0..n-k-1} T(j+k,k)*T(n-j,k+1) for n > k >= 0, T(n,n) =
 *            n+1
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 9, u64 n <= 16, u128 n <= 27,
 *            big any n
 * Validated: full, pass, 401 terms through n = 400 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *g_tri = NULL;   /* flat triangle, row r starts at r(r+1)/2 */
static seq_t *g_sum = NULL;   /* row sums */
static idx_t g_rows = 0;      /* rows computed */

#define TIDX(r, c) ((size_t)(r) * ((size_t)(r) + 1) / 2 + (size_t)(c))

static void A127060_compute(idx_t r)
{
    if (r < g_rows) return;
    size_t newrows = (size_t)r + 1;
    if (g_tri == NULL) {
        g_tri = mem_new(seq_t, newrows * (newrows + 1) / 2);
        g_sum = mem_new(seq_t, newrows);
    } else {
        g_tri = mem_resize(seq_t, g_tri, newrows * (newrows + 1) / 2);
        g_sum = mem_resize(seq_t, g_sum, newrows);
    }
    for (idx_t n = g_rows; n <= r; ++n) {
        g_tri[TIDX(n, n)] = (seq_t)n + 1;
        seq_t total = g_tri[TIDX(n, n)];
        for (idx_t kk = n; kk-- > 0; ) {
            seq_t s = 0;
            idx_t lim = n - kk - 1;
            for (idx_t j = 0; j <= lim; ++j) {
                s += g_tri[TIDX(j + kk, kk)] * g_tri[TIDX(n - j, kk + 1)];
            }
            g_tri[TIDX(n, kk)] = s;
            total += s;
        }
        g_sum[n] = total;
    }
    g_rows = r + 1;
}

seq_t a(idx_t n)
{
    A127060_compute(n);
    return g_sum[n];
}
