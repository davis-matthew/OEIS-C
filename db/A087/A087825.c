/*
 * A087825  a(n) = number of times n occurs in A087823.
 * https://oeis.org/A087825
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of i with A087823(i) = n, where A087823(1) =
 *            A087823(2) = 1, A087823(i) = A087823(A087823(A087823(i-2))) +
 *            A087823(i - A087823(i-2)). Computed by generating A087823 far
 *            past the region where value n occurs and counting
 * Range:     u8 n <= 94, u16 n <= 94, u32 n <= 94, u64 n <= 94, u128 n <= 94,
 *            big any n
 * Validated: partial, pass, 94 terms through n = 94 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static idx_t *A087825_t = NULL;
static idx_t A087825_cap = 0;
static idx_t A087825_have = 0;
static bool A087825_dead = false;

static void A087825_extend(idx_t m)
{
    if (m <= A087825_have || A087825_dead)
        return;
    if (m + 1 > A087825_cap) {
        idx_t nc = A087825_cap ? A087825_cap : 1024;
        while (nc < m + 1)
            nc *= 2;
        idx_t *p = (idx_t *)realloc(A087825_t, (size_t)nc * sizeof(idx_t));
        if (!p)
            abort();
        A087825_t = p;
        A087825_cap = nc;
    }
    for (idx_t i = A087825_have + 1; i <= m; i++) {
        if (i <= 2) {
            A087825_t[i] = 1;
        } else {
            idx_t v = A087825_t[i - 2];
            if (v < 1 || v >= i) { A087825_dead = true; return; }
            idx_t w = A087825_t[v];
            if (w < 1 || w >= i) { A087825_dead = true; return; }
            A087825_t[i] = A087825_t[w] + A087825_t[i - v];
        }
        A087825_have = i;
    }
}

seq_t a(idx_t n)
{
    if (n < 1)
        return 0;
    idx_t m = 2000 * n + 10000;
    A087825_extend(m);
    idx_t lim = m < A087825_have ? m : A087825_have;
    idx_t c = 0;
    for (idx_t i = 1; i <= lim; i++)
        if (A087825_t[i] == n)
            c++;
    return (seq_t)c;
}
