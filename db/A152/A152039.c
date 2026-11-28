/*
 * A152039  Convolution of A084938 with itself.
 * https://oeis.org/A152039
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} b(k)*b(n-k), where b = A084938 (triangle
 *            T(n,k) = Sum_{j>=0} j!*T(n-j-1,k-1) read by rows, T(0,0)=1,
 *            T(n,n)=1, T(n,0)=0 for n>0)
 * Range:     u8 n <= 14, u16 n <= 14, u32 n <= 14, u64 n <= 14, u128 n <= 14,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 14 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t **A084938_triangle = NULL;
static idx_t A084938_rows_computed = 0;

static void A084938_ensure_rows(idx_t needed_row)
{
    while (A084938_rows_computed <= needed_row)
    {
        idx_t n = A084938_rows_computed;
        seq_t *row = mem_new(seq_t, (n + 1));
        if (!row) return;

        if (n == 0)
        {
            row[0] = (seq_t)1;
        }
        else
        {
            row[0] = (seq_t)0;
            row[n] = (seq_t)1;
        }

        if (n >= 2)
        {
            for (idx_t k = 1; k < n; ++k)
            {
                seq_t sum = 0;
                seq_t fact = 1;
                for (idx_t j = 0; j <= n - k; ++j)
                {
                    if (j > 0) fact *= (idx_t)j;
                    sum += fact * A084938_triangle[n - j - 1][k - 1];
                }
                row[k] = sum;
            }
        }

        A084938_triangle = (seq_t**)realloc(A084938_triangle, (A084938_rows_computed + 1) * sizeof(seq_t*));
        A084938_triangle[A084938_rows_computed] = row;
        ++A084938_rows_computed;
    }
}

static seq_t A084938_a(idx_t n)
{
    idx_t row = 0;
    idx_t cum = 0;
    while (cum + (row + 1) <= n) {
        cum += (row + 1);
        ++row;
    }
    idx_t col = n - cum;

    A084938_ensure_rows(row);

    if (row >= A084938_rows_computed) return 0;

    return A084938_triangle[row][col];
}

seq_t a(idx_t n)
{
    seq_t *b = mem_new(seq_t, (n + 1));
    for (idx_t k = 0; k <= n; ++k) b[k] = A084938_a(k);
    seq_t sum = 0;
    for (idx_t k = 0; k <= n; ++k) sum += b[k] * b[n - k];
    mem_free(b);
    return sum;
}
