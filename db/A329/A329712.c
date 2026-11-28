/*
 * A329712  The number of rooted chains in the lattice of (0, 1) matrices of
 *          order n.
 * https://oeis.org/A329712
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000629(n^2), where A000629(m) = 2*A000670(m) for m >= 1,
 *            A000629(0) = 1; A000670(m) = Sum_{k=1..m} T(m,k), T(m,k) =
 *            k*(T(m-1,k-1) + T(m-1,k)), T(0,0) = 1
 * Range:     u8 n <= 2, u16 n <= 2, u32 n <= 3, u64 n <= 4, u128 n <= 5,
 *            big any n
 * Validated: partial, pass, 8 terms through n = 7 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t m = n * n;
    if (m == 0) return (seq_t)1;
    seq_t *row = mem_new(seq_t, (size_t)m + 2);
    row[0] = (seq_t)1;
    for (idx_t r = 1; r <= m; r++) {
        row[r] = (seq_t)0;
        for (idx_t k = r; k >= 1; k--) {
            seq_t t = row[k] + row[k - 1];
            row[k] = (seq_t)k * t;
        }
        row[0] = (seq_t)0;
    }
    seq_t sum = (seq_t)0;
    for (idx_t k = 1; k <= m; k++) sum += row[k];
    mem_free(row);
    return sum + sum;
}
