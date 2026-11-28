/*
 * A132849  Column 3 of triangle A132845.
 * https://oeis.org/A132849
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A132845(n+3,3) = T(n+3,3), where T is A132845: row m of T
 *            is row m of A^m, with A(i,j) = T(floor((i+j)/2), j) for i>j,
 *            A(i,i) = 1
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 10, u64 n <= 18, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 18 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t **A132849_T = NULL;
static idx_t A132849_rows = 0;

static void A132849_ensure(idx_t max_row) {
    if (max_row < A132849_rows)
        return;

    A132849_T = (seq_t **)realloc(A132849_T, (size_t)(max_row + 1) * sizeof(seq_t *));
    for (idx_t i = A132849_rows; i <= max_row; ++i)
        A132849_T[i] = NULL;

    for (idx_t n = A132849_rows; n <= max_row; ++n) {
        seq_t *row = mem_new(seq_t, (n + 1));
        seq_t *cur = mem_new(seq_t, (n + 1));
        seq_t *nxt = mem_new(seq_t, (n + 1));
        for (idx_t j = 0; j <= n; ++j) {
            row[j] = 0;
            cur[j] = 0;
            nxt[j] = 0;
        }
        cur[n] = 1;

        for (idx_t step = 1; step <= n; ++step) {
            for (idx_t i = 0; i <= n; ++i) {
                if (cur[i] == 0)
                    continue;
                for (idx_t j = 0; j <= i; ++j) {
                    seq_t Aij;
                    if (j == i)
                        Aij = 1;
                    else
                        Aij = A132849_T[(i + j) / 2][j];
                    if (Aij == 0)
                        continue;
                    nxt[j] = nxt[j] + cur[i] * Aij;
                }
            }
            seq_t *tmp = cur;
            cur = nxt;
            nxt = tmp;
            for (idx_t j = 0; j <= n; ++j)
                nxt[j] = 0;
        }

        for (idx_t k = 0; k <= n; ++k)
            row[k] = cur[k];

        mem_free(cur);
        mem_free(nxt);
        A132849_T[n] = row;
    }

    A132849_rows = max_row + 1;
}

seq_t a(idx_t n) {
    A132849_ensure(n + 3);
    return A132849_T[n + 3][3];
}
