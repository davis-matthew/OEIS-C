/*
 * A130305  Triangle read by rows: A007318 * A130304 as infinite lower
 *          triangular matrices.
 * https://oeis.org/A130305
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=k..n} C(n-1,j-1)*B(j,k), where B(j,k) =
 *            A130304(j,k) = 1 if (j-k) mod 4 < 2 else 0; a(n) = T(r,k) with r
 *            = smallest r such that r(r+1)/2 >= n and k = n - r(r-1)/2
 * Range:     u8 n <= 45, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t r = 1;
    while (r * (r + 1) / 2 < n) r++;
    idx_t k = n - r * (r - 1) / 2;

    /* Pascal row m = r-1, entries 0..m */
    idx_t m = r - 1;
    seq_t *row = mem_new(seq_t, (size_t)(m + 1));
    row[0] = 1;
    for (idx_t i = 1; i <= m; i++) {
        for (idx_t j = i; j >= 1; j--) {
            row[j] = row[j] + row[j - 1];
        }
    }

    seq_t sum = 0;
    for (idx_t j = k; j <= r; j++) {
        if (((j - k) & 3) < 2) sum += row[j - 1];
    }
    mem_free(row);
    return sum;
}
