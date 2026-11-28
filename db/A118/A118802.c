/*
 * A118802  Row squared sums of triangle A118801: a(n) = Sum_{k=0..n}
 *          A118801(n,k)^2.
 * https://oeis.org/A118802
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k)^2, where |T(n,k)| = U(n,k), U(n,0) =
 *            1, U(n,k) = U(n-1,k-1) + 2*U(n-1,k) (U(n-1,n) = 0), U(0,0) = 1
 *            (signs alternate, squares drop them)
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 11, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t *row = mem_new(seq_t, (size_t)n + 2);
    row[0] = 1;
    for (idx_t i = 1; i <= n; i++) {
        /* update in place, k from i down to 1 */
        row[i] = 0;
        for (idx_t k = i; k >= 1; k--) {
            row[k] = row[k - 1] + 2 * row[k];
        }
        row[0] = 1;
    }
    seq_t s = 0;
    for (idx_t k = 0; k <= n; k++) s += row[k] * row[k];
    mem_free(row);
    return s;
}
