/*
 * A086872  Triangle T(n, k) read by rows; given by [1, 2, 3, 4, 5, 6, ..]
 *          DELTA [1, 4, 9, 16, 25, 36, ...] where DELTA is the operator
 *          defined in A084938.
 * https://oeis.org/A086872
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn, tabl
 * Formula:   T(n,k) = [x^n y^k] of the continued fraction 1/(1 - w(1)x/(1 -
 *            w(2)x/(1 - w(3)x/...))), with w(j) = j + j^2*y. Equivalently, a
 *            weighted Dyck-path count: up step weight 1, down step from
 *            height j weight j + j^2*y. a(n) is the triangle read by rows
 * Range:     u8 n <= 10, u16 n <= 17, u32 n <= 39, u64 n <= 85, u128 n <= 221,
 *            big any n
 * Validated: full, pass, 10011 terms through n = 10010 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

static idx_t A086872_cached_row = (idx_t)-1;
static seq_t *A086872_cache = NULL;

static void A086872_compute_row(idx_t r)
{
    size_t H = (size_t)r + 2;
    size_t W = (size_t)r + 2;
    seq_t *cur = mem_new(seq_t, H * W);
    seq_t *nxt = mem_new(seq_t, H * W);
    cur[0] = (seq_t)1;
    size_t total = 2 * (size_t)r;
    for (size_t s = 0; s < total; ++s) {
        size_t lim = s < total - s ? s : total - s;
        size_t nlim = (s + 1) < (total - s - 1) ? (s + 1) : (total - s - 1);
        if (nlim > (size_t)r) nlim = (size_t)r;
        for (size_t h = 0; h <= nlim + 1 && h < H; ++h)
            for (size_t d = 0; d < W; ++d)
                nxt[h * W + d] = (seq_t)0;
        for (size_t h = 0; h <= lim && h <= (size_t)r; ++h) {
            for (size_t d = 0; d <= (size_t)r; ++d) {
                seq_t v = cur[h * W + d];
                if (v == (seq_t)0) continue;
                if (h + 1 <= (size_t)r)
                    nxt[(h + 1) * W + d] += v;
                if (h >= 1) {
                    seq_t jj = (seq_t)h;
                    nxt[(h - 1) * W + d] += jj * v;
                    if (d + 1 < W)
                        nxt[(h - 1) * W + d + 1] += jj * jj * v;
                }
            }
        }
        seq_t *t = cur; cur = nxt; nxt = t;
        /* clear stale heights beyond nlim in cur */
        for (size_t h = nlim + 2; h < H; ++h)
            for (size_t d = 0; d < W; ++d)
                cur[h * W + d] = (seq_t)0;
    }
    if (A086872_cache) { mem_free(A086872_cache); }
    A086872_cache = mem_new(seq_t, (size_t)r + 1);
    for (size_t k = 0; k <= (size_t)r; ++k)
        A086872_cache[k] = cur[k];
    A086872_cached_row = r;
    mem_free(cur);
    mem_free(nxt);
}

seq_t a(idx_t n)
{
    idx_t row = 0, cum = 0;
    while (cum + (row + 1) <= n) {
        cum += row + 1;
        ++row;
    }
    idx_t col = n - cum;
    if (A086872_cached_row != row)
        A086872_compute_row(row);
    return A086872_cache[col];
}
