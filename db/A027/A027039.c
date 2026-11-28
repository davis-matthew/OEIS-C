/*
 * A027039  a(n) = greatest number in row n of array T given by A027023.
 * https://oeis.org/A027039
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = max_k T(n,k), where T is the Tribonacci array A027023:
 *            T(m,0)=T(m,1)=T(m,2)=T(m,2m)=1,
 *            T(m,k)=T(m-1,k-3)+T(m-1,k-2)+T(m-1,k-1) for 3<=k<=2m-1; T(0,0)=1
 * Range:     u8 n <= 7, u16 n <= 12, u32 n <= 23, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 27 (2026-11-21)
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
    for (idx_t m = 1; m <= n; ++m) {
        size_t last = (size_t)(2 * m);
        for (size_t k = last - 1; k >= 3; --k) {
            row[k] = row[k - 3] + row[k - 2] + row[k - 1];
        }
        row[0] = (seq_t)1;
        row[1] = (seq_t)1;
        row[2] = (seq_t)1;
        row[last] = (seq_t)1;
    }
    seq_t best = row[0];
    for (size_t k = 1; k < len; ++k) {
        if (row[k] > best) best = row[k];
    }
    mem_free(row);
    return best;
}
