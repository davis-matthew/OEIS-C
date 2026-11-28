/*
 * A200659  Triangle T(n,k), read by rows, given by
 *          (1,2,2,3,3,4,4,5,5,6,6,...) DELTA (1,0,1,0,1,0,1,0,1,0,1,0,1,...)
 *          where DELTA is the operator defined in A084938.
 * https://oeis.org/A200659
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = [x^k y^n] 1/(1 - a_0*y/(1 - a_1*y/(1 - ...))) with a_i
 *            = r_i + s_i*x, r = (1,2,2,3,3,4,...), s = (1,0,1,0,...), i.e.
 *            weighted Dyck paths of semilength n; a(n) is the triangle read
 *            by rows
 * Range:     u8 n <= 14, u16 n <= 28, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 44 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t m = 0, cum = 0;
    while (cum + (m + 1) <= n) { cum += m + 1; m++; }
    idx_t col = n - cum;

    idx_t W = m + 1;               /* columns k = 0..m */
    idx_t H = m + 2;               /* heights 0..m+1 */
    seq_t *cur = mem_new(seq_t, H * W);
    seq_t *nxt = mem_new(seq_t, H * W);
    cur[0] = (seq_t)1;

    for (idx_t t = 0; t < 2 * m; t++) {
        for (idx_t i = 0; i < H * W; i++) nxt[i] = (seq_t)0;
        idx_t hmax = t < m ? t : m;
        for (idx_t h = 0; h <= hmax; h++) {
            for (idx_t k = 0; k <= m; k++) {
                seq_t v = cur[h * W + k];
                if (v == (seq_t)0) continue;
                if (h < m) {
                    seq_t r = (seq_t)((h + 3) / 2);
                    nxt[(h + 1) * W + k] += v * r;
                    if ((h & 1) == 0 && k + 1 <= m)
                        nxt[(h + 1) * W + k + 1] += v;
                }
                if (h > 0)
                    nxt[(h - 1) * W + k] += v;
            }
        }
        seq_t *tmp = cur; cur = nxt; nxt = tmp;
    }
    seq_t res = cur[col];
    mem_free(cur);
    mem_free(nxt);
    return res;
}
