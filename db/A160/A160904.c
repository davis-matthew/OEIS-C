/*
 * A160904  Row sums of A159881.
 * https://oeis.org/A160904
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, sign
 * Formula:   a(n) = Sum_{k=0..n} T(n,k), where T(n,0) = n+1, T(n,k) =
 *            k*T(n-1,k) - T(n-1,k-1), T(n,k)=0 for k>n (A159881)
 * Range:     i8 n <= 8, i16 n <= 12, i32 n <= 18, i64 n <= 29, i128 n <= 48,
 *            big any n
 * Validated: full, pass, 595 terms through n = 594 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *row = mem_new(seq_t, N + 2);
    seq_t sum;
    size_t r, k;

    row[0] = 1; /* row 0: T(0,0) = 1 */
    for (r = 1; r <= N; ++r) {
        /* row[r] is zero initially (T(r-1,r) = 0) */
        for (k = r; k >= 1; --k) {
            row[k] = (seq_t)k * row[k] - row[k - 1];
        }
        row[0] = (seq_t)(r + 1);
    }

    sum = 0;
    for (k = 0; k <= N; ++k)
        sum += row[k];

    mem_free(row);
    return sum;
}
