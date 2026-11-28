/*
 * A088969  Triangle T(n,k), read by rows, given by A000290 DELTA [1, 2, 6, 5,
 *          11, 8, 16, 11, 21, 14, 26, 17, 31, 20, 36, ...] where DELTA is the
 *          operator defined in A084938.
 * https://oeis.org/A088969
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn, tabl
 * Formula:   T(n,k) = [x^n y^k] 1/(1 - c(1)*x/(1 - c(2)*x/(1 -
 *            c(3)*x/(...)))), where c(h) = A000290(h-1) + y*B(h) and B =
 *            1,2,6,5,11,8,16,11,21,14,... (B(h) = 5*i/2+1 for even i=h-1,
 *            3*(i-1)/2+2 for odd i). Computed as a weighted Dyck-path DP in
 *            polynomials of y; the triangle is read by rows
 * Range:     u8 n <= 11, u16 n <= 22, u32 n <= 35, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 35 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *tri_cached = NULL;
static idx_t tri_cached_row = (idx_t)(-1);

static seq_t tri_B(idx_t h)
{
    idx_t i = h - 1;
    if ((i & 1) == 0) return (seq_t)5 * (seq_t)(i / 2) + 1;
    return (seq_t)3 * (seq_t)((i - 1) / 2) + 2;
}

static void tri_compute_row(idx_t r)
{
    idx_t H = r + 2;
    idx_t D = r + 2;
    seq_t *cur = mem_new(seq_t, (size_t)(H * D));
    seq_t *nxt = mem_new(seq_t, (size_t)(H * D));
    cur[0] = 1;
    for (idx_t s = 0; s < 2 * r; s++) {
        for (idx_t i = 0; i < H * D; i++) nxt[i] = 0;
        idx_t rem = 2 * r - s;
        for (idx_t h = 0; h <= r && h <= s; h++) {
            if (h > rem) break;
            seq_t *src = cur + h * D;
            /* up step */
            if (h + 1 <= r && h + 1 <= rem - 1) {
                seq_t *dst = nxt + (h + 1) * D;
                for (idx_t d = 0; d < D; d++) dst[d] += src[d];
            }
            /* down step with weight (h-1)^2 + y*B(h) */
            if (h >= 1) {
                seq_t A = (seq_t)(h - 1) * (seq_t)(h - 1);
                seq_t B = tri_B(h);
                seq_t *dst = nxt + (h - 1) * D;
                for (idx_t d = 0; d < D; d++) {
                    dst[d] += src[d] * A;
                    if (d + 1 < D) dst[d + 1] += src[d] * B;
                }
            }
        }
        seq_t *t = cur; cur = nxt; nxt = t;
    }
    if (tri_cached) mem_free(tri_cached);
    tri_cached = mem_new(seq_t, (size_t)(r + 1));
    for (idx_t k = 0; k <= r; k++) tri_cached[k] = cur[k];
    tri_cached_row = r;
    mem_free(cur);
    mem_free(nxt);
}

seq_t a(idx_t n)
{
    idx_t row = 0, cum = 0;
    while (cum + (row + 1) <= n) {
        cum += row + 1;
        row++;
    }
    idx_t col = n - cum;
    if (tri_cached_row != row) tri_compute_row(row);
    return tri_cached[col];
}
