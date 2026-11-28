/*
 * A026115  a(n) = T(2n,n-1), where T is the array defined in A026105.
 * https://oeis.org/A026115
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n-1), where T is the triangle of A026105: T(i,0)=1;
 *            T(1,1)=1; T(2,1)=T(2,2)=1; for i>=3, j>=1: T(i,j) = T(i-1,j-2) +
 *            T(i-1,j-1) + T(i-1,j), with missing indices counted as 0
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 14, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    idx_t target = n - 1;          /* column wanted */
    idx_t rows = 2 * n;            /* row wanted */
    seq_t *arr = mem_new(seq_t, (size_t)(n + 4));
    if (!arr) return (seq_t)0;

    /* row 2: 1,1,1 */
    arr[0] = (seq_t)1;
    arr[1] = (seq_t)1;
    arr[2] = (seq_t)1;

    for (idx_t i = 3; i <= rows; ++i) {
        idx_t top = (i < target) ? i : target;
        for (idx_t j = top; j >= 1; --j) {
            seq_t v = arr[j] + arr[j - 1];
            if (j >= 2) v += arr[j - 2];
            arr[j] = v;
        }
        arr[0] = (seq_t)1;
    }

    seq_t result = arr[target];
    mem_free(arr);
    return result;
}
