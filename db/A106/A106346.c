/*
 * A106346  Inverse of number triangle A106344.
 * https://oeis.org/A106346
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, sign, tabl
 * Formula:   inverse of lower-triangular T(n,k) = binomial(k,n-k) mod 2
 *            (A106344). Column c of the inverse is found by forward
 *            substitution: x(c)=1, x(j) = -Sum_{i=c..j-1} T(j,i)*x(i) for
 *            j>c; a(n) = Inv(r,c) at row r, column c
 * Range:     i8 n <= 102, i16 n <= 102, i32 n <= 102, i64 n <= 102,
 *            i128 n <= 102, big any n
 * Validated: partial, pass, 103 terms through n = 102 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t c = n - r * (r + 1) / 2;

    seq_t *x = mem_new(seq_t, (size_t)(r + 1));
    x[c] = 1;
    for (idx_t j = c + 1; j <= r; j++) {
        seq_t s = 0;
        for (idx_t i = c; i < j; i++) {
            idx_t d = j - i;
            if (d <= i && (d & ~i) == 0) s += x[i];
        }
        x[j] = -s;
    }
    seq_t res = x[r];
    mem_free(x);
    return res;
}
