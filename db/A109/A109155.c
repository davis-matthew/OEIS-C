/*
 * A109155  Column 2 of triangle A109152.
 * https://oeis.org/A109155
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n+2,2) where T = A109152: T(n,n)=1, T(n+1,n)=n+1,
 *            T(n,k) = Sum_{j=k..n-1} T(n-1,j)*T(j,k) for n>k+1
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 21, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 21 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *c2_tab = NULL;
static size_t c2_cap = 0;   /* rows 0..c2_cap-1 computed, stride c2_cap */

static void c2_build(size_t cap)
{
    if (c2_tab) mem_free(c2_tab);
    c2_tab = mem_new(seq_t, cap * cap);
    c2_cap = cap;
    for (size_t r = 0; r < cap; ++r) {
        c2_tab[r * cap + r] = 1;
        if (r == 0) continue;
        c2_tab[r * cap + (r - 1)] = (seq_t)r;
        if (r < 2) continue;
        for (size_t k = 0; k + 2 <= r; ++k) {
            seq_t s = 0;
            for (size_t j = k; j + 1 <= r; ++j)
                s += c2_tab[(r - 1) * cap + j] * c2_tab[j * cap + k];
            c2_tab[r * cap + k] = s;
        }
    }
}

seq_t a(idx_t n)
{
    size_t m = (size_t)n + 2;
    if (m >= c2_cap) {
        size_t cap = c2_cap ? c2_cap * 2 : 32;
        while (cap <= m) cap *= 2;
        c2_build(cap);
    }
    return c2_tab[m * c2_cap + 2];
}
