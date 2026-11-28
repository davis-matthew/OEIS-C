/*
 * A026092  a(n) = T(2n,n-1), where T is the array defined in A026082.
 * https://oeis.org/A026092
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n-1), T = A026082: T(n,0)=T(n,2n)=1,
 *            T(n,1)=T(n,2n-1)=n-3, T(n,k)=T(n-1,k-2)+T(n-1,k-1)+T(n-1,k) for
 *            n>=5, rows 0..4 explicit
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 14, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

static const int A026092_rows[5][9] = {
    {1,0,0,0,0,0,0,0,0},
    {1,1,0,0,0,0,0,0,0},
    {1,2,1,0,0,0,0,0,0},
    {1,3,3,1,0,0,0,0,0},
    {1,1,4,3,6,3,4,1,1}
};

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    idx_t W = n;               /* columns 0..n-1 */
    idx_t R = 2 * n;
    seq_t *c = mem_new(seq_t, (size_t)W);
    idx_t r, k;
    for (r = 0; r <= R; ++r) {
        if (r <= 4) {
            for (k = 0; k < W; ++k)
                c[k] = (k < 9) ? (seq_t)A026092_rows[r][k] : (seq_t)0;
        } else {
            for (k = W; k-- > 0; ) {
                if (k > 2 * r) c[k] = (seq_t)0;
                else if (k == 2 * r) c[k] = (seq_t)1;
                else if (k == 0) c[k] = (seq_t)1;
                else if (k == 1 || k == 2 * r - 1) c[k] = (seq_t)(r - 3);
                else c[k] = c[k - 2] + c[k - 1] + c[k];
            }
        }
    }
    seq_t res = c[W - 1];
    mem_free(c);
    return res;
}
