/*
 * A178118  Antidiagonal sums of the triangle A060187.
 * https://oeis.org/A178118
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{m=0..floor((n-1)/2)} A060187(n-m-1,m), with A060187
 *            as a 0-indexed triangle; its Eulerian numbers of type B satisfy
 *            T(n,k) = (2n-2k+1)*T(n-1,k-1) + (2k-1)*T(n-1,k), T(n,1) = T(n,n)
 *            = 1 (1-based). a(0) = 0
 * Range:     u8 n <= 6, u16 n <= 9, u32 n <= 15, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    seq_t *row = mem_new(seq_t, (size_t)n + 2);
    seq_t total = 0;
    for (idx_t i = 1; i <= n; i++) {
        row[i] = 1;
        for (idx_t k = i - 1; k >= 2; k--) {
            row[k] = (seq_t)(2 * i - 2 * k + 1) * row[k - 1]
                   + (seq_t)(2 * k - 1) * row[k];
        }
        row[1] = 1;
        idx_t m = n - i;
        if (2 * m <= n - 1 && m + 1 <= i) {
            total += row[m + 1];
        }
    }
    mem_free(row);
    return total;
}
