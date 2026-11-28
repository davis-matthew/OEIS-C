/*
 * A179749  Subsequence of A179748. Equals A179748 beginning at the second
 *          column.
 * https://oeis.org/A179749
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A179749(n) = T(r+1,c+1) where n is the c-th entry of row r of
 *            this table and T is A179748: T(n,1)=1, T(n,k)=Sum_{i=1..k-1}
 *            T(n-i,k-1) for k>1, with T(n,k)=0 for k>n
 * Range:     u8 n <= 71, u16 n <= 84, u32 n <= 84, u64 n <= 84, u128 n <= 84,
 *            big any n
 * Validated: partial, pass, 84 terms through n = 84 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t row = 1;
    while (row * (row + 1) / 2 < n) ++row;
    idx_t col = n - (row - 1) * row / 2;   /* 1-based, 1..row */

    size_t R = (size_t)row + 1;            /* need T(R, col+1) */
    size_t W = R + 1;
    seq_t *T = mem_new(seq_t, W * W);

    for (size_t r = 1; r <= R; ++r) {
        T[r * W + 1] = 1;
        for (size_t k = 2; k <= r; ++k) {
            seq_t sum = 0;
            for (size_t i = 1; i < k; ++i) {
                if (r - i >= k - 1)
                    sum += T[(r - i) * W + (k - 1)];
            }
            T[r * W + k] = sum;
        }
    }
    seq_t res = T[R * W + (size_t)col + 1];
    mem_free(T);
    return res;
}
