/*
 * A177429  Triangle read by rows: T(n,m)=A060187(1+n,1+m) *n! / (n-m)!
 * https://oeis.org/A177429
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   T(n,m) = A060187(n+1,m+1) * n!/(n-m)!, 0<=m<=n, read by rows;
 *            A060187(i,1)=A060187(i,i)=1,
 *            A060187(i,j)=(2i-2j+1)*A060187(i-1,j-1)+(2j-1)*A060187(i-1,j)
 * Range:     u8 n <= 10, u16 n <= 17, u32 n <= 39, u64 n <= 39, u128 n <= 39,
 *            big any n
 * Validated: partial, pass, 40 terms through n = 39 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) ++r;
    idx_t m = n - r * (r + 1) / 2;

    idx_t R = r + 1;
    seq_t *row = mem_new(seq_t, (size_t)R + 2);
    row[1] = 1;
    for (idx_t i = 2; i <= R; ++i) {
        for (idx_t j = i; j >= 1; --j) {
            if (j == 1 || j == i) {
                row[j] = 1;
            } else {
                row[j] = (seq_t)(2 * i - 2 * j + 1) * row[j - 1]
                       + (seq_t)(2 * j - 1) * row[j];
            }
        }
    }
    seq_t res = row[m + 1];
    mem_free(row);
    for (idx_t k = 0; k < m; ++k)
        res *= (seq_t)(r - k);
    return res;
}
