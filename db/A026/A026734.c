/*
 * A026734  a(n) = Sum_{i=0..n} Sum_{j=0..n} T(i,j), T given by A026725.
 * https://oeis.org/A026734
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{r=0..n} Sum_{k=0..r} T(r,k), T = A026725 triangle:
 *            T(r,0)=T(r,r)=1; for 1<=k<=r-1, T(r,k) = T(r-1,k-1) + T(r-1,k) +
 *            (r odd and k=(r-1)/2 ? T(r-2,k-1) : 0)
 * Range:     u8 n <= 6, u16 n <= 14, u32 n <= 29, u64 n <= 60, u128 n <= 121,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A026734_p1 = NULL;
static seq_t *A026734_p2 = NULL;
static seq_t *A026734_p3 = NULL;
static seq_t *A026734_cum = NULL;
static size_t A026734_cap = 0;
static size_t A026734_cnt = 0;

seq_t a(idx_t n)
{
    size_t target = (size_t)n + 1;
    if (target > A026734_cap) {
        size_t nc = A026734_cap ? A026734_cap : 16;
        while (nc < target) nc *= 2;
        if (A026734_cap == 0) {
            A026734_p1 = mem_new(seq_t, nc + 1);
            A026734_p2 = mem_new(seq_t, nc + 1);
            A026734_p3 = mem_new(seq_t, nc + 1);
            A026734_cum = mem_new(seq_t, nc + 1);
        } else {
            A026734_p1 = mem_resize(seq_t, A026734_p1, nc + 1);
            A026734_p2 = mem_resize(seq_t, A026734_p2, nc + 1);
            A026734_p3 = mem_resize(seq_t, A026734_p3, nc + 1);
            A026734_cum = mem_resize(seq_t, A026734_cum, nc + 1);
        }
        A026734_cap = nc;
    }
    while (A026734_cnt < target) {
        size_t r = A026734_cnt;
        seq_t *nw = A026734_p3;
        nw[0] = (seq_t)1;
        nw[r] = (seq_t)1;
        for (size_t k = 1; k < r; ++k) {
            seq_t v = A026734_p1[k - 1] + A026734_p1[k];
            if ((r & 1U) != 0U && k == (r - 1) / 2)
                v += A026734_p2[k - 1];
            nw[k] = v;
        }
        seq_t s = 0;
        for (size_t k = 0; k <= r; ++k) s += nw[k];
        if (r > 0) s += A026734_cum[r - 1];
        A026734_cum[r] = s;
        seq_t *tmp = A026734_p2;
        A026734_p2 = A026734_p1;
        A026734_p1 = nw;
        A026734_p3 = tmp;
        A026734_cnt++;
    }
    return A026734_cum[(size_t)n];
}
