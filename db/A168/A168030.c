/*
 * A168030  Variant of pendular triangle A118340.
 * https://oeis.org/A168030
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = T(r,k) where T = A118340(r,k) mod 2, n = r(r+1)/2 + k;
 *            A118340: T(r,0)=1, T(r,r)=0 for r>0, row r from row r-1 by
 *            alternating (left, right) cumulative sums of the previous row
 * Range:     u8 n <= 1325, u16 n <= 1325, u32 n <= 1325, u64 n <= 1325,
 *            u128 n <= 1325, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) ++r;
    idx_t k = n - r * (r + 1) / 2;

    seq_t *prev = mem_new(seq_t, r + 2);
    seq_t *curr = mem_new(seq_t, r + 2);
    prev[0] = 1;
    for (idx_t row = 1; row <= r; ++row) {
        idx_t left = 0, right = row - 1;
        seq_t sum = 0;
        int turn = 0;
        while (left <= right) {
            idx_t i;
            if (turn == 0) { i = left++; }
            else {
                i = right;
                if (right == 0) { right = 0; left = 1; }
                else --right;
            }
            sum = (sum + prev[i]) & 1;
            curr[i] = sum;
            turn ^= 1;
        }
        curr[row] = 0;
        seq_t *t = prev; prev = curr; curr = t;
    }
    seq_t res = prev[k] & 1;
    mem_free(prev);
    mem_free(curr);
    return res;
}
