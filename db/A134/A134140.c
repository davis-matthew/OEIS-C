/*
 * A134140  Alternating row sums of triangle A049374 (S1p(6)).
 * https://oeis.org/A134140
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, easy
 * Formula:   a(n) = Sum_{m=1..n} A049374(n,m)*(-1)^(m-1), where A049374(n,m)
 *            = (5*m+n-1)*A049374(n-1,m) + A049374(n-1,m-1), A049374(n,n) =
 *            A049374(n-1,n-1), A049374(1,1) = 1
 * Range:     i8 n <= 4, i16 n <= 6, i32 n <= 10, i64 n <= 17, i128 n <= 20,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *row = mem_new(seq_t, (N + 2));
    row[0] = (seq_t)0;
    row[1] = (seq_t)1;
    for (size_t r = 2; r <= N; ++r) {
        row[r] = row[r - 1];
        for (size_t m = r - 1; m >= 1; --m) {
            seq_t f = (seq_t)(5 * m + r - 1);
            row[m] = f * row[m] + row[m - 1];
        }
    }
    seq_t s = (seq_t)0;
    for (size_t m = 1; m <= N; ++m) {
        if (m & 1) s += row[m];
        else s -= row[m];
    }
    mem_free(row);
    return s;
}
