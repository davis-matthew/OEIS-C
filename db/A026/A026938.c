/*
 * A026938  Greatest number in row of n array T given by A026300.
 * https://oeis.org/A026938
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = max_{0<=k<=n} T(n,k), where T is the Motzkin triangle
 *            A026300: T(0,0)=1; T(n,k) = T(n-1,k-2) + T(n-1,k-1) + T(n-1,k)
 *            (zero outside 0<=k<=n-1)
 * Range:     u8 n <= 7, u16 n <= 12, u32 n <= 23, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 27 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t len = (size_t)n + 1;
    seq_t *row = mem_new(seq_t, len + 1);
    row[0] = 1;
    for (size_t i = 1; i <= (size_t)n; ++i) {
        for (size_t k = i; k >= 1; --k) {
            seq_t s = row[k] + row[k - 1];
            if (k >= 2) s += row[k - 2];
            row[k] = s;
        }
    }
    seq_t best = row[0];
    for (size_t k = 1; k <= (size_t)n; ++k)
        if (row[k] > best) best = row[k];
    mem_free(row);
    return best;
}
