/*
 * A026719  T(2n-1,n-2), T given by A026714.
 * https://oeis.org/A026719
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n-1, n-2), T = A026714: T(m,0)=T(m,m)=1; for m>=2,
 *            1<=k<=m-1, T(m,k)=T(m-1,k-1)+T(m-1,k)+[k in
 *            {floor((m-1)/2),floor(m/2),floor((m+2)/2)}]*T(m-2,k-1); T(0,0)=1
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 14, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t K = n - 2;
    idx_t R = 2 * n - 1;
    seq_t *p2 = mem_new(seq_t, K + 2);
    seq_t *p1 = mem_new(seq_t, K + 2);
    seq_t *cu = mem_new(seq_t, K + 2);
    seq_t res;
    p1[0] = 1; /* row 0 */
    for (idx_t i = 1; i <= R; ++i) {
        cu[0] = 1;
        idx_t lim = (i < K) ? i : K;
        for (idx_t j = 1; j <= lim; ++j) {
            if (j == i) { cu[j] = 1; continue; }
            seq_t v = p1[j - 1] + p1[j];
            if (i >= 2 && (j == (i - 1) / 2 || j == i / 2 || j == (i + 2) / 2))
                v += p2[j - 1];
            cu[j] = v;
        }
        seq_t *t = p2; p2 = p1; p1 = cu; cu = t;
    }
    res = p1[K];
    mem_free(p2);
    mem_free(p1);
    mem_free(cu);
    return res;
}
