/*
 * A047031  Sum{T(i,n-i): i=0,1,...,n}, array T as in A047030.
 * https://oeis.org/A047031
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} T(i,n-i), T(h,k) = number of up/right
 *            lattice paths (0,0)->(h,k) whose steps never touch y=x/4 except
 *            at x=0 or x=h (A047030); computed by antidiagonal DP, T(0,0)=1
 * Range:     u8 n <= 9, u16 n <= 17, u32 n <= 32, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 32 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A047031_cur = 0;
static seq_t *A047031_sums = 0;
static idx_t A047031_cap = 0;
static idx_t A047031_d = 0;   /* current diagonal computed */

static void A047031_reset(idx_t cap)
{
    if (A047031_cur) mem_free(A047031_cur);
    if (A047031_sums) mem_free(A047031_sums);
    A047031_cap = cap;
    A047031_cur = mem_new(seq_t, (size_t)cap + 2);
    A047031_sums = mem_new(seq_t, (size_t)cap + 2);
    A047031_cur[0] = 1;
    A047031_sums[0] = 1;
    A047031_d = 0;
}

static void A047031_step(void)
{
    idx_t nd = A047031_d + 1;
    A047031_cur[nd] = 0;
    for (idx_t hh = nd + 1; hh-- > 0; ) {
        idx_t h = hh;
        idx_t k = nd - h;
        seq_t val = 0;
        if (h > 0) {
            idx_t lx = h - 1, ly = k;
            bool allowed = !(((lx != 0) || (ly != 0)) && (4 * ly == lx));
            if (allowed) val += A047031_cur[h - 1];
        }
        if (k > 0) {
            idx_t bx = h, by = k - 1;
            bool allowed = !(((bx != 0) || (by != 0)) && (4 * by == bx));
            if (allowed && !(h >= 4 * by + 1 && h <= 4 * by + 3))
                val += A047031_cur[h];
        }
        A047031_cur[h] = val;
    }
    seq_t s = 0;
    for (idx_t h = 0; h <= nd; h++) s += A047031_cur[h];
    A047031_d = nd;
    A047031_sums[nd] = s;
}

seq_t a(idx_t n)
{
    if (A047031_cur == 0 || n > A047031_cap) {
        idx_t cap = 2 * n + 16;
        if (cap < A047031_cap) cap = A047031_cap;
        A047031_reset(cap);
    }
    while (A047031_d < n) A047031_step();
    return A047031_sums[n];
}
