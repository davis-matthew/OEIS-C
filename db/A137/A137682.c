/*
 * A137682  Left border of triangle A137680.
 * https://oeis.org/A137682
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1; a(n) = sum of all terms in rows 1..n-1 of triangle
 *            A137680, where T(n,1) = a(n), T(n,k) = T(n-1,k-1) - T(n-k,k-1)
 *            for k>1 (zero outside the triangle)
 * Range:     u8 n <= 8, u16 n <= 14, u32 n <= 27, u64 n <= 30, u128 n <= 30,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 30 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A137682_tri = NULL;
static size_t A137682_cap = 0;
static idx_t A137682_rows = 0;
static seq_t A137682_cum = 0;

static idx_t A137682_pos(idx_t r, idx_t c)
{
    return r * (r - 1) / 2 + (c - 1);
}

static void A137682_ensure(idx_t n)
{
    while (A137682_rows < n) {
        idx_t r = A137682_rows + 1;
        size_t need = (size_t)(r * (r + 1) / 2);
        if (need > A137682_cap) {
            size_t nc = A137682_cap ? A137682_cap * 2 : 64;
            while (nc < need) nc *= 2;
            A137682_tri = mem_resize(seq_t, A137682_tri, nc);
            A137682_cap = nc;
        }
        seq_t row_sum = 0;
        seq_t left = (r == 1) ? (seq_t)1 : A137682_cum;
        A137682_tri[A137682_pos(r, 1)] = left;
        row_sum += left;
        for (idx_t k = 2; k <= r; ++k) {
            seq_t v1 = A137682_tri[A137682_pos(r - 1, k - 1)];
            seq_t v2 = 0;
            if (r - k >= 1 && r - k >= k - 1)
                v2 = A137682_tri[A137682_pos(r - k, k - 1)];
            seq_t v = v1 - v2;
            A137682_tri[A137682_pos(r, k)] = v;
            row_sum += v;
        }
        A137682_cum += row_sum;
        A137682_rows = r;
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    A137682_ensure(n);
    return A137682_tri[A137682_pos(n, 1)];
}
