/*
 * A145972  Triangle read by rows, A000012 * A053121.
 * https://oeis.org/A145972
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,m) = Sum_{k=m..r} B(k,m), where B = A053121 with B(0,0)=1,
 *            B(k,m) = B(k-1,m-1) + B(k-1,m+1); a(n) = T(r,m) for n = r(r+1)/2
 *            + m
 * Range:     u8 n <= 65, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while (((r + 1) * (r + 2)) / 2 <= n) ++r;
    idx_t m = n - (r * (r + 1)) / 2;

    size_t len = (size_t)r + 3;
    seq_t *prev = mem_new(seq_t, len);
    seq_t *curr = mem_new(seq_t, len);
    seq_t *sum  = mem_new(seq_t, len);

    prev[0] = 1;
    sum[0] = 1;
    for (size_t row = 1; row <= (size_t)r; ++row) {
        for (size_t col = 0; col <= row; ++col) {
            seq_t left = (col == 0) ? (seq_t)0 : prev[col - 1];
            seq_t right = prev[col + 1];
            curr[col] = left + right;
        }
        curr[row + 1] = 0;
        for (size_t col = 0; col <= row; ++col) {
            prev[col] = curr[col];
            sum[col] += curr[col];
        }
    }
    seq_t res = sum[(size_t)m];
    mem_free(prev);
    mem_free(curr);
    mem_free(sum);
    return res;
}
