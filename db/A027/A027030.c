/*
 * A027030  a(n) = T(n,2n-6), T given by A027023.
 * https://oeis.org/A027030
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,2n-6), where T is the Tribonacci array A027023:
 *            T(n,0)=T(n,1)=1, T(n,2)=1 (n>=2), T(n,2n)=1 (n>=1), and T(n,k) =
 *            T(n-1,k-3) + T(n-1,k-2) + T(n-1,k-1) for 3 <= k <= 2n-1
 * Range:     u8 n <= 8, u16 n <= 13, u32 n <= 23, u64 n <= 43, u128 n <= 84,
 *            big any n
 * Validated: full, pass, 748 terms through n = 750 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t len = (size_t)(2 * n + 1);
    seq_t *row = mem_new(seq_t, len);
    row[0] = (seq_t)1;
    for (idx_t i = 1; i <= n; ++i) {
        /* update in place, descending, so older values are still the previous row */
        for (size_t k = (size_t)(2 * i - 1); k >= 3; --k) {
            row[k] = row[k - 3] + row[k - 2] + row[k - 1];
        }
        row[0] = (seq_t)1;
        row[1] = (seq_t)1;
        row[2] = (seq_t)1;
        row[2 * i] = (seq_t)1;
    }
    seq_t result = row[2 * n - 6];
    mem_free(row);
    return result;
}
