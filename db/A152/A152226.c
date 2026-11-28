/*
 * A152226  Binomial transform of A027826.
 * https://oeis.org/A152226
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} C(n,k)*A027826(k) = Sum_{j=0..n/2}
 *            C(n,2j)*2^(n-2j)*A027826(j) with A027826(0)=1, A027826(1)=1;
 *            A027826(m) = [m even]*A027826(m/2) - Sum_{i<m}
 *            (-1)^(m-i)*C(m,i)*A027826(i)
 * Range:     u8 n <= 5, u16 n <= 10, u32 n <= 19, u64 n <= 36, u128 n <= 71,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

/* A027826(0..h) via inverse-binomial-transform recurrence */
static seq_t *A027826_table(idx_t h)
{
    seq_t *b = mem_new(seq_t, (size_t)h + 2);
    seq_t *row = mem_new(seq_t, (size_t)h + 2);
    b[0] = 1;
    row[0] = 1;
    for (idx_t m = 1; m <= h; ++m) {
        /* update Pascal row to row m */
        row[m] = 1;
        for (idx_t i = m - 1; i >= 1; --i)
            row[i] = row[i] + row[i - 1];
        seq_t pos = 0, neg = 0;
        for (idx_t i = 0; i < m; ++i) {
            if (((m - i) & 1) == 0)
                pos += row[i] * b[i];
            else
                neg += row[i] * b[i];
        }
        seq_t c = 0;
        if ((m & 1) == 0) c = b[m >> 1];
        b[m] = c + neg - pos;
    }
    mem_free(row);
    return b;
}

seq_t a(idx_t n)
{
    idx_t h = n / 2;
    seq_t *b = A027826_table(h);
    seq_t *row = mem_new(seq_t, (size_t)n + 2);
    seq_t *pw = mem_new(seq_t, (size_t)n + 2);
    pw[0] = 1;
    for (idx_t i = 1; i <= n; ++i) pw[i] = pw[i - 1] * 2;

    row[0] = 1;
    for (idx_t m = 1; m <= n; ++m) {
        row[m] = 1;
        for (idx_t i = m - 1; i >= 1; --i)
            row[i] = row[i] + row[i - 1];
    }

    seq_t total = 0;
    for (idx_t j = 0; j <= h; ++j)
        total += row[2 * j] * pw[n - 2 * j] * b[j];

    mem_free(b);
    mem_free(row);
    mem_free(pw);
    return total;
}
