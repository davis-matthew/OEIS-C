/*
 * A132848  Column 2 of triangle A132845.
 * https://oeis.org/A132848
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A132845(n+2, 2), where row m of triangle A132845 is row m
 *            of A132844^m, and A132844(i,j) = A132845(floor((i+j)/2), j) for
 *            i>j, A132844(i,i) = 1
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 11, u64 n <= 19, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 19 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t **A132848_T = NULL;
static idx_t A132848_rows = 0;

static void A132848_ensure(idx_t max_row) {
    if (max_row < A132848_rows)
        return;
    A132848_T = (seq_t **)realloc(A132848_T, (size_t)(max_row + 1) * sizeof(seq_t *));
    for (idx_t i = A132848_rows; i <= max_row; ++i)
        A132848_T[i] = NULL;

    for (idx_t m = A132848_rows; m <= max_row; ++m) {
        seq_t *row = mem_new(seq_t, (size_t)(m + 1));
        if (m >= 2) {
            seq_t *cur = mem_new(seq_t, (size_t)(m + 1));
            seq_t *nxt = mem_new(seq_t, (size_t)(m + 1));
            cur[m] = 1;
            for (idx_t step = 1; step <= m; ++step) {
                for (idx_t j = 2; j <= m; ++j)
                    nxt[j] = 0;
                for (idx_t i = 2; i <= m; ++i) {
                    if (cur[i] == 0)
                        continue;
                    for (idx_t j = 2; j <= i; ++j) {
                        if (j == i) {
                            nxt[j] = nxt[j] + cur[i];
                        } else {
                            seq_t Aij = A132848_T[(i + j) / 2][j];
                            if (Aij == 0)
                                continue;
                            nxt[j] = nxt[j] + cur[i] * Aij;
                        }
                    }
                }
                seq_t *tmp = cur;
                cur = nxt;
                nxt = tmp;
            }
            for (idx_t k = 2; k <= m; ++k)
                row[k] = cur[k];
            mem_free(cur);
            mem_free(nxt);
        }
        A132848_T[m] = row;
    }
    A132848_rows = max_row + 1;
}

seq_t a(idx_t n) {
    A132848_ensure(n + 2);
    return A132848_T[n + 2][2];
}
