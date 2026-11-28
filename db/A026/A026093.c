/*
 * A026093  T(2n,n+1), where T is the array defined in A026082.
 * https://oeis.org/A026093
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n+1), T the array of A026082: T(r,k)=C(r,k) for
 *            r<=3; row 4 = 1,1,4,3,6,3,4,1,1; for r>=5: T(r,0)=T(r,2r)=1,
 *            T(r,1)=T(r,2r-1)=r-3, T(r,k)=T(r-1,k-2)+T(r-1,k-1)+T(r-1,k) for
 *            2<=k<=2r-2
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 2) return (seq_t)1;
    size_t W = (size_t)n + 2;
    seq_t *prev = mem_new(seq_t, W);
    seq_t *cur = mem_new(seq_t, W);
    static const int row4[9] = {1, 1, 4, 3, 6, 3, 4, 1, 1};
    for (size_t k = 0; k < 9 && k < W; ++k) prev[k] = (seq_t)row4[k];
    size_t target = 2 * (size_t)n;
    for (size_t r = 5; r <= target; ++r) {
        size_t last = 2 * r;
        if (last > W - 1) last = W - 1;
        for (size_t k = 0; k <= last; ++k) {
            if (k == 0 || k == 2 * r) {
                cur[k] = (seq_t)1;
            } else if (k == 1 || k == 2 * r - 1) {
                cur[k] = (seq_t)(r - 3);
            } else {
                seq_t s = prev[k] + prev[k - 1];
                s += prev[k - 2];
                cur[k] = s;
            }
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t res = prev[(size_t)n + 1];
    mem_free(prev);
    mem_free(cur);
    return res;
}
