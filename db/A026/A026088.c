/*
 * A026088  a(n) = T(2n-1,n), where T is the array defined in A026082.
 * https://oeis.org/A026088
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n-1,n), T from A026082: T(r,0)=1, T(r,1)=r-3 (r>=4),
 *            T(r,k)=T(r-1,k-2)+T(r-1,k-1)+T(r-1,k) for r>=5, row 4 =
 *            1,1,4,3,6,3,4,1,1; a(1)=1, a(2)=3
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 14, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (n == 1) return (seq_t)1;
    if (n == 2) return (seq_t)3;
    size_t w = (size_t)n + 1;
    if (w < 9) w = 9;
    seq_t *row = mem_new(seq_t, w);
    static const int r4[9] = {1, 1, 4, 3, 6, 3, 4, 1, 1};
    for (size_t k = 0; k < 9; ++k) row[k] = (seq_t)r4[k];
    idx_t target = 2 * n - 1;
    for (idx_t r = 5; r <= target; ++r) {
        for (size_t k = (size_t)n; k >= 2; --k) {
            row[k] = row[k - 2] + row[k - 1] + row[k];
        }
        row[1] = (seq_t)(r - 3);
        row[0] = (seq_t)1;
    }
    seq_t result = row[(size_t)n];
    mem_free(row);
    return result;
}
