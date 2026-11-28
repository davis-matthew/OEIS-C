/*
 * A115236  Matrix inverse of triangle A003983.
 * https://oeis.org/A115236
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   a(n) = M(i,j), where M is the matrix inverse of the
 *            lower-triangular matrix L(i,j) = min(j+1, i-j+1) (triangle
 *            A003983, read by rows), n = i(i+1)/2 + j; M is found by forward
 *            substitution of L*x = e_j
 * Range:     i8 n <= 93, i16 n <= 93, i32 n <= 93, i64 n <= 93, i128 n <= 93,
 *            big any n
 * Validated: partial, pass, 94 terms through n = 93 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    uint64_t i = 0;
    while ((i + 1) * (i + 2) / 2 <= (uint64_t)n) i++;
    uint64_t j = (uint64_t)n - i * (i + 1) / 2;

    size_t len = (size_t)(i - j + 1);
    seq_t *x = mem_new(seq_t, len);
    x[0] = 1;
    for (size_t r = 1; r < len; r++) {
        /* row index R = j + r; L(R,k) with k = j + c: min(k+1, R-k+1) */
        seq_t s = 0;
        for (size_t c = 0; c < r; c++) {
            uint64_t k = j + c;
            uint64_t R = j + r;
            uint64_t l1 = k + 1, l2 = R - k + 1;
            uint64_t L = l1 < l2 ? l1 : l2;
            s += (seq_t)L * x[c];
        }
        x[r] = -s;
    }
    seq_t res = x[len - 1];
    mem_free(x);
    return res;
}
