/*
 * A027038  Diagonal sum of right-justified array T given by A027023.
 * https://oeis.org/A027038
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n-k, 2*n-3*k), where T = A027023 (terms
 *            with 2n-3k < 0 are zero); T(r,0)=T(r,1)=T(r,2r)=1, T(r,2)=1 for
 *            r>=2, T(r,c)=T(r-1,c-3)+T(r-1,c-2)+T(r-1,c-1) for 3<=c<=2r-1
 * Range:     u8 n <= 7, u16 n <= 13, u32 n <= 24, u64 n <= 45, u128 n <= 86,
 *            big any n
 * Validated: full, pass, 751 terms through n = 750 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t **A027038_rows = NULL;
static size_t A027038_cap = 0;
static size_t A027038_count = 0;

static void A027038_ensure(idx_t up_to)
{
    if (A027038_count > (size_t)up_to) return;
    if (A027038_cap < (size_t)up_to + 1) {
        size_t nc = (size_t)up_to + 1;
        seq_t **nr = (seq_t **)malloc(nc * sizeof(seq_t *));
        if (!nr) exit(EXIT_FAILURE);
        for (size_t i = 0; i < A027038_count; ++i) nr[i] = A027038_rows[i];
        free(A027038_rows);
        A027038_rows = nr;
        A027038_cap = nc;
    }
    for (size_t i = A027038_count; i <= (size_t)up_to; ++i) {
        size_t len = 2 * i + 1;
        seq_t *row = mem_new(seq_t, len);
        row[0] = (seq_t)1;
        if (i >= 1) {
            row[1] = (seq_t)1;
            row[len - 1] = (seq_t)1;
        }
        if (i >= 2) {
            row[2] = (seq_t)1;
            seq_t *prev = A027038_rows[i - 1];
            for (size_t k = 3; k + 2 <= len; ++k)
                row[k] = prev[k - 3] + prev[k - 2] + prev[k - 1];
        }
        A027038_rows[i] = row;
    }
    A027038_count = (size_t)up_to + 1;
}

seq_t a(idx_t n)
{
    A027038_ensure(n);
    seq_t s = (seq_t)0;
    for (idx_t k = 0; k <= n && 3 * k <= 2 * n; ++k) {
        idx_t r = n - k;
        idx_t c = 2 * n - 3 * k;
        s += A027038_rows[r][c];
    }
    return s;
}
