/*
 * A026563  a(n) = T(n, floor(n/2)), where T is given by A026552.
 * https://oeis.org/A026563
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A026552(n, floor(n/2)); T(n,0)=T(n,2n)=1,
 *            T(n,1)=T(n,2n-1)=floor(n/2)+1 for even n>=2,
 *            T(n,k)=T(n-1,k-2)+T(n-1,k-1)+T(n-1,k) for even n,
 *            T(n,k)=T(n-1,k-2)+T(n-1,k) for odd n; T(0,0)=1, T(1,k)=1
 * Range:     u8 n <= 9, u16 n <= 17, u32 n <= 33, u64 n <= 63, u128 n <= 123,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    size_t cap = 2 * N + 1;
    seq_t *prev = mem_new(seq_t, cap + 2);
    seq_t *cur  = mem_new(seq_t, cap + 2);
    size_t r, i;

    if (N == 0) {
        mem_free(prev);
        mem_free(cur);
        return (seq_t)1;
    }
    /* row 1 */
    prev[0] = prev[1] = prev[2] = (seq_t)1;
    for (r = 2; r <= N; ++r) {
        size_t len = 2 * r + 1;
        size_t plen = 2 * (r - 1) + 1;
        int even = ((r & 1) == 0);
        for (i = 0; i < len; ++i) {
            seq_t s;
            if (i == 0 || i == len - 1) { cur[i] = (seq_t)1; continue; }
            if (even && (i == 1 || i == len - 2)) {
                cur[i] = (seq_t)(r / 2 + 1);
                continue;
            }
            s = (seq_t)0;
            if (i >= 2 && i - 2 < plen) s += prev[i - 2];
            if (even && i >= 1 && i - 1 < plen) s += prev[i - 1];
            if (i < plen) s += prev[i];
            cur[i] = s;
        }
        { seq_t *t = prev; prev = cur; cur = t; }
    }
    {
        seq_t res = prev[N / 2];
        mem_free(prev);
        mem_free(cur);
        return res;
    }
}
