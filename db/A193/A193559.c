/*
 * A193559  Augmentation of the triangular array |A123191|. See Comments.
 * https://oeis.org/A193559
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   Augmentation of |A123191| (rows p_n(x)=sum_k |T(n,k)| x^k): v_0
 *            = 1, v_1 = p_1, v_n(x) = p_n(x) + Sum_{k=1..n-1} [x^k]v_{n-1}(x)
 *            * x^k * p_{n-k}(x); a(n) is the coefficient list of v_0, v_1,
 *            ... read by rows
 * Range:     u8 n <= 18, u16 n <= 42, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 52 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

/* |A123191| entry at row m, column j (0 <= j <= m) */
static seq_t A123191_abs(idx_t m, idx_t j)
{
    if (m <= 1) return (seq_t)1;
    if (j == 0 || j == m) return (seq_t)1;
    return (seq_t)3;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    idx_t start = 0;
    while (start + r + 1 <= n) {
        start += r + 1;
        r++;
    }
    idx_t c = n - start;

    seq_t *prev = mem_new(seq_t, (size_t)r + 2);
    seq_t *cur = mem_new(seq_t, (size_t)r + 2);
    prev[0] = 1;
    for (idx_t row = 1; row <= r; row++) {
        for (idx_t j = 0; j <= row; j++) {
            seq_t s = A123191_abs(row, j);
            idx_t kmax = (j < row - 1) ? j : (row - 1);
            for (idx_t k = 1; k <= kmax; k++)
                s += prev[k] * A123191_abs(row - k, j - k);
            cur[j] = s;
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t res = prev[c];
    mem_free(prev);
    mem_free(cur);
    return res;
}
