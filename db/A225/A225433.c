/*
 * A225433  Triangle T(n, k) = T(n, k-1) + (-1)^k*A142458(n+2, k+1) if k <=
 *          floor(n/2), otherwise T(n, n-k), with T(n, 0) = T(n, n) = 1, read
 *          by rows.
 * https://oeis.org/A225433
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, easy, tabl
 * Formula:   T(n,k) = T(n,k-1) + (-1)^k*A142458(n+2,k+1) for k <= floor(n/2),
 *            T(n,n-k) = T(n,k), T(n,0) = T(n,n) = 1; a(n) is the triangle
 *            read by rows
 * Range:     i8 n <= 6, i16 n <= 16, i32 n <= 47, i64 n <= 125, i128 n <= 360,
 *            big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

/* Fills row[1..m] with row m of A142458 (triangle with T(m,1)=T(m,m)=1,
   T(m,k) = (3m-3k+1)*T(m-1,k-1) + (3k-2)*T(m-1,k)). */
static seq_t *A142458_row(idx_t m)
{
    seq_t *prev = mem_new(seq_t, (size_t)m + 3);
    seq_t *cur  = mem_new(seq_t, (size_t)m + 3);
    prev[1] = (seq_t)1;
    for (idx_t i = 2; i <= m; ++i) {
        cur[1] = (seq_t)1;
        cur[i] = (seq_t)1;
        for (idx_t k = 2; k < i; ++k) {
            cur[k] = (seq_t)(3 * (long long)i - 3 * (long long)k + 1) * prev[k - 1]
                   + (seq_t)(3 * (long long)k - 2) * prev[k];
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    mem_free(cur);
    return prev;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while (((r + 1) * (r + 2)) / 2 <= n) ++r;
    idx_t c = n - (r * (r + 1)) / 2;
    idx_t k = (c <= r - c) ? c : r - c;

    seq_t t = (seq_t)1;
    if (k == 0) return t;

    seq_t *row = A142458_row(r + 2);
    for (idx_t j = 1; j <= k; ++j) {
        if (j & 1) t -= row[j + 1];
        else       t += row[j + 1];
    }
    mem_free(row);
    return t;
}
