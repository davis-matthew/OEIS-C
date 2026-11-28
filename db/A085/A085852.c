/*
 * A085852  Triangle T(n, k) read by rows; given by [0, 1, 0, 2, 0, 3, 0, 4,
 *          ...] DELTA [1, 0, 2, 0, 2, 0, 3, 0, 2, 0, 4, 0, 2, 0, ...]
 *          (A000005 interspersed with 0's) where DELTA is Deléham's operator
 *          defined in A084938.
 * https://oeis.org/A085852
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   sum_{n,k} T(n,k) x^n y^k = 1/(1 - c1 x/(1 - c2 x/(1 - c3
 *            x/...))), with c_{2j} = j and c_{2j+1} = y*d(j+1). This is the
 *            Deléham DELTA continued fraction. Here T(n,k) is the weighted
 *            count of Dyck paths with n up-steps, where the y-power k is the
 *            number of up-steps to odd height. a(n) is the trian...
 * Range:     u8 n <= 23, u16 n <= 49, u32 n <= 111, u64 n <= 285,
 *            u128 n <= 792, big any n
 * Validated: full, pass, 10011 terms through n = 10010 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t A000005_a(idx_t n)
{
    seq_t result = 1;
    idx_t m = n;
    idx_t p;

    if (m == 0)
        return (seq_t)0;

    for (p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            unsigned e = 0;
            while (m % p == 0) {
                m /= p;
                e++;
            }
            result *= (seq_t)(e + 1);
        }
    }
    if (m > 1)
        result *= 2;
    return result;
}

static seq_t *g_rows = NULL;   /* row r, column k at g_rows[r*g_w + k] */
static idx_t g_nrows = 0;      /* rows 0..g_nrows-1 are valid */
static idx_t g_w = 0;

static void build_rows(idx_t N)
{
    idx_t W = N + 1;
    idx_t size = (N + 1) * W;
    idx_t u, d, k, i;
    seq_t *rows = mem_new(seq_t, size);
    seq_t *prev = mem_new(seq_t, size);
    seq_t *cur = mem_new(seq_t, size);

    for (i = 0; i < size; i++) { rows[i] = 0; prev[i] = 0; cur[i] = 0; }
    prev[0] = 1;
    rows[0] = 1;

    for (u = 1; u <= N; u++) {
        for (i = 0; i < size; i++) cur[i] = 0;
        for (d = 0; d <= u; d++) {
            seq_t *cd = cur + d * W;
            if (u - 1 >= d) {
                idx_t h = u - d;
                seq_t *pd = prev + d * W;
                if (h & 1) {
                    seq_t c = A000005_a((h + 1) / 2);
                    for (k = 0; k + 1 <= N && k < u; k++)
                        cd[k + 1] += c * pd[k];
                } else {
                    seq_t c = (seq_t)(h / 2);
                    for (k = 0; k < u; k++)
                        cd[k] += c * pd[k];
                }
            }
            if (d >= 1) {
                seq_t *cm = cur + (d - 1) * W;
                for (k = 0; k <= u; k++)
                    cd[k] += cm[k];
            }
        }
        for (k = 0; k <= u; k++)
            rows[u * W + k] = cur[u * W + k];
        {
            seq_t *t = prev; prev = cur; cur = t;
        }
    }

    mem_free(prev);
    mem_free(cur);
    if (g_rows) mem_free(g_rows);
    g_rows = rows;
    g_w = W;
    g_nrows = N + 1;
}

seq_t a(idx_t n)
{
    idx_t row = 0, cum = 0, col;
    while (cum + (row + 1) <= n) {
        cum += row + 1;
        row++;
    }
    col = n - cum;
    if (row >= g_nrows) {
        idx_t target = row;
        if (g_nrows > 0 && target < 2 * g_nrows) target = 2 * g_nrows;
        if (target < 16) target = 16;
        if (target > row + row / 2 + 16) target = row + row / 2 + 16;
        build_rows(target);
    }
    return g_rows[row * g_w + col];
}
