/*
 * A154425  a(n) = A142458(n, 1 + floor(n/2)).
 * https://oeis.org/A154425
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n, 1+floor(n/2)), where T(n,k) = A142458(n,k): T(n,1) =
 *            T(n,n) = 1, T(n,k) = (3n-3k+1)*T(n-1,k-1) + (3k-2)*T(n-1,k)
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 10, u64 n <= 16, u128 n <= 27,
 *            big any n
 * Validated: full, pass, 375 terms through n = 375 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    size_t N = (size_t)n;
    seq_t *row = mem_new(seq_t, N + 2);
    row[1] = (seq_t)1;
    for (size_t i = 2; i <= N; ++i) {
        /* update in place, descending k */
        for (size_t k = i - 1; k >= 2; --k) {
            seq_t c1 = (seq_t)(3 * i - 3 * k + 1) * row[k - 1];
            seq_t c2 = (seq_t)(3 * k - 2) * row[k];
            row[k] = c1 + c2;
        }
        row[1] = (seq_t)1;
        row[i] = (seq_t)1;
    }
    seq_t res = row[1 + N / 2];
    mem_free(row);
    return res;
}
