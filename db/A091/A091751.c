/*
 * A091751  Alternating row sums of array A091747 (generalized Stirling2 array
 *          (7,2)).
 * https://oeis.org/A091751
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, easy
 * Formula:   a(n) = Sum_{k=2..2n} (-1)^k * A091747(n,k), where A091747(1,2) =
 *            1 and A091747(n,k) = (5(n-1)+k)(5(n-1)+k-1)*A091747(n-1,k) +
 *            2(5(n-1)+k-1)*A091747(n-1,k-1) + A091747(n-1,k-2)
 * Range:     i8 n <= 2, i16 n <= 3, i32 n <= 5, i64 n <= 8, i128 n <= 13,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 13 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    size_t sz = (size_t)(2 * n + 3);
    seq_t *prev = mem_new(seq_t, sz);
    seq_t *curr = mem_new(seq_t, sz);
    prev[2] = 1;
    for (idx_t row = 2; row <= n; ++row) {
        seq_t M = (seq_t)(row - 1) * 5;
        for (idx_t j = 2; j <= 2 * row; ++j) {
            seq_t mj = M + (seq_t)j;
            seq_t t = mj * (mj - 1) * prev[j];
            t += 2 * (mj - 1) * prev[j - 1];
            t += prev[j - 2];
            curr[j] = t;
        }
        seq_t *tmp = prev; prev = curr; curr = tmp;
    }
    seq_t s = 0;
    for (idx_t k = 2; k <= 2 * n; ++k) {
        if ((k & 1) == 0) s += prev[k];
        else s -= prev[k];
    }
    mem_free(prev);
    mem_free(curr);
    return s;
}
