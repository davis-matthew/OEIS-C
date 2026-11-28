/*
 * A115715  A divide-and-conquer triangle.
 * https://oeis.org/A115715
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn, tabl
 * Formula:   T(n,n) = 1; T(n,k) = -Sum_{j=k+1..n} T(n,j)*A115713(j,k), which
 *            reduces to T(n,k) = [k even]*T(n,k+1) + 4*T(n,2k+2) (second term
 *            only if 2k+2 <= n). a(n) is the triangle read by rows
 * Range:     u8 n <= 464, u16 n <= 1325, u32 n <= 1325, u64 n <= 1325,
 *            u128 n <= 1325, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t row = 0;
    while ((row + 1) * (row + 2) / 2 <= n)
        row++;
    idx_t col = n - row * (row + 1) / 2;

    seq_t *t = mem_new(seq_t, (size_t)row + 1);
    t[row] = 1;
    for (idx_t k = row; k-- > 0; ) {
        seq_t v = 0;
        if ((k & 1) == 0)
            v += t[k + 1];
        if (2 * k + 2 <= row)
            v += (seq_t)4 * t[2 * k + 2];
        t[k] = v;
    }
    seq_t res = t[col];
    mem_free(t);
    return res;
}
