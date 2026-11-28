/*
 * A026094  a(n) = T(n,[ n/2 ]), where T is the array defined in A026082.
 * https://oeis.org/A026094
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n, floor(n/2)), T = A026082: T(n,k)=C(n,k) for n<=3;
 *            row 4 = 1,1,4,3,6,3,4,1,1; for n>=5: T(n,0)=T(n,2n)=1,
 *            T(n,1)=T(n,2n-1)=n-3, T(n,k)=T(n-1,k-2)+T(n-1,k-1)+T(n-1,k) for
 *            2<=k<=2n-2
 * Range:     u8 n <= 9, u16 n <= 15, u32 n <= 28, u64 n <= 32, u128 n <= 32,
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
    size_t sz = (size_t)n * 2 + 12;
    seq_t *prev = mem_new(seq_t, sz);
    seq_t *cur = mem_new(seq_t, sz);
    for (size_t r = 0; r <= (size_t)n; ++r) {
        if (r == 0) {
            cur[0] = 1;
        } else if (r == 1) {
            cur[0] = 1; cur[1] = 1;
        } else if (r == 2) {
            cur[0] = 1; cur[1] = 2; cur[2] = 1;
        } else if (r == 3) {
            cur[0] = 1; cur[1] = 3; cur[2] = 3; cur[3] = 1;
        } else if (r == 4) {
            static const int row4[9] = {1, 1, 4, 3, 6, 3, 4, 1, 1};
            for (int i = 0; i < 9; ++i) cur[i] = row4[i];
        } else {
            size_t len = 2 * r + 1;
            cur[0] = 1;
            cur[len - 1] = 1;
            cur[1] = (seq_t)(r - 3);
            cur[len - 2] = (seq_t)(r - 3);
            for (size_t k = 2; k + 2 <= len - 1 && k <= len - 3; ++k)
                cur[k] = prev[k - 2] + prev[k - 1] + prev[k];
        }
        if (r == (size_t)n) break;
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t res = cur[(size_t)(n / 2)];
    mem_free(prev);
    mem_free(cur);
    return res;
}
