/*
 * A027275  a(n) = Sum_{k=0..2n-3} T(n,k) * T(n,k+3), with T given by A026552.
 * https://oeis.org/A027275
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..2n-3} T(n,k)*T(n,k+3), T = A026552 (T(0,0)=1,
 *            T(1,*)=1,1,1; T(r,0)=T(r,2r)=1; for even r,
 *            T(r,1)=T(r,2r-1)=r/2+1; interior
 *            T(r,k)=T(r-1,k-2)+T(r-1,k-1)+T(r-1,k) for even r,
 *            T(r-1,k-2)+T(r-1,k) for odd r)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 25, u128 n <= 51,
 *            big any n
 * Validated: full, pass, 998 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t A026552_prev_get(const seq_t *p, size_t idx, size_t len)
{
    return (idx < len) ? p[idx] : (seq_t)0;
}

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    size_t cap = 2 * N + 1;
    seq_t *prev = mem_new(seq_t, cap);
    seq_t *cur = mem_new(seq_t, cap);
    size_t r, i;
    size_t plen = 1;
    prev[0] = (seq_t)1;
    for (r = 1; r <= N; ++r) {
        size_t len = 2 * r + 1;
        if (r == 1) {
            cur[0] = (seq_t)1; cur[1] = (seq_t)1; cur[2] = (seq_t)1;
        } else {
            for (i = 0; i < len; ++i) {
                if (i == 0 || i == len - 1) { cur[i] = (seq_t)1; continue; }
                if ((r & 1) == 0 && (i == 1 || i == len - 2)) {
                    cur[i] = (seq_t)(r / 2 + 1);
                    continue;
                }
                seq_t s = (seq_t)0;
                if (i >= 2) s += A026552_prev_get(prev, i - 2, plen);
                if ((r & 1) == 0) s += A026552_prev_get(prev, i - 1, plen);
                s += A026552_prev_get(prev, i, plen);
                cur[i] = s;
            }
        }
        seq_t *t = prev; prev = cur; cur = t;
        plen = len;
    }
    seq_t res = (seq_t)0;
    if (N >= 2) {
        for (i = 0; i + 3 <= 2 * N; ++i) {
            res += prev[i] * prev[i + 3];
        }
    }
    mem_free(prev);
    mem_free(cur);
    return res;
}
