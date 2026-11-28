/*
 * A026621  a(n) = A026615(n, floor(n/2)).
 * https://oeis.org/A026621
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A026615(n, floor(n/2)), where A026615 is the triangle
 *            T(r,0)=T(r,r)=1, T(r,1)=T(r,r-1)=2r-1 (r>=1),
 *            T(r,k)=T(r-1,k-1)+T(r-1,k) for 2<=k<=r-2, r>=4
 * Range:     u8 n <= 9, u16 n <= 17, u32 n <= 34, u64 n <= 66, u128 n <= 131,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t *row = mem_new(seq_t, (size_t)n + 2);
    idx_t r, k;
    seq_t res;
    row[0] = 1;
    for (r = 1; r <= n; r++) {
        if (r >= 4) {
            for (k = r - 2; k >= 2; k--)
                row[k] = row[k - 1] + row[k];
        }
        row[r] = 1;
        row[r - 1] = (seq_t)r * 2 - 1;
        row[1] = (seq_t)r * 2 - 1;
        row[0] = 1;
        if (r == 1) { row[1] = 1; }
    }
    res = row[n / 2];
    mem_free(row);
    return res;
}
