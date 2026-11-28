/*
 * A026579  T(n,[ n/2 ]), T given by A026568.
 * https://oeis.org/A026579
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n, floor(n/2)) where T is A026568: T(i,0)=T(i,2i)=1;
 *            T(i,1)=T(i,2i-1)=floor((i+1)/2); for 2<=j<=2i-2,
 *            T(i,j)=T(i-1,j-2)+T(i-1,j)+(i+j even ? T(i-1,j-1) : 0)
 * Range:     u8 n <= 9, u16 n <= 17, u32 n <= 31, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 32 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t m = (size_t)(n / 2);
    seq_t *row = mem_new(seq_t, m + 1);
    row[0] = 1;
    for (idx_t i = 1; i <= n; ++i) {
        for (size_t jj = m + 1; jj-- > 0; ) {
            idx_t j = (idx_t)jj;
            seq_t v;
            if (j == 0) {
                v = 1;
            } else if (j > 2 * i) {
                v = 0;
            } else if (j == 2 * i) {
                v = 1;
            } else if (j == 1 || j == 2 * i - 1) {
                v = (seq_t)((i + 1) / 2);
            } else {
                v = row[jj - 2] + row[jj];
                if (((i + j) & 1u) == 0) v = v + row[jj - 1];
            }
            row[jj] = v;
        }
    }
    seq_t r = row[m];
    mem_free(row);
    return r;
}
