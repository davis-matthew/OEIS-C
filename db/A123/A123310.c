/*
 * A123310  Row sums of triangle A123305.
 * https://oeis.org/A123310
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k), where T(n,n)=1 and T(n,k) =
 *            (k+1)*Sum_{j=k..n-1} T(n-1,j)*T(j,k) for n>k>=0 (triangle
 *            A123305). a(0)=1
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 10, u64 n <= 17, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 18 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

/* Each stored row i has i+2 entries: T(i,0..i) followed by the row sum. */
static seq_t **g_rows = NULL;
static idx_t g_len = 0;
static idx_t g_cap = 0;

static void ensure_rows_a123310(idx_t r)
{
    if (g_len > r) return;
    if (g_cap < r + 1) {
        idx_t nc = g_cap ? g_cap : 8;
        while (nc < r + 1) nc *= 2;
        seq_t **t = (seq_t **)realloc(g_rows, (size_t)nc * sizeof(seq_t *));
        if (!t) exit(1);
        g_rows = t;
        g_cap = nc;
    }
    for (idx_t i = g_len; i <= r; ++i) {
        seq_t *row = mem_new(seq_t, (size_t)(i + 2));
        g_rows[i] = row;
        if (i == 0) {
            row[0] = 1;
            row[1] = 1;
            g_len = 1;
            continue;
        }
        seq_t *prev = g_rows[i - 1];
        seq_t total = 0;
        for (idx_t k = 0; k < i; ++k) {
            seq_t s = 0;
            for (idx_t j = k; j < i; ++j)
                s += prev[j] * g_rows[j][k];
            s *= (seq_t)(k + 1);
            row[k] = s;
            total += s;
        }
        row[i] = 1;
        total += 1;
        row[i + 1] = total;
        g_len = i + 1;
    }
}

seq_t a(idx_t n)
{
    ensure_rows_a123310(n);
    return g_rows[n][n + 1];
}
