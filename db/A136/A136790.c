/*
 * A136790  Triangle read by rows: A011971 * A007318^(-1).
 * https://oeis.org/A136790
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) = Sum_{j=k..n} (-1)^(j-k)*C(j,k)*A011971(n,j), i.e.
 *            A011971 * A007318^(-1); a(m) = T(r,k), m = r*(r+1)/2 + k
 * Range:     i8 n <= 10, i16 n <= 29, i32 n <= 44, i64 n <= 44, i128 n <= 44,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 44 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while (((r + 1) * (r + 2)) / 2 <= n) r++;
    idx_t k = n - (r * (r + 1)) / 2;

    /* Build Aitken row r */
    size_t len = (size_t)r + 1;
    seq_t *prev = mem_new(seq_t, len + 1);
    seq_t *row = mem_new(seq_t, len + 1);
    prev[0] = 1;
    for (idx_t i = 1; i <= r; i++) {
        row[0] = prev[i - 1];
        for (idx_t j = 1; j <= i; j++)
            row[j] = row[j - 1] + prev[j - 1];
        for (idx_t j = 0; j <= i; j++)
            prev[j] = row[j];
    }
    /* prev now holds row r (for r == 0, prev[0] = 1) */

    seq_t sum = 0;
    seq_t c = 1; /* C(j,k) at j = k */
    for (idx_t j = k; j <= r; j++) {
        seq_t term = c * prev[j];
        if (((j - k) & 1) != 0) sum -= term;
        else sum += term;
        if (j < r)
            c = c * (seq_t)(j + 1) / (seq_t)(j + 1 - k);
    }
    mem_free(prev);
    mem_free(row);
    return sum;
}
