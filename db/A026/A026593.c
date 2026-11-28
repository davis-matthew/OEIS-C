/*
 * A026593  a(n) = T(2*n-1, n-1), where T is given by A026584.
 * https://oeis.org/A026593
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A026584(2*n-1, n-1), where A026584 is the triangle
 *            T(i,0)=T(i,2i)=1, T(i,1)=T(i,2i-1)=floor(i/2),
 *            T(i,j)=T(i-1,j-2)+T(i-1,j)(+T(i-1,j-1) if i+j odd)
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 16, u64 n <= 31, u128 n <= 60,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    idx_t w = n;                 /* columns 0..n-1 */
    seq_t *v = mem_new(seq_t, (size_t)w + 1);
    v[0] = 1;                    /* row 0 */
    idx_t last = 2 * n - 1;
    for (idx_t i = 1; i <= last; ++i) {
        idx_t top = 2 * i;
        if (top > w - 1) top = w - 1;
        for (idx_t jj = top + 1; jj-- > 0; ) {
            idx_t j = jj;
            seq_t val;
            if (j == 2 * i) val = 1;
            else if (j == 0) val = 1;
            else if (j == 1 || j == 2 * i - 1) val = (seq_t)(i / 2);
            else if (((i + j) & 1) == 0) val = v[j - 2] + v[j];
            else val = v[j - 2] + v[j - 1] + v[j];
            v[j] = val;
        }
    }
    seq_t res = v[n - 1];
    mem_free(v);
    return res;
}
