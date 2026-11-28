/*
 * A168295  Triangle T(n, k) = coefficients of (p(x,n)), where p(x, n) =
 *          (n-1)! * Sum_{j=1..n} A142458(n, j)*binomial(x+j-1, n-1), read by
 *          rows.
 * https://oeis.org/A168295
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = [x^(k-1)] Sum_{j=1..n}
 *            A142458(n,j)*Product_{m=j-n+1..j-1}(x+m), read by rows
 * Range:     i8 n <= 11, i16 n <= 23, i32 n <= 49, i64 n <= 123,
 *            i128 n <= 302, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 1;
    while ((seq_t)r * ((seq_t)r + 1) / 2 < (seq_t)n) ++r;
    idx_t k = n - (r - 1) * r / 2; /* 1-based column */

    /* A142458 row r */
    seq_t *A = mem_new(seq_t, (size_t)r + 2);
    seq_t *B = mem_new(seq_t, (size_t)r + 2);
    A[1] = 1;
    for (idx_t i = 2; i <= r; ++i) {
        for (idx_t j = 1; j <= i; ++j) {
            if (j == 1 || j == i) B[j] = 1;
            else B[j] = (seq_t)(3 * i - 3 * j + 1) * A[j - 1] + (seq_t)(3 * j - 2) * A[j];
        }
        for (idx_t j = 1; j <= i; ++j) A[j] = B[j];
    }

    seq_t *c = mem_new(seq_t, (size_t)r + 2);
    seq_t *q = mem_new(seq_t, (size_t)r + 2);
    for (idx_t j = 1; j <= r; ++j) {
        for (idx_t d = 0; d <= r; ++d) q[d] = 0;
        q[0] = 1;
        idx_t deg = 0;
        for (long long m = (long long)j - (long long)r + 1; m <= (long long)j - 1; ++m) {
            seq_t mm = (seq_t)m;
            for (idx_t d = deg + 1; d >= 1; --d)
                q[d] = q[d - 1] + mm * q[d];
            q[0] = mm * q[0];
            ++deg;
        }
        for (idx_t d = 0; d < r; ++d)
            c[d] += A[j] * q[d];
    }
    seq_t res = c[k - 1];
    mem_free(A);
    mem_free(B);
    mem_free(c);
    mem_free(q);
    return res;
}
