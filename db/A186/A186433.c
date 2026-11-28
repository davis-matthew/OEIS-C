/*
 * A186433  Matrix inverse of A186432.
 * https://oeis.org/A186433
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, easy, tabl
 * Formula:   A186433 is the matrix inverse of the lower-triangular A186432,
 *            where T(n,0) = T(n,n) = 1 and T(n,k) = 2*binomial(2n,2k) for 0 <
 *            k < n. Inverse: L(k,k) = 1, L(n,k) = -Sum_{m=k..n-1}
 *            T(n,m)*L(m,k); a(n) = L(i,j) with i the row and j the column of
 *            index n
 * Range:     i8 n <= 5, i16 n <= 14, i32 n <= 27, i64 n <= 35, i128 n <= 35,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 35 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A186433_binom(idx_t n, idx_t k)
{
    if (k > n) return (seq_t)0;
    if (k > n - k) k = n - k;
    seq_t res = 1;
    for (idx_t d = 1; d <= k; ++d) {
        res = res * (seq_t)(n - k + d) / (seq_t)d;
    }
    return res;
}

static seq_t A186433_T(idx_t r, idx_t m)
{
    if (m == 0 || m == r) return (seq_t)1;
    return (seq_t)2 * A186433_binom(2 * r, 2 * m);
}

seq_t a(idx_t n)
{
    idx_t i = 0;
    while ((i + 1) * (i + 2) / 2 <= n) i++;
    idx_t j = n - i * (i + 1) / 2;

    seq_t *L = mem_new(seq_t, (size_t)(i + 1));
    L[j] = 1;
    for (idx_t r = j + 1; r <= i; r++) {
        seq_t s = 0;
        for (idx_t m = j; m < r; m++) {
            s += A186433_T(r, m) * L[m];
        }
        L[r] = -s;
    }
    seq_t res = L[i];
    mem_free(L);
    return res;
}
