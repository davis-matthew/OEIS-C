/*
 * A026753  a(n) = T(n, floor(n/2)), T given by A026747.
 * https://oeis.org/A026753
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n, floor(n/2)), where T is A026747: T(n,0)=T(n,n)=1;
 *            for n>=2, 1<=k<=n-1: T(n,k) = T(n-1,k-1) + T(n-2,k-1) + T(n-1,k)
 *            if n even and k<=n/2, else T(n-1,k-1) + T(n-1,k)
 * Range:     u8 n <= 8, u16 n <= 15, u32 n <= 30, u64 n <= 58, u128 n <= 115,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t *p2 = mem_new(seq_t, n + 2);
    seq_t *p1 = mem_new(seq_t, n + 2);
    seq_t *cur = mem_new(seq_t, n + 2);
    seq_t result;
    idx_t r, k;
    for (r = 0; r <= n; ++r) {
        cur[0] = 1;
        cur[r] = 1;
        if (r >= 2) {
            bool even = ((r & 1) == 0);
            for (k = 1; k < r; ++k) {
                if (even && k <= r / 2)
                    cur[k] = p1[k - 1] + p2[k - 1] + p1[k];
                else
                    cur[k] = p1[k - 1] + p1[k];
            }
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    result = p1[n / 2];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return result;
}
