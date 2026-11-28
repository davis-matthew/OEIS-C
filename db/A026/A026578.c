/*
 * A026578  T(2n-1,n-2), T given by A026568.
 * https://oeis.org/A026578
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n-1, n-2), T = A026568: T(i,0)=T(i,2i)=1,
 *            T(i,1)=T(i,2i-1)=floor((i+1)/2), and for 2<=j<=2i-2,
 *            T(i,j)=T(i-1,j-2)+T(i-1,j)+(i+j even ? T(i-1,j-1) : 0)
 * Range:     u8 n <= 6, u16 n <= 9, u32 n <= 17, u64 n <= 18, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 18 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 2) return 0;
    idx_t m = n - 1;                 /* columns 0..n-2 */
    seq_t *row = mem_new(seq_t, (size_t)m);
    if (!row) return 0;
    row[0] = 1;                      /* row 0 */
    for (idx_t i = 1; i <= 2 * n - 1; ++i) {
        for (idx_t j = m; j-- > 0; ) {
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
                v = row[j - 2] + row[j];
                if (((i + j) & 1u) == 0) v += row[j - 1];
            }
            row[j] = v;
        }
    }
    seq_t res = row[m - 1];
    mem_free(row);
    return res;
}
