/*
 * A132844  Triangle, read by rows, where T(n,k) = {T^[(n+k)/2]}( [(n+k)/2],
 *          k) for n>=k>=0, so that antidiagonal {2n} equals row n of T^n for
 *          n>=0 and odd antidiagonals equal even antidiagonals.
 * https://oeis.org/A132844
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = A132845( floor((r+k)/2), k ) where n = r(r+1)/2 + k,
 *            0<=k<=r; A132845(n,k) = [A132844^n](n,k), A132844(r,k) =
 *            a-triangle itself, diagonal = 1
 * Range:     u8 n <= 45, u16 n <= 120, u32 n <= 325, u64 n <= 946,
 *            u128 n <= 1274, big any n
 * Validated: full, pass, 1275 terms through n = 1274 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t **A132844_T = NULL;
static idx_t A132844_rows = 0;

static void A132844_ensure(idx_t max_row) {
    if (max_row < A132844_rows)
        return;
    A132844_T = (seq_t **)realloc(A132844_T, (size_t)(max_row + 1) * sizeof(seq_t *));
    for (idx_t i = A132844_rows; i <= max_row; ++i)
        A132844_T[i] = NULL;

    for (idx_t n = A132844_rows; n <= max_row; ++n) {
        seq_t *row = mem_new(seq_t, (size_t)(n + 1));
        seq_t *cur = mem_new(seq_t, (size_t)(n + 1));
        seq_t *nxt = mem_new(seq_t, (size_t)(n + 1));
        cur[n] = 1;
        for (idx_t step = 1; step <= n; ++step) {
            for (idx_t j = 0; j <= n; ++j)
                nxt[j] = 0;
            for (idx_t i = 0; i <= n; ++i) {
                if (cur[i] == 0)
                    continue;
                for (idx_t j = 0; j <= i; ++j) {
                    seq_t Aij;
                    if (j == i)
                        Aij = 1;
                    else
                        Aij = A132844_T[(i + j) / 2][j];
                    if (Aij == 0)
                        continue;
                    nxt[j] = nxt[j] + cur[i] * Aij;
                }
            }
            seq_t *tmp = cur;
            cur = nxt;
            nxt = tmp;
        }
        for (idx_t k = 0; k <= n; ++k)
            row[k] = cur[k];
        mem_free(cur);
        mem_free(nxt);
        A132844_T[n] = row;
    }
    A132844_rows = max_row + 1;
}

seq_t a(idx_t n) {
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        ++r;
    idx_t k = n - r * (r + 1) / 2;
    idx_t m = (r + k) / 2;
    A132844_ensure(m);
    return A132844_T[m][k];
}
