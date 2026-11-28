/*
 * A115636  A divide-and-conquer number triangle.
 * https://oeis.org/A115636
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = (-1)^k * (1 if k=n, else -Sum_{j=k+1..n}
 *            T(n,j)*A115633(j,k)), where A115633(j,k) = (-1)^j if j==k; -4 if
 *            j==2k+2; j%2 if j==k+1; else 0. a(m) is the m-th entry of T read
 *            by rows
 * Range:     i8 n <= 464, i16 n <= 1325, i32 n <= 1325, i64 n <= 1325,
 *            i128 n <= 1325, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t m)
{
    /* find row r and column c */
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= m) r++;
    idx_t c = m - r * (r + 1) / 2;

    seq_t *t = mem_new(seq_t, (size_t)r + 1);
    for (idx_t kk = r + 1; kk > 0; kk--) {
        idx_t k = kk - 1;
        seq_t v;
        if (k == r) {
            v = 1;
        } else {
            seq_t s = 0;
            idx_t j = k + 1;
            if (j & 1) s += t[j];
            j = 2 * k + 2;
            if (j <= r) s -= t[j] * 4;
            v = -s;
        }
        if (k & 1) v = -v;
        t[k] = v;
        if (k == c) break;
    }
    seq_t res = t[c];
    mem_free(t);
    return res;
}
