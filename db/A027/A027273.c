/*
 * A027273  a(n) = Sum_{k=0..2n-1} T(n,k) * T(n,k+1), with T given by A026552.
 * https://oeis.org/A027273
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..2n-1} T(n,k)*T(n,k+1), T = A026552 (row 1 =
 *            1,1,1; T(n,0)=T(n,2n)=1, T(n,1)=T(n,2n-1)=floor(n/2)+1 for even
 *            n; even n: T(n,k)=T(n-1,k-2)+T(n-1,k-1)+T(n-1,k); odd n:
 *            T(n-1,k-2)+T(n-1,k))
 * Range:     u8 n <= 3, u16 n <= 7, u32 n <= 13, u64 n <= 25, u128 n <= 51,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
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
    size_t cap = 2 * N + 3;
    seq_t *prev = mem_new(seq_t, cap);
    seq_t *cur  = mem_new(seq_t, cap);
    size_t plen = 3;
    prev[0] = 1; prev[1] = 1; prev[2] = 1;   /* row 1 */
    for (size_t r = 2; r <= N; ++r) {
        size_t len = 2 * r + 1;
        for (size_t i = 0; i < len; ++i) {
            if (i == 0 || i == len - 1) { cur[i] = 1; continue; }
            if ((r & 1) == 0 && (i == 1 || i == len - 2)) {
                cur[i] = (seq_t)(r / 2 + 1);
                continue;
            }
            seq_t s = 0;
            if (i >= 2 && i - 2 < plen) s += prev[i - 2];
            if ((r & 1) == 0 && i >= 1 && i - 1 < plen) s += prev[i - 1];
            if (i < plen) s += prev[i];
            cur[i] = s;
        }
        seq_t *t = prev; prev = cur; cur = t;
        plen = len;
    }
    seq_t sum = 0;
    for (size_t k = 0; k + 1 < plen; ++k)
        sum += prev[k] * prev[k + 1];
    mem_free(prev);
    mem_free(cur);
    return sum;
}
