/*
 * A185624  Triangle, read by rows, equal to the matrix square of triangle
 *          A185620.
 * https://oeis.org/A185624
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A185624 = T^2 (matrix square) read by rows, where T = A185620
 *            with T(n,0)=1 and T(n+1,k+1) = [T^3](n,k) - [T^2](n,k) + [n==k];
 *            T(0,0)=1
 * Range:     u8 n <= 20, u16 n <= 36, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t **A185624_rows = NULL;
static seq_t **A185624_c2 = NULL;
static seq_t **A185624_c3 = NULL;
static size_t A185624_cap = 0;
static size_t A185624_cnt = 0;

static void A185624_ensure(size_t need) {
    if (A185624_cap >= need) return;
    size_t nc = A185624_cap ? A185624_cap * 2 : 4;
    while (nc < need) nc *= 2;
    seq_t **t = (seq_t**)realloc(A185624_rows, nc * sizeof(seq_t*));
    if (!t) abort();
    A185624_rows = t;
    t = (seq_t**)realloc(A185624_c2, nc * sizeof(seq_t*));
    if (!t) abort();
    A185624_c2 = t;
    t = (seq_t**)realloc(A185624_c3, nc * sizeof(seq_t*));
    if (!t) abort();
    A185624_c3 = t;
    A185624_cap = nc;
}

static void A185624_build_row(size_t r) {
    A185624_ensure(r + 1);
    seq_t *row = mem_new(seq_t, r + 1);
    row[0] = (seq_t)1;
    if (r > 0) {
        for (size_t k = 0; k < r; ++k) {
            seq_t v = A185624_c3[r - 1][k] - A185624_c2[r - 1][k];
            if (r - 1 == k) v += (seq_t)1;
            row[k + 1] = v;
        }
    }
    A185624_rows[r] = row;

    seq_t *c2 = mem_new(seq_t, r + 1);
    for (size_t k = 0; k <= r; ++k) {
        seq_t s = (seq_t)0;
        for (size_t t = k; t <= r; ++t)
            s += A185624_rows[r][t] * A185624_rows[t][k];
        c2[k] = s;
    }
    A185624_c2[r] = c2;

    seq_t *c3 = mem_new(seq_t, r + 1);
    for (size_t k = 0; k <= r; ++k) {
        seq_t s = (seq_t)0;
        for (size_t p = k; p <= r; ++p)
            s += A185624_rows[r][p] * A185624_c2[p][k];
        c3[k] = s;
    }
    A185624_c3[r] = c3;
    A185624_cnt = r + 1;
}

seq_t a(idx_t n) {
    size_t row = 0;
    idx_t start = 0;
    while (start + (idx_t)row + 1 <= n) {
        start += (idx_t)row + 1;
        ++row;
    }
    size_t col = (size_t)(n - start);
    while (A185624_cnt <= row) A185624_build_row(A185624_cnt);
    return A185624_c2[row][col];
}
