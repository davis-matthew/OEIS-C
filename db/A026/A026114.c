/*
 * A026114  T(4n,n), where T is the array defined in A026105.
 * https://oeis.org/A026114
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(4n,n), T(i,0)=1, rows 0..2 all ones (row0=[1],
 *            row1=[1,1], row2=[1,1,1]), T(i,j) = T(i-1,j-2) + T(i-1,j-1) +
 *            T(i-1,j) for i>=3, 0<j<=i (missing entries 0)
 * Range:     u8 n <= 2, u16 n <= 5, u32 n <= 9, u64 n <= 19, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    idx_t R = 4 * n;
    seq_t *arr = mem_new(seq_t, (size_t)(n + 1));
    if (!arr) return 0;
    for (idx_t j = 0; j <= n && j <= 2; ++j) arr[j] = (seq_t)1;
    for (idx_t i = 3; i <= R; ++i) {
        idx_t top = (i < n) ? i : n;
        for (idx_t j = top; j >= 1; --j) {
            seq_t v = arr[j - 1] + arr[j];
            if (j >= 2) v += arr[j - 2];
            arr[j] = v;
        }
    }
    seq_t res = arr[n];
    mem_free(arr);
    return res;
}
