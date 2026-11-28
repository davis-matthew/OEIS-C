/*
 * A108284  Triangle read by rows, related to A108283.
 * https://oeis.org/A108284
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) is the triangle T(r,c) (1<=c<=r) read by rows, where row r
 *            is the inverse binomial transform of column r of A108283: T(r,c)
 *            = Sum_{i=0..c-1} (-1)^(c-1-i)*binomial(c-1,i)*B(r+i,r), B(m,k) =
 *            Sum_{j=1..k} j*(m-k+1)^(j-1) (A108283 entry in row m, column k)
 * Range:     u8 n <= 12, u16 n <= 31, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A108283_entry(idx_t m, idx_t k)
{
    seq_t x = (seq_t)(m - k) + 1;
    seq_t s = 0, p = 1;
    for (idx_t j = 1; j <= k; ++j) {
        s += (seq_t)j * p;
        p *= x;
    }
    return s;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    idx_t r = 1;
    idx_t before = 0;
    while (before + r < n) {
        before += r;
        ++r;
    }
    idx_t j = n - before - 1;   /* 0-based column */

    /* Pascal row j */
    seq_t *row = mem_new(seq_t, (size_t)j + 1);
    row[0] = 1;
    for (idx_t t = 1; t <= j; ++t) {
        row[t] = 1;
        for (idx_t u = t - 1; u >= 1; --u) {
            row[u] = row[u] + row[u - 1];
        }
    }

    seq_t pos = 0, neg = 0;
    for (idx_t i = 0; i <= j; ++i) {
        seq_t term = row[i] * A108283_entry(r + i, r);
        if (((j - i) & 1) == 0) pos += term;
        else neg += term;
    }
    mem_free(row);
    return pos - neg;
}
