/*
 * A026557  a(n) = T(n, n-4), T given by A026552. Also a(n) = number of
 *          integer strings s(0),...,s(n) counted by T, such that s(n)=4.
 * https://oeis.org/A026557
 *
 * Offset:    4    (a(4) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A026552(n, n-4), where T = A026552: T(r,0)=T(r,2r)=1; for
 *            even r>=2, T(r,1)=T(r,2r-1)=r/2+1 and
 *            T(r,k)=T(r-1,k-2)+T(r-1,k-1)+T(r-1,k); for odd r,
 *            T(r,k)=T(r-1,k-2)+T(r-1,k); T(0,0)=1, T(1,0..2)=1
 * Range:     u8 n <= 9, u16 n <= 15, u32 n <= 27, u64 n <= 52, u128 n <= 102,
 *            big any n
 * Validated: full, pass, 997 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    size_t cap = 2 * N + 3;
    seq_t *prev = mem_new(seq_t, cap);
    seq_t *cur  = mem_new(seq_t, cap);
    size_t r, i;

    prev[0] = 1;                       /* row 0 */
    if (N >= 1) {                      /* row 1 */
        prev[0] = 1; prev[1] = 1; prev[2] = 1;
    }
    for (r = 2; r <= N; ++r) {
        size_t len = 2 * r + 1;
        size_t plen = 2 * (r - 1) + 1;
        int even = ((r & 1) == 0);
        for (i = 0; i < len; ++i) {
            if (i == 0 || i == len - 1) { cur[i] = 1; continue; }
            if (even && (i == 1 || i == len - 2)) {
                cur[i] = (seq_t)(r / 2 + 1);
                continue;
            }
            seq_t s = 0;
            if (i >= 2 && i - 2 < plen) s += prev[i - 2];
            if (even && i - 1 < plen) s += prev[i - 1];
            if (i < plen) s += prev[i];
            cur[i] = s;
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t res = prev[N - 4];
    mem_free(prev);
    mem_free(cur);
    return res;
}
