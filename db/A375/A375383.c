/*
 * A375383  Triangle read by rows: The matrix inverse of the row reversed
 *          Euler table A026820.
 * https://oeis.org/A375383
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, tabl
 * Formula:   Let R(n,j) = A026820(n, n-j+1) = number of partitions of n into
 *            parts <= n-j+1 (1<=j<=n), a unit lower-triangular matrix. a(n) =
 *            X(r,c), where X = R^(-1), n = r(r-1)/2 + c, found by forward
 *            substitution: X(c,c) = 1, X(i,c) = -Sum_{j=c..i-1} R(i,j)*X(j,c)
 * Range:     i8 n <= 59, i16 n <= 66, i32 n <= 66, i64 n <= 66, i128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return 0;

    idx_t r = 0, sum = 0;
    while (sum < n) { r++; sum += r; }
    idx_t c = n - (sum - r);

    idx_t w = r + 1;
    seq_t *P = mem_new(seq_t, (size_t)(w * w));
    /* P[m*w+k] = partitions of m into parts <= k */
    for (idx_t k = 0; k <= r; k++) P[k] = 1;
    for (idx_t m = 1; m <= r; m++) {
        P[m * w] = 0;
        for (idx_t k = 1; k <= r; k++) {
            seq_t v = P[m * w + k - 1];
            if (m >= k) v += P[(m - k) * w + k];
            P[m * w + k] = v;
        }
    }

    seq_t *x = mem_new(seq_t, (size_t)(w + 1));
    x[c] = 1;
    for (idx_t i = c + 1; i <= r; i++) {
        seq_t s = 0;
        for (idx_t j = c; j < i; j++)
            s += P[i * w + (i - j + 1)] * x[j];
        x[i] = -s;
    }
    seq_t res = x[r];
    mem_free(x);
    mem_free(P);
    return res;
}
