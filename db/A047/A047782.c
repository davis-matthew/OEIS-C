/*
 * A047782  Erroneous version of A002050.
 * https://oeis.org/A047782
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = 2*A000670(n+1) - 1 + [5 <= n <= 8], with A000670(m) =
 *            Sum_{k=1..m} k!*S2(m,k); i.e. A002050(n+1) with the erroneous +1
 *            at n = 5..8
 * Range:     i8 n <= 2, i16 n <= 5, i32 n <= 9, i64 n <= 9, i128 n <= 9,
 *            big any n
 * Validated: partial, pass, 10 terms through n = 9 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t m = n + 1, i, k;
    seq_t *row = mem_new(seq_t, (size_t)(m + 1));
    seq_t f = 0, r;
    row[0] = 1;
    for (i = 1; i <= m; i++) {
        for (k = i; k >= 1; k--)
            row[k] = (seq_t)k * (row[k] + row[k - 1]);
        row[0] = 0;
    }
    for (k = 1; k <= m; k++) f += row[k];
    mem_free(row);
    r = f + f - 1;
    if (n >= 5 && n <= 8) r += 1;
    return r;
}
