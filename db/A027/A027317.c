/*
 * A027317  a(n) = Sum_{k=0..m-2} T(n,k) * T(n,k+2), where m=n for n=0,1,2,3;
 *          m=2n for n >= 4; and T is given by A026082.
 * https://oeis.org/A027317
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..m-2} T(n,k)*T(n,k+2), m=n for n<=3, m=2n for
 *            n>=4, T = A026082 (T(n,k)=T(n-1,k-2)+T(n-1,k-1)+T(n-1,k) for
 *            n>=5, 2<=k<=2n-2)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 12, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

static idx_t A027317_len(idx_t r)
{
    return (r <= 3) ? r + 1 : 2 * r + 1;
}

seq_t a(idx_t n)
{
    seq_t result = 0;
    if (n < 2) return result;
    size_t sz = (size_t)(2 * n + 3);
    seq_t *prev = mem_new(seq_t, sz);
    seq_t *cur = mem_new(seq_t, sz);
    for (idx_t r = 0; r <= n; ++r) {
        idx_t len = A027317_len(r);
        mem_set(cur, 0, sz * sizeof(seq_t));
        if (r <= 3) {
            cur[0] = 1;
            for (idx_t k = 1; k <= r; ++k)
                cur[k] = prev[k - 1] + (k < r ? prev[k] : (seq_t)0);
        } else if (r == 4) {
            cur[0] = 1; cur[1] = 1; cur[2] = 4; cur[3] = 3; cur[4] = 6;
            cur[5] = 3; cur[6] = 4; cur[7] = 1; cur[8] = 1;
        } else {
            cur[0] = 1;
            cur[len - 1] = 1;
            cur[1] = (seq_t)(r - 3);
            cur[len - 2] = (seq_t)(r - 3);
            for (idx_t k = 2; k + 2 <= len - 1; ++k)
                cur[k] = prev[k - 2] + prev[k - 1] + prev[k];
        }
        if (r == n) {
            idx_t m = (n <= 3) ? n : 2 * n;
            for (idx_t k = 0; k + 2 <= m; ++k)
                result += cur[k] * cur[k + 2];
            break;
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    mem_free(prev);
    mem_free(cur);
    return result;
}
