/*
 * A225356  Triangle T(n, k) = T(n, k-1) + (-1)^k*A060187(n+2,k+1) if k <=
 *          floor(n/2), otherwise T(n, n-k), with T(n, 0) = T(n, n) = 1, read
 *          by rows.
 * https://oeis.org/A225356
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = T(n,k-1) + (-1)^k*A060187(n+2,k+1) for k <= floor(n/2),
 *            else T(n,n-k); T(n,0)=T(n,n)=1; A060187(n,1)=A060187(n,n)=1,
 *            A060187(n,k)=(2n-2k+1)*A060187(n-1,k-1)+(2k-1)*A060187(n-1,k)
 * Range:     i8 n <= 10, i16 n <= 22, i32 n <= 58, i64 n <= 158,
 *            i128 n <= 417, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    /* find row r and column c with n = r(r+1)/2 + c, 0 <= c <= r */
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) ++r;
    idx_t c = n - r * (r + 1) / 2;
    idx_t kk = (c <= r - c) ? c : r - c;

    idx_t m = r + 2; /* row of Eulerian numbers of type B */
    seq_t *row = mem_new(seq_t, (size_t)(m + 2));
    row[1] = 1;
    for (idx_t i = 2; i <= m; ++i) {
        row[i] = 1;
        for (idx_t j = i - 1; j >= 2; --j) {
            row[j] = (seq_t)(2 * i - 2 * j + 1) * row[j - 1]
                   + (seq_t)(2 * j - 1) * row[j];
        }
    }

    seq_t t = 1;
    for (idx_t k = 1; k <= kk; ++k) {
        if (k & 1) t -= row[k + 1];
        else t += row[k + 1];
    }
    mem_free(row);
    return t;
}
